// System.* runtime implementation: Convert, Random, TimeSpan/DateTime, Environment,
// Enum, Lock, Debug/Stopwatch, Globalization, Encoding/Regex, Thread, and IO.
#include "system.h"
#include "xna.h"
#include "plat.h"
#include "save_swap.h"
namespace mappack { bool read(const std::string& resolved, std::vector<uint8_t>& out); void forget(const std::string& resolved); }   // [mappack] mappack.cpp

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <deque>
#include <mutex>
#ifdef __3DS__
#include <3ds.h>
#else
#include <thread>
#endif
#include <dirent.h>
#include <regex>
#include <sys/stat.h>
#include <unistd.h>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace System {

namespace {

bool asciiCaseEq(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) {
        if (std::tolower((unsigned char)a[i]) != std::tolower((unsigned char)b[i]))
            return false;
    }
    return true;
}

bool asciiCaseEq16(const std::u16string& a, const std::u16string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) {
        char16_t ca = a[i], cb = b[i];
        if (ca >= u'A' && ca <= u'Z') ca += 32;
        if (cb >= u'A' && cb <= u'Z') cb += 32;
        if (ca != cb) return false;
    }
    return true;
}

std::u16string trim16(const std::u16string& s) {
    size_t b = 0, e = s.size();
    while (b < e && Prim<char16_t>::IsWhiteSpace(s[b])) b++;
    while (e > b && Prim<char16_t>::IsWhiteSpace(s[e - 1])) e--;
    return s.substr(b, e - b);
}

std::string normSlashes(std::string p) {
    for (char& c : p) {
        if (c == '\\') c = '/';
    }
    return p;
}

std::u16string normSlashes16(std::u16string p) {
    for (char16_t& c : p) {
        if (c == u'\\') c = u'/';
    }
    return p;
}

std::string stripTrailingSlash(std::string p) {
    while (p.size() > 1 && p.back() == '/') {
        if (p.size() >= 2 && p[p.size() - 2] == ':') break; // keep "sdmc:/" or "C:/"
        p.pop_back();
    }
    return p;
}

std::string joinUtf8(const std::string& a, const std::string& b) {
    if (a.empty()) return b;
    if (b.empty()) return a;
    std::string na = stripTrailingSlash(normSlashes(a));
    std::string nb = normSlashes(b);
    while (!nb.empty() && nb.front() == '/') nb.erase(nb.begin());
    if (na == "/") return "/" + nb;
    if (na.back() == '/') return na + nb;
    return na + "/" + nb;
}

std::string dataRootStr() {
    const char* r = plat::dataRoot();
    return stripTrailingSlash(normSlashes(r && *r ? r : "."));
}

std::string saveRootStr() {
    const char* r = plat::saveRoot();
    return stripTrailingSlash(normSlashes(r && *r ? r : "."));
}

bool isRootedUtf8(const std::string& p) {
    if (p.empty()) return false;
    if (p[0] == '/' || p[0] == '\\') return true;
    auto colon = p.find(':');
    if (colon != std::string::npos && colon >= 1) {
        // Windows drive ("C:/") or 3DS device ("romfs:/", "sdmc:/")
        auto slash = p.find('/');
        auto bslash = p.find('\\');
        size_t firstSep = std::min(slash, bslash);
        if (firstSep == colon + 1) return true;
    }
    return false;
}

bool startsWithPathPrefix(const std::string& path, const std::string& prefix, std::string& restOut) {
    if (prefix.empty() || prefix == ".") return false;
    std::string np = stripTrailingSlash(prefix);
    if (path.size() < np.size()) return false;
    if (path.compare(0, np.size(), np) != 0) return false;
    if (path.size() == np.size()) {
        restOut.clear();
        return true;
    }
    if (np.back() == '/') {
        restOut = path.substr(np.size());
        return true;
    }
    if (path[np.size()] == '/') {
        restOut = path.substr(np.size() + 1);
        return true;
    }
    return false;
}

bool isSaveLikePath(const std::string& p) {
    std::string low;
    low.reserve(p.size());
    for (unsigned char c : p) low.push_back((char)std::tolower(c));
    return low.find("save") != std::string::npos ||
           low.find("settings") != std::string::npos ||
           low.find("backup") != std::string::npos ||
           low.find("advanced") != std::string::npos;
}

// Language suffixes whose localized PNGs are not loaded on the 3DS (linear memory). The Chinese
// fork loads _chn art because its language pack (ui/photos/intro) is installed; other languages
// only keep the base (English) textures. Also used by System::Port3dsLanguageAvailable.
constexpr const char* kSkipped3dsLangTags[] = {
    "_deu", "_esp", "_fre", "_ind", "_ita", "_rus", "_swe"
};

#ifdef __3DS__
bool isSkipped3dsLocalizedPng(const std::string& p) {
    std::string low;
    low.reserve(p.size());
    for (unsigned char c : p) low.push_back((char)(c == '\\' ? '/' : std::tolower(c)));
    if (low.size() < 4 || low.compare(low.size() - 4, 4, ".png") != 0) return false;
    auto slash = low.rfind('/');
    std::string base = (slash == std::string::npos) ? low : low.substr(slash + 1);
    for (const char* tag : kSkipped3dsLangTags) {
        if (base.find(tag) != std::string::npos) return true;
    }
    return false;
}
#endif

#ifdef __3DS__
// ---------------------------------------------------------------------------
// In-memory index of the read-only asset tree (dataRoot, minus the save dir).
//
// Every stat()/opendir() on sdmc: is a fs:USER IPC round trip (plus the SD
// access latency), and boot used to issue thousands of them: GameFS walks
// Data/ and Content/ calling Directory::Exists per entry, Directory::list
// stat()s every child, and every texture/SFX probes for .atlas, _mip1.png and
// Mods/ overrides that do not exist. The asset tree is never written by the
// game (resolvePath redirects every write under dataRoot to saveRoot), so one
// readdir() walk at first use answers all of those queries from memory.
//
// Scope and safety:
//  - Only enabled when dataRoot is on sdmc: (FAT, case-insensitive, so keys
//    are lower-cased and lookups behave like stat() there).
//  - Paths at or under saveRoot are never answered from the index; saves keep
//    hitting the real file system.
//  - Only "clean" absolute paths are answered (ASCII, no '\\', no "//", no "."
//    or ".." segments, no trailing '/', '.' or ' '); anything else falls back
//    to the real file system, so odd spellings keep their exact old behaviour.
//  - Any mutation through System.IO that could touch the indexed area drops
//    the index; it is rebuilt lazily on the next query.
namespace fsidx {

enum : uint8_t { kOther = 0, kFile = 1, kDir = 2 };

struct Child {
    std::string name; // real on-disk spelling
    uint8_t type;
};

struct Node {
    uint8_t type = kOther;
    std::vector<Child> children; // readdir() order; only filled for directories
};

int g_state = 0; // 0 = not built, 1 = built, -1 = unavailable (use real FS)
std::string g_rootLow;
std::string g_saveLow;
std::unordered_map<std::string, Node> g_nodes;
size_t g_entryCount = 0;
constexpr size_t kMaxEntries = 50000;

std::string lowerAscii(const std::string& s) {
    std::string out(s);
    for (char& c : out) {
        if (c >= 'A' && c <= 'Z') c = (char)(c + 32);
    }
    return out;
}

// Lower-cases `p` into `out` if it is a clean absolute path we can answer for.
bool cleanKey(const std::string& p, std::string& out) {
    if (p.empty() || p.back() == '/' || p.back() == '.' || p.back() == ' ') return false;
    out.resize(p.size());
    size_t segStart = 0;
    for (size_t i = 0; i < p.size(); i++) {
        unsigned char c = (unsigned char)p[i];
        if (c >= 0x80 || c == '\\') return false;
        if (c == '/') {
            if (i > 0 && p[i - 1] == '/') return false;
            size_t segLen = i - segStart;
            if (segLen == 1 && p[segStart] == '.') return false;
            if (segLen == 2 && p[segStart] == '.' && p[segStart + 1] == '.') return false;
            // FAT silently drops trailing dots/spaces; leave those to the real FS.
            if (segLen > 0 && (p[i - 1] == '.' || p[i - 1] == ' ')) return false;
            segStart = i + 1;
        }
        out[i] = (c >= 'A' && c <= 'Z') ? (char)(c + 32) : (char)c;
    }
    size_t segLen = p.size() - segStart;
    if (segLen == 1 && p[segStart] == '.') return false;
    if (segLen == 2 && p[segStart] == '.' && p[segStart + 1] == '.') return false;
    return true;
}

bool underPrefix(const std::string& key, const std::string& prefix) {
    return key.size() > prefix.size() && key.compare(0, prefix.size(), prefix) == 0 &&
           key[prefix.size()] == '/';
}

bool scanDir(const std::string& realPath, const std::string& key, int depth) {
    if (depth > 32) return false;
    DIR* d = ::opendir(realPath.c_str());
    if (!d) return false;
    Node node;
    node.type = kDir;
    std::vector<std::pair<std::string, std::string>> subdirs; // real path, key
    bool ok = true;
    while (struct dirent* ent = ::readdir(d)) {
        if (std::strcmp(ent->d_name, ".") == 0 || std::strcmp(ent->d_name, "..") == 0) continue;
        if (++g_entryCount > kMaxEntries) {
            ok = false;
            break;
        }
        std::string childReal = realPath + "/" + ent->d_name;
        uint8_t type;
        if (ent->d_type == DT_DIR) {
            type = kDir;
        } else if (ent->d_type == DT_REG) {
            type = kFile;
        } else {
            struct stat st;
            if (::stat(childReal.c_str(), &st) != 0) continue; // same as the old Directory::list
            type = S_ISDIR(st.st_mode) ? kDir : (S_ISREG(st.st_mode) ? kFile : kOther);
        }
        node.children.push_back({ent->d_name, type});
        std::string childKey = key + "/" + lowerAscii(ent->d_name);
        if (type == kDir) {
            // The save tree is excluded: it is written at runtime.
            if (childKey != g_saveLow && !underPrefix(childKey, g_saveLow))
                subdirs.emplace_back(childReal, childKey);
        } else if (!g_nodes.count(childKey)) {
            g_nodes[childKey].type = type;
        }
    }
    ::closedir(d);
    if (!ok) return false;
    g_nodes[key] = std::move(node);
    for (auto& sd : subdirs) {
        if (g_nodes.count(sd.second) && g_nodes[sd.second].type == kDir) continue;
        if (!scanDir(sd.first, sd.second, depth + 1)) return false;
    }
    return true;
}

bool ensureBuilt() {
    if (g_state != 0) return g_state > 0;
    g_state = -1;
    g_nodes.clear();
    g_entryCount = 0;
    std::string root = dataRootStr();
    std::string rootKey;
    if (lowerAscii(root.substr(0, 6)) != "sdmc:/" || !cleanKey(root, rootKey)) return false;
    std::string save = saveRootStr();
    std::string saveKey;
    if (!cleanKey(save, saveKey)) return false;
    g_rootLow = rootKey;
    g_saveLow = saveKey;
    if (!scanDir(root, rootKey, 0)) {
        g_nodes.clear();
        std::fprintf(stderr, "[fsidx] asset index unavailable; using the SD card directly\n");
        return false;
    }
    g_state = 1;
    return true;
}

// Is this (clean, lower-cased) key inside the area the index answers for?
bool served(const std::string& key) {
    if (!underPrefix(key, g_rootLow)) return false;
    if (key == g_saveLow || underPrefix(key, g_saveLow)) return false;
    return true;
}

// -1 = not answerable (use the real FS), otherwise kOther/kFile/kDir with
// `exists` telling whether the path exists at all.
int query(const std::string& path, bool& exists, const Node** nodeOut = nullptr) {
    std::string key;
    if (!cleanKey(path, key)) return -1;
    if (g_state == 0) {
        // Cheap pre-check before building: only paths under the asset root.
        std::string rootKey;
        if (!cleanKey(dataRootStr(), rootKey) || !underPrefix(key, rootKey)) return -1;
    }
    if (!ensureBuilt() || !served(key)) return -1;
    auto it = g_nodes.find(key);
    if (it == g_nodes.end()) {
        exists = false;
        if (nodeOut) *nodeOut = nullptr;
        return kOther;
    }
    exists = true;
    if (nodeOut) *nodeOut = &it->second;
    return it->second.type;
}

// Called before any mutation through System.IO. Writes are normally redirected
// to saveRoot, so this only fires for unusual paths; it simply drops the index.
void noteMutation(const std::string& path) {
    if (g_state != 1) return;
    std::string key;
    if (!cleanKey(path, key)) {
        // Can't tell where it lands ("..", odd spelling): be conservative.
        g_state = 0;
        g_nodes.clear();
        return;
    }
    if (key == g_rootLow || served(key)) {
        g_state = 0;
        g_nodes.clear();
    }
}

} // namespace fsidx
#endif

bool pathExistsAny(const std::string& p) {
#ifdef __3DS__
    bool exists = false;
    if (fsidx::query(p, exists) >= 0) return exists;
#endif
    struct stat st;
    return ::stat(p.c_str(), &st) == 0;
}

// 0 = missing, 1 = regular file, 2 = directory, 3 = something else.
int pathKind(const std::string& p) {
#ifdef __3DS__
    bool exists = false;
    int t = fsidx::query(p, exists);
    if (t >= 0) {
        if (!exists) return 0;
        return t == fsidx::kFile ? 1 : (t == fsidx::kDir ? 2 : 3);
    }
#endif
    struct stat st;
    if (::stat(p.c_str(), &st) != 0) return 0;
    if (S_ISREG(st.st_mode)) return 1;
    if (S_ISDIR(st.st_mode)) return 2;
    return 3;
}

std::unordered_map<std::string, uint64_t>& fsStamps() { static std::unordered_map<std::string, uint64_t> m; return m; }
uint64_t g_fsStampCounter = 0;

void noteFsMutation(const std::string& p) {
    fsStamps()[p] = ++g_fsStampCounter;
#ifdef __3DS__
    fsidx::noteMutation(p);
#else
    (void)p;
#endif
}

std::string resolveCaseInsensitive(const std::string& base, const std::string& rel) {
#ifdef __3DS__
    // 3DS sdmc: (FAT32) is already case-insensitive; skipping opendir/readdir
    // avoids thousands of SD IPC directory scans on missing .atlas/_mip1/mod probes.
    if (base.rfind("sdmc:", 0) == 0) return "";
#endif
    std::string cur = stripTrailingSlash(base);
    if (cur.empty()) cur = ".";
    size_t i = 0;
    while (i < rel.size()) {
        while (i < rel.size() && rel[i] == '/') i++;
        if (i >= rel.size()) break;
        size_t j = rel.find('/', i);
        std::string comp = (j == std::string::npos) ? rel.substr(i) : rel.substr(i, j - i);
        i = (j == std::string::npos) ? rel.size() : j + 1;
        if (comp == ".") continue;
        if (comp == "..") {
            auto slash = cur.rfind('/');
            if (slash != std::string::npos && slash > 0) cur.resize(slash);
            continue;
        }
        std::string direct = (cur.back() == '/') ? (cur + comp) : (cur + "/" + comp);
        if (pathExistsAny(direct)) {
            cur = std::move(direct);
            continue;
        }
        std::string openPath = (!cur.empty() && cur.back() == ':') ? (cur + "/") : cur;
        DIR* d = ::opendir(openPath.c_str());
        if (!d) return "";
        std::string matched;
        while (struct dirent* ent = ::readdir(d)) {
            if (asciiCaseEq(ent->d_name, comp)) {
                matched = ent->d_name;
                break;
            }
        }
        ::closedir(d);
        if (matched.empty()) return "";
        cur = (cur.back() == '/') ? (cur + matched) : (cur + "/" + matched);
    }
    return cur;
}

// ---------------------------------------------------------------- deferred save writes
struct DeferredWrite { std::string tmp, fin, bytes; };
std::mutex g_dwMutex;
std::deque<DeferredWrite> g_dwQueue;      // guarded by g_dwMutex
std::atomic<bool> g_dwBusy{false};        // queue non-empty or a job in progress
std::atomic<bool> g_dwThreadAlive{false};
std::string g_dwCurTmp, g_dwCurFin;       // job being written; guarded by g_dwMutex
#ifdef __3DS__
Thread g_dwThread = nullptr;
#else
// Joined at process exit too, so a write queued by the last frame is never lost.
struct DwThreadHolder { std::thread t; ~DwThreadHolder() { if (t.joinable()) t.join(); } } g_dwHolder;
std::thread& g_dwThread = g_dwHolder.t;
#endif

void dwPerform(const DeferredWrite& j) {
    for (int attempt = 0; attempt < 3; attempt++) {
        FILE* f = std::fopen(j.tmp.c_str(), "wb");
        if (!f) continue;
        bool ok = j.bytes.empty() || std::fwrite(j.bytes.data(), 1, j.bytes.size(), f) == j.bytes.size();
        ok = (std::fclose(f) == 0) && ok;
        if (!ok) continue;
        if (saveswap::replace(j.tmp, j.fin)) return;     // crash-safe: see save_swap.h
    }
    std::fprintf(stderr, "deferred save failed: %s\n", j.fin.c_str());
}

void dwWorker(void*) {
    for (;;) {
        DeferredWrite j;
        {
            std::lock_guard<std::mutex> lk(g_dwMutex);
            if (g_dwQueue.empty()) { g_dwBusy = false; g_dwThreadAlive = false; return; }
            j = std::move(g_dwQueue.front());
            g_dwQueue.pop_front();
            g_dwCurTmp = j.tmp; g_dwCurFin = j.fin;
        }
        dwPerform(j);
        { std::lock_guard<std::mutex> lk(g_dwMutex); g_dwCurTmp.clear(); g_dwCurFin.clear(); }
    }
}

// Waits until every queued save write reached the SD card.
void dwDrain() {
    while (g_dwBusy.load()) plat::sleepMs(1);
#ifdef __3DS__
    if (g_dwThread) { threadJoin(g_dwThread, U64_MAX); threadFree(g_dwThread); g_dwThread = nullptr; }
#else
    if (g_dwThread.joinable()) g_dwThread.join();
#endif
}

void dwEnqueue(DeferredWrite j) {
    {
        std::lock_guard<std::mutex> lk(g_dwMutex);
        g_dwQueue.push_back(std::move(j));
        g_dwBusy = true;
        if (g_dwThreadAlive.load()) return;     // the running worker will pick it up
        g_dwThreadAlive = true;
    }
#ifdef __3DS__
    if (g_dwThread) { threadJoin(g_dwThread, U64_MAX); threadFree(g_dwThread); g_dwThread = nullptr; }
    s32 prio = 0x30;
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    // Slightly lower priority than the game thread: it runs while the game
    // waits for vsync or for its own SD reads.
    g_dwThread = threadCreate(dwWorker, nullptr, 32 * 1024, prio + 1, -2, false);
    if (!g_dwThread) dwWorker(nullptr);          // no thread: write synchronously
#else
    if (g_dwThread.joinable()) g_dwThread.join();
    g_dwThread = std::thread(dwWorker, nullptr);
#endif
}

std::string resolvePathNow(String* path, bool forWrite);

bool dwTouches(const std::string& p) {
    std::lock_guard<std::mutex> lk(g_dwMutex);
    if (p == g_dwCurTmp || p == g_dwCurFin) return true;
    for (auto& j : g_dwQueue) if (p == j.tmp || p == j.fin) return true;
    return false;
}

// Every System.IO entry point resolves its path here: an access to a file
// that a pending save write creates or replaces first waits for those writes.
// (Directory listings and removals drain explicitly.)
std::string resolvePath(String* path, bool forWrite) {
    std::string r = resolvePathNow(path, forWrite);
    if (g_dwBusy.load() && dwTouches(r)) {
        dwDrain();
        r = resolvePathNow(path, forWrite);
    }
    return r;
}

std::string resolvePathNow(String* path, bool forWrite) {
    static const bool recovered = [] {      // before the game's first read of a save/settings file
        saveswap::recover(saveRootStr());
        return true;
    }();
    (void)recovered;
    if (!path) return "";
    std::string raw = normSlashes(path->utf8());
    if (raw.empty()) return "";
#ifdef __3DS__
    if (!forWrite && isSkipped3dsLocalizedPng(raw)) return "";
#endif

    std::string dRoot = dataRootStr();
    std::string sRoot = saveRootStr();

    auto stripDotSlash = [](std::string s) {
        while (s.size() >= 2 && s[0] == '.' && s[1] == '/') s.erase(0, 2);
        return s;
    };

    if (isRootedUtf8(raw)) {
        std::string rel;
        if (startsWithPathPrefix(raw, sRoot, rel)) {
            if (!forWrite && !pathExistsAny(raw) && !rel.empty()) {
                std::string ci = resolveCaseInsensitive(sRoot, rel);
                if (!ci.empty()) return ci;
            }
            return raw;
        }
        if (startsWithPathPrefix(raw, dRoot, rel)) {
            if (forWrite) {
                if (isSaveLikePath(rel) || sRoot != dRoot)
                    return rel.empty() ? sRoot : joinUtf8(sRoot, rel);
                return raw;
            }
            if (isSaveLikePath(rel)) {
                std::string sp = rel.empty() ? sRoot : joinUtf8(sRoot, rel);
                if (pathExistsAny(sp)) return sp;
                if (!rel.empty()) {
                    std::string sci = resolveCaseInsensitive(sRoot, rel);
                    if (!sci.empty()) return sci;
                }
            }
            if (pathExistsAny(raw)) return raw;
            if (!rel.empty()) {
                std::string dci = resolveCaseInsensitive(dRoot, rel);
                if (!dci.empty()) return dci;
            }
            return raw;
        }
        return raw;
    }

    std::string rel = stripDotSlash(raw);
    if (forWrite) {
        return rel.empty() ? sRoot : joinUtf8(sRoot, rel);
    }

    if (isSaveLikePath(rel)) {
        std::string sp = joinUtf8(sRoot, rel);
        if (pathExistsAny(sp)) return sp;
        std::string sci = resolveCaseInsensitive(sRoot, rel);
        if (!sci.empty()) return sci;
    }

    std::string dp = joinUtf8(dRoot, rel);
    if (pathExistsAny(dp)) return dp;
    std::string dci = resolveCaseInsensitive(dRoot, rel);
    if (!dci.empty()) return dci;

    if (sRoot != dRoot) {
        std::string sp = joinUtf8(sRoot, rel);
        if (pathExistsAny(sp)) return sp;
    }

    return isSaveLikePath(rel) ? joinUtf8(sRoot, rel) : dp;
}

std::unordered_set<std::string>& knownDirs() { static std::unordered_set<std::string> d; return d; }

bool mkdirP(const std::string& dir) {
    if (dir.empty()) return false;
    std::string p = stripTrailingSlash(normSlashes(dir));
    if (p.empty()) return false;
    noteFsMutation(p);
    // [perf-update] Every save calls this for directories that already exist,
    // and each stat() below is an SD round trip. Directories seen to exist are
    // remembered until some directory is deleted through System.IO.
    if (knownDirs().count(p)) return true;

    size_t start = 0;
    auto colon = p.find(':');
    if (colon != std::string::npos && colon + 1 < p.size() && p[colon + 1] == '/') {
        start = colon + 2;
    } else if (p[0] == '/') {
        start = 1;
    }

    for (size_t i = start; i <= p.size(); i++) {
        if (i > start && (i == p.size() || p[i] == '/')) {
            std::string sub = p.substr(0, i);
            if (!sub.empty()) {
                struct stat st;
                if (::stat(sub.c_str(), &st) != 0) {
                    if (::mkdir(sub.c_str(), 0755) != 0 && errno != EEXIST)
                        return false;
                }
            }
        }
    }
    knownDirs().insert(p);
    return true;
}

void ensureParentDir(const std::string& filePath) {
    auto slash = filePath.rfind('/');
    if (slash != std::string::npos && slash > 0) {
        mkdirP(filePath.substr(0, slash));
    }
}

bool deleteDirRecursive(const std::string& path) {
    knownDirs().clear();
    noteFsMutation(path);
    DIR* d = ::opendir(path.c_str());
    if (!d) return false;
    while (struct dirent* ent = ::readdir(d)) {
        if (std::strcmp(ent->d_name, ".") == 0 || std::strcmp(ent->d_name, "..") == 0)
            continue;
        std::string child = joinUtf8(path, ent->d_name);
        struct stat st;
        if (::stat(child.c_str(), &st) == 0 && S_ISDIR(st.st_mode)) {
            deleteDirRecursive(child);
        } else {
            ::unlink(child.c_str());
        }
    }
    ::closedir(d);
    return ::rmdir(path.c_str()) == 0;
}

} // namespace

// ================================================================ Convert

bool Convert::ToBoolean(String* s) {
    if (!s) return false;
    std::u16string t = trim16(s->s);
    if (asciiCaseEq16(t, u"true")) return true;
    if (asciiCaseEq16(t, u"false")) return false;
    throw gc_new<FormatException>(String::New(u"String was not recognized as a valid Boolean."));
}

Object* Convert::ChangeType(Object* v, Type* t, Object*) {
    if (!t) throw gc_new<ArgumentNullException>(String::New(u"conversionType"));
    if (!v) {
        if (t->kind == 0) return nullptr;
        throw gc_new<InvalidCastException>(String::New(u"Null object cannot be converted to a value type."));
    }
    if (v->GetType() == t) return v;
    if (t == TypeOf<Object>()) return v;
    if (t == TypeOf<String>()) return v->ToString();

    if (auto* s = dynamic_cast<String*>(v)) {
        if (t == TypeOf<bool>()) return box<bool>(ToBoolean(s));
        if (t->boxParse) return t->boxParse(s);
        if (t->kind == 2) {
            throw gc_new<InvalidCastException>(String::New(u"Cannot convert String to Enum without parser."));
        }
        throw gc_new<InvalidCastException>(String::New(u"Cannot convert String to target type."));
    }

    if (auto* bb = dynamic_cast<BoxedBase*>(v)) {
        auto toInt64 = [&]() -> int64_t {
            return bb->__isIntegral() ? bb->__asInt() : (int64_t)std::nearbyint(bb->__asDouble());
        };
        auto toDouble = [&]() -> double {
            return bb->__isIntegral() ? (double)bb->__asInt() : bb->__asDouble();
        };

        if (t == TypeOf<bool>()) return box<bool>(bb->__isIntegral() ? (bb->__asInt() != 0) : (bb->__asDouble() != 0.0));
        if (t == TypeOf<int8_t>()) return box<int8_t>((int8_t)toInt64());
        if (t == TypeOf<uint8_t>()) return box<uint8_t>((uint8_t)toInt64());
        if (t == TypeOf<int16_t>()) return box<int16_t>((int16_t)toInt64());
        if (t == TypeOf<uint16_t>()) return box<uint16_t>((uint16_t)toInt64());
        if (t == TypeOf<int32_t>()) return box<int32_t>((int32_t)toInt64());
        if (t == TypeOf<uint32_t>()) return box<uint32_t>((uint32_t)toInt64());
        if (t == TypeOf<int64_t>()) return box<int64_t>(toInt64());
        if (t == TypeOf<uint64_t>()) return box<uint64_t>((uint64_t)toInt64());
        if (t == TypeOf<float>()) return box<float>((float)toDouble());
        if (t == TypeOf<double>()) return box<double>(toDouble());
        if (t == TypeOf<char16_t>()) return box<char16_t>((char16_t)toInt64());
        if (t->kind == 2 && t->boxParse) {
            return t->boxParse(IntToStr(toInt64()));
        }
    }

    if (t->IsAssignableFrom(v->GetType())) return v;
    if (t->boxParse) return t->boxParse(v->ToString());
    throw gc_new<InvalidCastException>(String::New(u"Invalid cast in Convert.ChangeType."));
}

// ================================================================ Random

Random::Random() {
    static std::atomic<uint64_t> counter{0};
    auto now = (uint64_t)std::chrono::steady_clock::now().time_since_epoch().count();
#ifndef __3DS__
    // Host tests: LADXHD_SEED=<n> makes every run draw the same random numbers.
    static const char* seedEnv = std::getenv("LADXHD_SEED");
    if (seedEnv && *seedEnv) now = std::strtoull(seedEnv, nullptr, 10);
#endif
    uint64_t s = now ^ (counter.fetch_add(1, std::memory_order_relaxed) * 0x9e3779b97f4a7c15ULL);
    s += 0x9e3779b97f4a7c15ULL;
    s = (s ^ (s >> 30)) * 0xbf58476d1ce4e5b9ULL;
    s = (s ^ (s >> 27)) * 0x94d049bb133111ebULL;
    state = s ^ (s >> 31);
}

// ================================================================ TimeSpan / DateTime

String* TimeSpan::ToString() const {
    bool neg = ticks < 0;
    uint64_t t = neg ? (uint64_t)(-(uint64_t)ticks) : (uint64_t)ticks;
    uint64_t frac = t % 10000000ULL;
    uint64_t totalSec = t / 10000000ULL;
    uint64_t sec = totalSec % 60;
    uint64_t min = (totalSec / 60) % 60;
    uint64_t hr = (totalSec / 3600) % 24;
    uint64_t days = totalSec / 86400;

    char buf[64];
    int pos = 0;
    if (neg) buf[pos++] = '-';
    if (days > 0) {
        pos += std::snprintf(buf + pos, sizeof(buf) - pos, "%llu.", (unsigned long long)days);
    }
    pos += std::snprintf(buf + pos, sizeof(buf) - pos, "%02llu:%02llu:%02llu",
                         (unsigned long long)hr, (unsigned long long)min, (unsigned long long)sec);
    if (frac > 0) {
        std::snprintf(buf + pos, sizeof(buf) - pos, ".%07llu", (unsigned long long)frac);
    }
    return String::FromUtf8(buf);
}

static constexpr int64_t kUnixEpochDotNetTicks = 621355968000000000LL;

DateTime DateTime::get_Now() {
    auto now = std::chrono::system_clock::now();
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(now.time_since_epoch()).count();
    DateTime dt;
    dt.ticks = kUnixEpochDotNetTicks + ns / 100;
    return dt;
}

String* DateTime::ToString() const {
    if (ticks <= 0) return String::FromUtf8("0001-01-01 00:00:00");
    int64_t unixSec = (ticks - kUnixEpochDotNetTicks) / 10000000LL;
    std::time_t tt = (std::time_t)unixSec;
    std::tm tm{};
#if defined(_WIN32)
    gmtime_s(&tm, &tt);
#else
    ::gmtime_r(&tt, &tm);
#endif
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d",
                  tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
                  tm.tm_hour, tm.tm_min, tm.tm_sec);
    return String::FromUtf8(buf);
}

// ================================================================ Environment / AppContext

String* Environment::GetEnvironmentVariable(String* name) {
    if (!name) return nullptr;
    const char* val = std::getenv(name->utf8().c_str());
    return val ? String::FromUtf8(val) : nullptr;
}

String* Environment::GetFolderPath(Environment_SpecialFolder) {
    return String::FromUtf8(saveRootStr());
}

String* Environment::get_NewLine() {
    return String::Lit(u"\n", 1);
}

int32_t Environment::get_TickCount() {
    return (int32_t)(plat::ticks100ns() / 10000);
}

String* AppContext::get_BaseDirectory() {
    return String::FromUtf8(dataRootStr());
}

// ================================================================ Enum

Array<int64_t>* Enum::GetValuesRaw(Type* t) {
    if (t && t->enumValues) return t->enumValues();
    if (t == TypeOf<::Microsoft::Xna::Framework::Input::Buttons>()) {
        using B = ::Microsoft::Xna::Framework::Input::Buttons;
        return Array<int64_t>::Of({
            (int64_t)B::None, (int64_t)B::DPadUp, (int64_t)B::DPadDown, (int64_t)B::DPadLeft,
            (int64_t)B::DPadRight, (int64_t)B::Start, (int64_t)B::Back, (int64_t)B::LeftStick,
            (int64_t)B::RightStick, (int64_t)B::LeftShoulder, (int64_t)B::RightShoulder,
            (int64_t)B::BigButton, (int64_t)B::A, (int64_t)B::B, (int64_t)B::X, (int64_t)B::Y,
            (int64_t)B::LeftThumbstickLeft, (int64_t)B::RightTrigger, (int64_t)B::LeftTrigger,
            (int64_t)B::RightThumbstickUp, (int64_t)B::RightThumbstickDown,
            (int64_t)B::RightThumbstickRight, (int64_t)B::RightThumbstickLeft,
            (int64_t)B::LeftThumbstickUp, (int64_t)B::LeftThumbstickDown,
            (int64_t)B::LeftThumbstickRight,
        });
    }
    // Note: Type in core.h does not currently carry EnumInfo<T> value metadata for game enums.
    return Array<int64_t>::New(0);
}

Enum::Values* Enum::GetValues(Type* t) {
    auto* raw = GetValuesRaw(t);
    auto* v = gc_alloc<Enum::Values>();
    v->data = raw->data;
    return v;
}

// ================================================================ Lock

Lock::Lock(Object* o) {
    static std::recursive_mutex stripes[64];
    uintptr_t h = (uintptr_t)o;
    h ^= h >> 16;
    m = &stripes[(h >> 4) & 63];
    m->lock();
}

bool Port3dsLanguageAvailable(const char* code) {
#ifndef __3DS__
    // Host builds load every language; LADXHD_TEST_3DS_LANGS simulates the 3DS set for tests.
    static const bool s_simulate = std::getenv("LADXHD_TEST_3DS_LANGS") != nullptr;
    if (!s_simulate) return true;
#endif
    if (!code || !code[0]) return true;
    for (const char* tag : kSkipped3dsLangTags) {
        if (std::strcmp(tag + 1, code) == 0) return false;
    }
    return true;
}

// ================================================================ Diagnostics

namespace Diagnostics {

void Debug::WriteLine(String* s) {
    std::fprintf(stderr, "%s\n", s ? s->utf8().c_str() : "");
}

void Debug::WriteLine(String* s, String* category) {
    std::fprintf(stderr, "[%s] %s\n",
                 category ? category->utf8().c_str() : "",
                 s ? s->utf8().c_str() : "");
}

int64_t Stopwatch::nowTicks() {
    return plat::ticks100ns();
}

} // namespace Diagnostics

// ================================================================ Globalization

namespace Globalization {

CultureInfo* CultureInfo::get_InvariantCulture() {
    static CultureInfo* inst = [] {
        auto* c = gc_new<CultureInfo>();
        gc::pin(c);
        return c;
    }();
    return inst;
}

bool TextElementEnumerator::MoveNext() {
    if (!s || next >= (int32_t)s->s.size()) {
        pos = -1;
        return false;
    }
    pos = next;
    char16_t c = s->s[(size_t)next++];
    if (c >= 0xD800 && c <= 0xDBFF && next < (int32_t)s->s.size()) {
        char16_t c2 = s->s[(size_t)next];
        if (c2 >= 0xDC00 && c2 <= 0xDFFF) {
            next++;
        }
    }
    return true;
}

} // namespace Globalization

// ================================================================ Text / Regex

namespace Text {

Encoding* Encoding::get_UTF8() {
    static Encoding* inst = [] {
        auto* e = gc_new<Encoding>();
        gc::pin(e);
        return e;
    }();
    return inst;
}

namespace RegularExpressions {

struct Regex::Impl {
    std::regex re;
    bool valid = false;
};

Regex::Regex(String* pattern, RegexOptions opt) : impl(new Impl()) {
    if (!pattern) return;
    auto flags = std::regex_constants::ECMAScript;
    if (((int32_t)opt & (int32_t)RegexOptions::IgnoreCase) != 0) {
        flags |= std::regex_constants::icase;
    }
    try {
        impl->re = std::regex(pattern->utf8(), flags);
        impl->valid = true;
    } catch (const std::regex_error& e) {
        std::fprintf(stderr, "Regex compile error: %s\n", e.what());
        impl->valid = false;
    }
}

Regex::~Regex() {
    delete impl;
    impl = nullptr;
}

bool Regex::IsMatch(String* s) {
    if (!impl || !impl->valid || !s) return false;
    try {
        return std::regex_search(s->utf8(), impl->re);
    } catch (const std::regex_error&) {
        return false;
    }
}

} // namespace RegularExpressions
} // namespace Text

// ================================================================ Threading

namespace Threading {

struct Thread::Impl {
    bool alive = false;
};

Thread::~Thread() {
    delete impl;
    impl = nullptr;
}

void Thread::Start() {
    if (!impl) impl = new Impl();
    if (Name && (Name->s == u"GBSPlayer.UpdateThread" || Name->s == u"MusicStream")) {
        impl->alive = false;
        return;
    }
    impl->alive = true;
    try {
        if (start) start->Invoke();
        else if (pstart) pstart->Invoke(arg);
    } catch (Exception* ex) {
        std::fprintf(stderr, "Thread exception: %s\n",
                     ex && ex->Message ? ex->Message->utf8().c_str() : "(exception)");
    } catch (const std::exception& ex) {
        std::fprintf(stderr, "Thread std::exception: %s\n", ex.what());
    } catch (...) {
        std::fprintf(stderr, "Thread unknown exception\n");
    }
    impl->alive = false;
}

void Thread::Join() {
}

bool Thread::Join(int32_t) {
    return true;
}

bool Thread::get_IsAlive() {
    return impl && impl->alive;
}

void Thread::Sleep(int32_t ms) {
    if (ms > 0) plat::sleepMs(ms);
}

} // namespace Threading

// ================================================================ IO

namespace IO {

int64_t Stream::Seek(int64_t off, SeekOrigin o) {
    int64_t target = 0;
    switch (o) {
        case SeekOrigin::Begin: target = off; break;
        case SeekOrigin::Current: target = get_Position() + off; break;
        case SeekOrigin::End: target = get_Length() + off; break;
    }
    if (target < 0) throw gc_new<ArgumentOutOfRangeException>(String::New(u"offset"));
    set_Position(target);
    return get_Position();
}

void Stream::CopyTo(Stream* dst) {
    if (!dst) throw gc_new<ArgumentNullException>(String::New(u"destination"));
    auto* buf = Array<uint8_t>::New(16384);
    for (;;) {
        int32_t n = Read(buf, 0, buf->get_Length());
        if (n <= 0) break;
        dst->Write(buf, 0, n);
    }
}

std::vector<uint8_t> Stream::readAll() {
    // [lazyopen] open first, outside this scope: file() times the open itself.
    if (auto* fs = dynamic_cast<FileStream*>(this)) fs->file();
    gc::PerfScope perf(gc::kPerfFileIo);
    struct SlowLog { int64_t t0 = gc::nowUs(); ~SlowLog() { int64_t d = gc::nowUs() - t0; if (d > 20000) { char l[80]; std::snprintf(l, sizeof l, "[slowio] readAll %d ms", (int)(d / 1000)); gc::memLogLine(l); } } } slowLog;
    std::vector<uint8_t> out;
    if (auto* fs = dynamic_cast<FileStream*>(this)) {
        if (!fs->file()) return out;
        // Read straight into the result in large chunks instead of 16 KB copies.
        int64_t len = fs->get_Length();
        int64_t pos = fs->get_Position();
        if (len > pos) {
            // Known size: one read of exactly the remaining bytes. Asking for
            // more than the file holds costs SD time for bytes that never come.
            size_t want = (size_t)(len - pos);
            out.resize(want);
            size_t got = std::fread(out.data(), 1, want, fs->f);
            out.resize(got);
            return out;
        }
        size_t chunk = 256 * 1024;
        for (;;) {
            size_t old = out.size();
            out.resize(old + chunk);
            size_t got = std::fread(out.data() + old, 1, chunk, fs->f);
            out.resize(old + got);
            if (got < chunk) break;
            chunk = 256 * 1024;
        }
        return out;
    }
    uint8_t tmp[16384];
    for (;;) {
        int32_t n = readRaw(tmp, (int32_t)sizeof(tmp));
        if (n <= 0) break;
        out.insert(out.end(), tmp, tmp + n);
    }
    return out;
}

// MemoryStream

int32_t MemoryStream::readRaw(uint8_t* dst, int32_t n) {
    if (n <= 0 || pos < 0 || (size_t)pos >= buf.size()) return 0;
    size_t avail = buf.size() - (size_t)pos;
    size_t take = std::min((size_t)n, avail);
    if (dst && take > 0) std::memcpy(dst, buf.data() + pos, take);
    pos += (int64_t)take;
    return (int32_t)take;
}

void MemoryStream::Write(Array<uint8_t>* b, int32_t off, int32_t n) {
    if (!writable) throw gc_new<NotSupportedException>(String::New(u"MemoryStream is not writable."));
    if (!b) throw gc_new<ArgumentNullException>(String::New(u"buffer"));
    if (off < 0 || n < 0 || off + n > b->get_Length())
        throw gc_new<ArgumentOutOfRangeException>(String::New(u"count"));
    if (n == 0) return;
    size_t endPos = (size_t)pos + (size_t)n;
    if (endPos > buf.size()) buf.resize(endPos);
    std::memcpy(buf.data() + pos, b->data.data() + off, (size_t)n);
    pos = (int64_t)endPos;
}

// FileStream

FileStream::FileStream(String* path, FileMode mode, FileAccess access) {
    gc::PerfScope perf(gc::kPerfFileIo);
    struct SlowLog { String* p; int64_t t0 = gc::nowUs(); ~SlowLog() { int64_t d = gc::nowUs() - t0; if (d > 20000 && p) { char l[200]; std::snprintf(l, sizeof l, "[slowio] open %d ms %s", (int)(d / 1000), p->utf8().c_str()); gc::memLogLine(l); } } } slowLog{path};
    if (!path) throw gc_new<ArgumentNullException>(String::New(u"path"));
    bool forWrite = (access != FileAccess::Read) || (mode != FileMode::Open);
    std::string resolved = resolvePath(path, forWrite);
    if (resolved.empty()) throw gc_new<ArgumentException>(String::New(u"Empty path."));

    canWrite = (access == FileAccess::Write || access == FileAccess::ReadWrite);
    bool exists = pathExistsAny(resolved);
    if (forWrite) noteFsMutation(resolved);

    if (forWrite && (mode == FileMode::CreateNew || mode == FileMode::Create ||
                     mode == FileMode::OpenOrCreate || mode == FileMode::Append)) {
        ensureParentDir(resolved);
    }

    const char* fmode = "rb";
    switch (mode) {
        case FileMode::CreateNew:
            if (exists) throw gc_new<IOException>(String::New(u"File already exists."));
            fmode = (access == FileAccess::ReadWrite) ? "w+b" : "wb";
            break;
        case FileMode::Create:
            fmode = (access == FileAccess::ReadWrite) ? "w+b" : "wb";
            break;
        case FileMode::Open:
            if (!exists) throw gc_new<FileNotFoundException>(path);
            fmode = (access == FileAccess::Read) ? "rb" : "r+b";
            break;
        case FileMode::OpenOrCreate:
            if (exists) fmode = (access == FileAccess::Read) ? "rb" : "r+b";
            else if (access == FileAccess::Read) throw gc_new<FileNotFoundException>(path);
            else fmode = (access == FileAccess::ReadWrite) ? "w+b" : "wb";
            break;
        case FileMode::Truncate:
            if (!exists) throw gc_new<FileNotFoundException>(path);
            fmode = (access == FileAccess::ReadWrite) ? "w+b" : "wb";
            break;
        case FileMode::Append:
            fmode = (access == FileAccess::ReadWrite) ? "a+b" : "ab";
            break;
    }

    if (forWrite) {
        mappack::forget(resolved);
    } else if (mode == FileMode::Open) {
        // [mappack] one seek+read in the already-open pack instead of an SD open.
        if (mappack::read(resolved, mem)) {
            if (!mem.empty()) f = ::fmemopen(mem.data(), mem.size(), "rb");
            if (f || mem.empty()) return;
            mem.clear();   // fmemopen failed: read the loose file
        }
#ifdef __3DS__
        // [lazyopen] the existence check above came from the in-memory index:
        // the open itself waits for the first read.
        lazy = true;
        lazyPath = resolved;
        slowLog.p = nullptr;
        return;
#endif
    }

    f = std::fopen(resolved.c_str(), fmode);
    if (!f) {
        if (errno == ENOENT) throw gc_new<FileNotFoundException>(path);
        throw gc_new<IOException>(path);
    }
#ifdef __3DS__
    // newlib's default stdio buffer here is 1 KB, i.e. one fs:USER read IPC per
    // KB. Read-only streams (assets, .lng, maps) get a 64 KB buffer instead.
    // The buffer is capped at the file size: every refill asks the SD for a
    // full buffer, and a read is charged by the requested length (Azahar's SD
    // delay model; a larger request also costs more on hardware).
    if (!forWrite) {
        struct stat st;
        size_t bufSize = 64 * 1024;
        if (::fstat(fileno(f), &st) == 0 && st.st_size > 0 && (size_t)st.st_size < bufSize) {
            bufSize = ((size_t)st.st_size + 1023) & ~(size_t)1023;
        }
        std::setvbuf(f, nullptr, _IOFBF, bufSize);
    }
#endif
}

FILE* FileStream::file() {
    if (f || !lazy) return f;
    lazy = false;
    gc::PerfScope perf(gc::kPerfFileIo);
    int64_t t0 = gc::nowUs();
    f = std::fopen(lazyPath.c_str(), "rb");
    int64_t d = gc::nowUs() - t0;
    if (d > 20000) {
        char l[200];
        std::snprintf(l, sizeof l, "[slowio] open %d ms %s", (int)(d / 1000), lazyPath.c_str());
        gc::memLogLine(l);
    }
    if (!f) throw gc_new<IOException>(String::FromUtf8(lazyPath));
#ifdef __3DS__
    // See the constructor: 64 KB buffer, capped at the file size.
    struct stat st;
    size_t bufSize = 64 * 1024;
    if (::fstat(fileno(f), &st) == 0 && st.st_size > 0 && (size_t)st.st_size < bufSize) {
        bufSize = ((size_t)st.st_size + 1023) & ~(size_t)1023;
    }
    std::setvbuf(f, nullptr, _IOFBF, bufSize);
#endif
    return f;
}

int32_t FileStream::readRaw(uint8_t* dst, int32_t n) {
    if (!file() || n <= 0) return 0;
    return (int32_t)std::fread(dst, 1, (size_t)n, f);
}

void FileStream::Write(Array<uint8_t>* b, int32_t off, int32_t n) {
    if (!f || !canWrite) throw gc_new<NotSupportedException>(String::New(u"Stream does not support writing."));
    if (!b) throw gc_new<ArgumentNullException>(String::New(u"buffer"));
    if (off < 0 || n < 0 || off + n > b->get_Length())
        throw gc_new<ArgumentOutOfRangeException>(String::New(u"count"));
    if (n == 0) return;
    if (std::fwrite(b->data.data() + off, 1, (size_t)n, f) != (size_t)n) {
        throw gc_new<IOException>(String::New(u"Write failed."));
    }
}

int64_t FileStream::get_Length() {
    if (!file()) return 0;
#ifdef __3DS__
    long cur = std::ftell(f);
    std::fseek(f, 0, SEEK_END);
    long len = std::ftell(f);
    std::fseek(f, cur, SEEK_SET);
    return (int64_t)len;
#else
    off_t cur = ::ftello(f);
    ::fseeko(f, 0, SEEK_END);
    off_t len = ::ftello(f);
    ::fseeko(f, cur, SEEK_SET);
    return (int64_t)len;
#endif
}

int64_t FileStream::get_Position() {
    if (!f) return 0;   // a stream not opened yet is at 0
#ifdef __3DS__
    return (int64_t)std::ftell(f);
#else
    return (int64_t)::ftello(f);
#endif
}

void FileStream::set_Position(int64_t p) {
    if (!f && (p == 0 || !file())) return;   // seeking an unopened stream to 0 needs no open
#ifdef __3DS__
    std::fseek(f, (long)p, SEEK_SET);
#else
    ::fseeko(f, (off_t)p, SEEK_SET);
#endif
}

void FileStream::Flush() {
    if (f) std::fflush(f);
}

void FileStream::Close() {
    if (f) {
        std::fclose(f);
        f = nullptr;
    }
    lazy = false;
    std::vector<uint8_t>().swap(mem);
}

// StreamReader

StreamReader::StreamReader(String* path) {
    auto* fs = gc_new<FileStream>(path, FileMode::Open, FileAccess::Read);
    base = fs;
    load(fs->readAll());
}

StreamReader::StreamReader(Stream* s) : base(s) {
    if (!s) throw gc_new<ArgumentNullException>(String::New(u"stream"));
    load(s->readAll());
}

void StreamReader::load(const std::vector<uint8_t>& bytes) {
    pos = 0;
    text.clear();
    if (bytes.empty()) return;

    size_t off = 0;
    if (bytes.size() >= 3 && bytes[0] == 0xEF && bytes[1] == 0xBB && bytes[2] == 0xBF) {
        off = 3;
    } else if (bytes.size() >= 2 && bytes[0] == 0xFF && bytes[1] == 0xFE) {
        text.reserve((bytes.size() - 2) / 2);
        for (size_t i = 2; i + 1 < bytes.size(); i += 2) {
            text.push_back((char16_t)(bytes[i] | ((uint16_t)bytes[i + 1] << 8)));
        }
        return;
    } else if (bytes.size() >= 2 && bytes[0] == 0xFE && bytes[1] == 0xFF) {
        text.reserve((bytes.size() - 2) / 2);
        for (size_t i = 2; i + 1 < bytes.size(); i += 2) {
            text.push_back((char16_t)(((uint16_t)bytes[i] << 8) | bytes[i + 1]));
        }
        return;
    }

    auto* decoded = String::FromUtf8((const char*)(bytes.data() + off), bytes.size() - off);
    text = std::move(decoded->s);
}

String* StreamReader::ReadLine() {
    if (pos >= text.size()) return nullptr;
    size_t start = pos;
    while (pos < text.size() && text[pos] != u'\r' && text[pos] != u'\n') {
        pos++;
    }
    size_t end = pos;
    if (pos < text.size()) {
        if (text[pos] == u'\r') {
            pos++;
            if (pos < text.size() && text[pos] == u'\n') pos++;
        } else if (text[pos] == u'\n') {
            pos++;
        }
    }
    return String::New(text.substr(start, end - start));
}

String* StreamReader::ReadToEnd() {
    if (pos >= text.size()) return String::get_Empty();
    auto* r = String::New(text.substr(pos));
    pos = text.size();
    return r;
}

// StreamWriter

StreamWriter::StreamWriter(String* path) : StreamWriter(path, false) {}

StreamWriter::StreamWriter(String* path, bool append) {
    own = true;
    out = gc_new<FileStream>(path, append ? FileMode::Append : FileMode::Create, FileAccess::Write);
}

void StreamWriter::Flush() {
    if (!out) return;
    if (!pending.empty()) {
        auto* arr = Array<uint8_t>::New((int32_t)pending.size());
        std::memcpy(arr->data.data(), pending.data(), pending.size());
        out->Write(arr, 0, (int32_t)pending.size());
        pending.clear();
    }
    out->Flush();
}

void StreamWriter::Close() {
    if (out) {
        Flush();
        if (own) out->Close();
        out = nullptr;
    }
}

// File

bool File::Exists(String* p) {
    if (!p || p->s.empty()) return false;
    std::string resolved = resolvePath(p, false);
    if (resolved.empty()) return false;
    return pathKind(resolved) == 1;
}

void File::Delete(String* p) {
    if (!p) throw gc_new<ArgumentNullException>(String::New(u"path"));
    std::string resolved = resolvePath(p, true);
    if (!resolved.empty()) {
        noteFsMutation(resolved);
        ::unlink(resolved.c_str());
    }
}

void File::Move(String* a, String* b) {
    Move(a, b, false);
}

void File::Move(String* a, String* b, bool overwrite) {
    if (!a || !b) throw gc_new<ArgumentNullException>(String::New(u"path"));
    std::string src = resolvePath(a, false);
    std::string dst = resolvePath(b, true);
    if (!pathExistsAny(src)) throw gc_new<FileNotFoundException>(a);
    noteFsMutation(src);
    noteFsMutation(dst);
    ensureParentDir(dst);
    if (pathExistsAny(dst)) {
        if (!overwrite) throw gc_new<IOException>(String::New(u"Destination file already exists."));
        ::unlink(dst.c_str());
    }
    if (::rename(src.c_str(), dst.c_str()) != 0) {
        Copy(a, b, overwrite);
        ::unlink(src.c_str());
    }
}

void File::Copy(String* a, String* b, bool overwrite) {
    if (!a || !b) throw gc_new<ArgumentNullException>(String::New(u"path"));
    std::string src = resolvePath(a, false);
    std::string dst = resolvePath(b, true);
    if (!pathExistsAny(src)) throw gc_new<FileNotFoundException>(a);
    noteFsMutation(dst);
    ensureParentDir(dst);
    if (!overwrite && pathExistsAny(dst)) {
        throw gc_new<IOException>(String::New(u"Destination file already exists."));
    }
    FILE* fi = std::fopen(src.c_str(), "rb");
    if (!fi) throw gc_new<FileNotFoundException>(a);
    FILE* fo = std::fopen(dst.c_str(), "wb");
    if (!fo) {
        std::fclose(fi);
        throw gc_new<IOException>(b);
    }
    uint8_t buf[16384];
    for (;;) {
        size_t n = std::fread(buf, 1, sizeof(buf), fi);
        if (n > 0 && std::fwrite(buf, 1, n, fo) != n) {
            std::fclose(fi);
            std::fclose(fo);
            throw gc_new<IOException>(b);
        }
        if (n < sizeof(buf)) break;
    }
    std::fclose(fi);
    std::fclose(fo);
}

void File::__flushDeferred() { dwDrain(); }

void File::__replaceTextFile(String* tempPath, String* filePath, const std::u16string& text) {
    if (!tempPath || !filePath) throw gc_new<ArgumentNullException>(String::New(u"path"));
    struct Last { std::string bytes; uint64_t stamp; };
    static std::unordered_map<std::string, Last> last;
    std::string tmp = resolvePath(tempPath, true);
    std::string fin = resolvePath(filePath, true);
    std::string bytes = String(text).utf8();
    auto stampOf = [](const std::string& p) { auto it = fsStamps().find(p); return it == fsStamps().end() ? (uint64_t)0 : it->second; };
    auto it = last.find(fin);
    if (it != last.end() && it->second.bytes == bytes && it->second.stamp == stampOf(fin)) return;   // already on disk (or queued)
    ensureParentDir(fin);
    noteFsMutation(tmp);
    noteFsMutation(fin);
    last[fin] = Last{bytes, stampOf(fin)};
    dwEnqueue(DeferredWrite{std::move(tmp), std::move(fin), std::move(bytes)});
}

uint64_t File::__mutationStamp(String* p) {
    if (!p) return 0;
    auto it = fsStamps().find(resolvePath(p, true));
    return it == fsStamps().end() ? 0 : it->second;
}

Array<String*>* File::ReadAllLines(String* p) {
    auto* sr = gc_new<StreamReader>(p);
    std::vector<String*> lines;
    while (String* line = sr->ReadLine()) {
        lines.push_back(line);
    }
    sr->Close();
    return Array<String*>::From(std::move(lines));
}

String* File::ReadAllText(String* p) {
    auto* sr = gc_new<StreamReader>(p);
    String* s = sr->ReadToEnd();
    sr->Close();
    return s;
}

Array<uint8_t>* File::ReadAllBytes(String* p) {
    auto* fs = gc_new<FileStream>(p, FileMode::Open, FileAccess::Read);
    auto bytes = fs->readAll();
    fs->Close();
    return Array<uint8_t>::From(std::move(bytes));
}

void File::WriteAllText(String* p, String* s) {
    auto* sw = gc_new<StreamWriter>(p, false);
    if (s) sw->Write(s);
    sw->Close();
}

void File::WriteAllBytes(String* p, Array<uint8_t>* b) {
    auto* fs = gc_new<FileStream>(p, FileMode::Create, FileAccess::Write);
    if (b && b->get_Length() > 0) fs->Write(b, 0, b->get_Length());
    fs->Close();
}

void File::WriteAllLines(String* p, Array<String*>* lines) {
    auto* sw = gc_new<StreamWriter>(p, false);
    if (lines) {
        for (int32_t i = 0; i < lines->get_Length(); i++) {
            sw->WriteLine(lines->at(i));
        }
    }
    sw->Close();
}

// Directory

bool Directory::Exists(String* p) {
    if (!p || p->s.empty()) return false;
    std::string resolved = resolvePath(p, false);
    if (resolved.empty()) return false;
    return pathKind(resolved) == 2;
}

void Directory::CreateDirectory(String* p) {
    if (!p || p->s.empty()) throw gc_new<ArgumentException>(String::New(u"Empty directory path."));
    std::string resolved = resolvePath(p, true);
    if (!mkdirP(resolved)) throw gc_new<IOException>(p);
}

void Directory::Delete(String* p, bool recursive) {
    dwDrain();   // [perf-update] pending save writes change what a directory holds
    if (!p || p->s.empty()) throw gc_new<ArgumentException>(String::New(u"Empty directory path."));
    std::string resolved = resolvePath(p, true);
    if (!pathExistsAny(resolved)) throw gc_new<DirectoryNotFoundException>(p);
    noteFsMutation(resolved);
    knownDirs().clear();
    bool ok = recursive ? deleteDirRecursive(resolved) : (::rmdir(resolved.c_str()) == 0);
    if (!ok) throw gc_new<IOException>(p);
}

Collections::Generic::List<String*>* Directory::list(String* p, int what) {
    dwDrain();   // [perf-update] pending save writes change what a directory holds
    auto* out = gc_new<Collections::Generic::List<String*>>();
    if (!p || p->s.empty()) return out;
    std::string resolved = resolvePath(p, false);
#ifdef __3DS__
    {
        // Served from the asset index: same entries, same order, no SD access.
        bool exists = false;
        const fsidx::Node* node = nullptr;
        int t = fsidx::query(resolved, exists, &node);
        if (t >= 0) {
            if (!exists || t != fsidx::kDir || !node) return out;
            for (const auto& c : node->children) {
                bool isDir = c.type == fsidx::kDir;
                bool isFile = c.type == fsidx::kFile;
                std::string full = joinUtf8(resolved, c.name);
                if (isFile && isSkipped3dsLocalizedPng(full)) continue;
                if ((isFile && (what & 1)) || (isDir && (what & 2))) {
                    out->Add(String::FromUtf8(full));
                }
            }
            return out;
        }
    }
#endif
    DIR* d = ::opendir(resolved.c_str());
    if (!d) return out;
    while (struct dirent* ent = ::readdir(d)) {
        if (std::strcmp(ent->d_name, ".") == 0 || std::strcmp(ent->d_name, "..") == 0)
            continue;
        std::string full = joinUtf8(resolved, ent->d_name);
        struct stat st;
        if (::stat(full.c_str(), &st) != 0) continue;
        bool isDir = S_ISDIR(st.st_mode);
        bool isFile = S_ISREG(st.st_mode);
#ifdef __3DS__
        if (isFile && isSkipped3dsLocalizedPng(full)) continue;
#endif
        if ((isFile && (what & 1)) || (isDir && (what & 2))) {
            out->Add(String::FromUtf8(full));
        }
    }
    ::closedir(d);
    return out;
}

// Path

String* Path::Combine(String* a, String* b) {
    std::u16string sa = a ? normSlashes16(a->s) : u"";
    std::u16string sb = b ? normSlashes16(b->s) : u"";
    if (sa.empty()) return String::New(sb);
    if (sb.empty()) return String::New(sa);
    if (IsPathRooted(b)) return String::New(sb);
    while (sa.size() > 1 && sa.back() == u'/') {
        if (sa.size() >= 2 && sa[sa.size() - 2] == u':') break;
        sa.pop_back();
    }
    while (!sb.empty() && sb.front() == u'/') sb.erase(sb.begin());
    if (sa == u"/" || sa.back() == u'/') return String::New(sa + sb);
    return String::New(sa + u"/" + sb);
}

String* Path::GetDirectoryName(String* p) {
    if (!p) return nullptr;
    std::u16string s = normSlashes16(p->s);
    if (s.empty() || s == u"/") return nullptr;
    auto slash = s.rfind(u'/');
    if (slash == std::u16string::npos) return String::get_Empty();
    if (slash == 0) return String::New(u"/");
    if (slash >= 2 && s[slash - 1] == u':') return String::New(s.substr(0, slash + 1));
    return String::New(s.substr(0, slash));
}

String* Path::GetFileName(String* p) {
    if (!p) return nullptr;
    std::u16string s = normSlashes16(p->s);
    auto slash = s.rfind(u'/');
    if (slash == std::u16string::npos) return String::New(s);
    return String::New(s.substr(slash + 1));
}

String* Path::GetFileNameWithoutExtension(String* p) {
    if (!p) return nullptr;
    String* fn = GetFileName(p);
    auto dot = fn->s.rfind(u'.');
    if (dot == std::u16string::npos) return fn;
    return String::New(fn->s.substr(0, dot));
}

String* Path::GetExtension(String* p) {
    if (!p) return nullptr;
    String* fn = GetFileName(p);
    auto dot = fn->s.rfind(u'.');
    if (dot == std::u16string::npos || dot + 1 >= fn->s.size()) return String::get_Empty();
    return String::New(fn->s.substr(dot));
}

String* Path::ChangeExtension(String* p, String* ext) {
    if (!p) return nullptr;
    std::u16string s = normSlashes16(p->s);
    auto sep = s.rfind(u'/');
    auto dot = s.rfind(u'.');
    if (dot != std::u16string::npos && (sep == std::u16string::npos || dot > sep)) {
        s = s.substr(0, dot);
    }
    if (ext && !ext->s.empty()) {
        if (ext->s[0] != u'.') s.push_back(u'.');
        s += ext->s;
    }
    return String::New(s);
}

String* Path::GetFullPath(String* p) {
    if (!p) throw gc_new<ArgumentNullException>(String::New(u"path"));
    std::string s = normSlashes(p->utf8());
    if (!isRootedUtf8(s)) {
        s = joinUtf8(isSaveLikePath(s) ? saveRootStr() : dataRootStr(), s);
    }

    // Preserve root prefix ("/", "sdmc:/", "C:/", etc.)
    std::string prefix;
    size_t pos = 0;
    auto colon = s.find(':');
    if (colon != std::string::npos && colon + 1 < s.size() && s[colon + 1] == '/') {
        prefix = s.substr(0, colon + 2);
        pos = colon + 2;
    } else if (!s.empty() && s[0] == '/') {
        prefix = "/";
        pos = 1;
    }

    std::vector<std::string> segs;
    while (pos < s.size()) {
        while (pos < s.size() && s[pos] == '/') pos++;
        if (pos >= s.size()) break;
        size_t next = s.find('/', pos);
        std::string seg = (next == std::string::npos) ? s.substr(pos) : s.substr(pos, next - pos);
        pos = (next == std::string::npos) ? s.size() : next + 1;
        if (seg == ".") continue;
        if (seg == "..") {
            if (!segs.empty()) segs.pop_back();
            continue;
        }
        segs.push_back(std::move(seg));
    }

    std::string out = prefix;
    for (size_t i = 0; i < segs.size(); i++) {
        if (i > 0) out.push_back('/');
        out += segs[i];
    }
    return String::FromUtf8(out);
}

bool Path::IsPathRooted(String* p) {
    if (!p || p->s.empty()) return false;
    return isRootedUtf8(p->utf8());
}

String* Path::GetTempPath() {
    std::string tmp = joinUtf8(saveRootStr(), "tmp");
    mkdirP(tmp);
    tmp.push_back('/');
    return String::FromUtf8(tmp);
}

} // namespace IO
} // namespace System
