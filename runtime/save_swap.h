// Crash-safe replacement of a save file, and boot-time recovery.
// Plain stdio/POSIX only, so a host test can compile it on its own.
//
// swap order (tmp is already written and closed):
//   fin exists:   unlink fin.bak; rename fin -> fin.bak; rename tmp -> fin; unlink fin.bak
//   fin missing:  rename tmp -> fin
// A fin.bak therefore only exists while tmp is complete (tmp is never rewritten
// while a .bak exists: a failed tmp->fin rename restores the .bak first).
// The sdmc devoptab cannot rename onto an existing file, hence the .bak step.
#pragma once
#include <cstdio>
#include <string>
#include <vector>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

namespace saveswap {

inline bool exists(const std::string& p) { struct stat st; return ::stat(p.c_str(), &st) == 0; }

// Returns true when `fin` now holds the new data. If the .bak step fails it
// falls back to the old unlink + rename.
inline bool replace(const std::string& tmp, const std::string& fin) {
    if (!exists(fin)) return ::rename(tmp.c_str(), fin.c_str()) == 0;
    std::string bak = fin + ".bak";
    ::unlink(bak.c_str());
    if (::rename(fin.c_str(), bak.c_str()) != 0) {
        ::unlink(fin.c_str());                              // old behaviour
        return ::rename(tmp.c_str(), fin.c_str()) == 0;
    }
    if (::rename(tmp.c_str(), fin.c_str()) == 0) { ::unlink(bak.c_str()); return true; }
    if (::rename(bak.c_str(), fin.c_str()) != 0)            // put the old save back
        std::fprintf(stderr, "[save] restore of %s failed\n", fin.c_str());
    return false;
}

inline bool endsWith(const std::string& s, const char* suf) {
    size_t n = std::char_traits<char>::length(suf);
    return s.size() >= n && s.compare(s.size() - n, n, suf) == 0;
}

// Fixes up what an interrupted replace() left behind, under `dir`.
// Returns the number of actions taken.
inline int recover(const std::string& dir, int depth = 0) {
    int n = 0;
    DIR* d = ::opendir(dir.c_str());
    if (!d) return 0;
    std::vector<std::string> names, dirs;                    // collect first: we rename while iterating
    while (struct dirent* e = ::readdir(d)) {
        std::string nm = e->d_name;
        if (nm == "." || nm == "..") continue;
        std::string full = dir + "/" + nm;
        struct stat st;
        if (::stat(full.c_str(), &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) { if (depth < 4) dirs.push_back(full); }
        else if (endsWith(nm, ".bak")) names.push_back(full);
    }
    ::closedir(d);
    for (const std::string& bak : names) {
        std::string fin = bak.substr(0, bak.size() - 4), tmp = fin + ".tmp";
        if (!exists(fin)) {
            if (exists(tmp) && ::rename(tmp.c_str(), fin.c_str()) == 0) {
                std::fprintf(stderr, "[save] recovered %s from .tmp\n", fin.c_str());
                ::unlink(bak.c_str());
            } else if (::rename(bak.c_str(), fin.c_str()) == 0) {
                std::fprintf(stderr, "[save] recovered %s from .bak\n", fin.c_str());
            } else continue;
        } else {
            std::fprintf(stderr, "[save] removed stale %s\n", bak.c_str());
            ::unlink(bak.c_str());
        }
        n++;
    }
    for (const std::string& sub : dirs) n += recover(sub, depth + 1);
    return n;
}

} // namespace saveswap
