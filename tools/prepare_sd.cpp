// prepare_sd: builds the SD card folder for ladxhd-3ds from the user's copy of
// Link's Awakening DX HD v2.0.6, in one program with no other dependency.
// It is what prepare_sd.sh does, for people without a compiler (the Windows release).
//
//   prepare_sd <LADX HD folder> [output folder]
//
// On Windows: drag the game folder onto prepare_sd.exe. The result is the folder
// "sd" next to the program: copy sd/3ds to the root of the console's SD card.
//
// Steps: copy Data/ and Content/, then SoundEffects.pack (mksfxpack.cpp),
// cache/textures.pak (texpack_tool.cpp), cache/animations.pak and cache/maps.pak.
// The last two are ports of tools/pack_animations.py and tools/pack_maps.py and
// must write the same bytes as those scripts: change both together.
//
// Build (see the Makefile target `prepare`): mksfxpack.cpp and texpack_tool.cpp are
// compiled with -Dmain=mksfxpack_main / -Dmain=texpack_tool_main and linked in.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

int mksfxpack_main(int argc, char** argv);
int texpack_tool_main(int argc, char** argv);

namespace fs = std::filesystem;
using Bytes = std::vector<uint8_t>;

namespace {

bool g_pause = false;   // Windows drag and drop: keep the console window open at the end

int finish(int code) {
    if (g_pause) {
        std::printf("\nPress Enter to close this window.\n");
        std::fflush(stdout);
        std::getchar();
    }
    return code;
}

bool readFile(const fs::path& p, Bytes& out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    return true;
}

bool writeFile(const fs::path& p, const Bytes& head, const Bytes& index, const std::vector<Bytes>& blobs) {
    std::error_code ec;
    fs::create_directories(p.parent_path(), ec);
    std::ofstream f(p, std::ios::binary | std::ios::trunc);
    if (!f) return false;
    f.write((const char*)head.data(), (std::streamsize)head.size());
    f.write((const char*)index.data(), (std::streamsize)index.size());
    for (const Bytes& b : blobs) f.write((const char*)b.data(), (std::streamsize)b.size());
    return (bool)f;
}

void put16(Bytes& v, uint32_t x) { v.push_back(x & 255); v.push_back((x >> 8) & 255); }
void put32(Bytes& v, uint32_t x) { for (int i = 0; i < 4; i++) v.push_back((x >> (8 * i)) & 255); }
void putTag(Bytes& v, const char* s) { v.insert(v.end(), s, s + std::strlen(s)); }
uint32_t get16(const uint8_t* p) { return p[0] | (p[1] << 8); }
uint32_t get32(const uint8_t* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24); }

std::string lower(std::string s) {
    for (char& c : s) if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
    return s;
}
bool endsWith(const std::string& s, const char* suf) {
    size_t n = std::strlen(suf);
    return s.size() >= n && s.compare(s.size() - n, n, suf) == 0;
}
bool startsWith(const std::string& s, const char* pre) { return s.rfind(pre, 0) == 0; }

struct Item { std::string rel; fs::path full; };

// Every file under root/sub, as lower-case '/'-separated paths relative to root.
std::vector<Item> walk(const fs::path& root, const char* sub) {
    std::vector<Item> v;
    std::error_code ec;
    for (fs::recursive_directory_iterator it(root / sub, ec), end; !ec && it != end; it.increment(ec)) {
        if (!it->is_regular_file()) continue;
        v.push_back({lower(fs::relative(it->path(), root).generic_string()), it->path()});
    }
    return v;
}

// Shared layout of animations.pak and maps.pak.
bool writePack(const fs::path& out, const char* magic, const std::vector<Item>& files, const std::vector<Bytes>& blobs, size_t& total) {
    size_t indexBytes = 0;
    for (const Item& f : files) indexBytes += 2 + f.rel.size() + 8;
    size_t offset = 16 + indexBytes;
    Bytes index;
    for (size_t i = 0; i < files.size(); i++) {
        put16(index, (uint32_t)files[i].rel.size());
        putTag(index, files[i].rel.c_str());
        put32(index, (uint32_t)offset);
        put32(index, (uint32_t)blobs[i].size());
        offset += blobs[i].size();
    }
    Bytes head;
    putTag(head, magic);
    put32(head, (uint32_t)files.size());
    put32(head, (uint32_t)index.size());
    total = offset;
    return writeFile(out, head, index, blobs);
}

// ---------------------------------------------------------------- animations.pak
bool packAnimations(const fs::path& root, const fs::path& out) {
    std::vector<Item> files;
    for (Item& it : walk(root, "Data/Animations"))
        if (endsWith(it.rel, ".ani")) files.push_back(std::move(it));
    std::sort(files.begin(), files.end(), [](const Item& a, const Item& b) { return a.rel < b.rel; });
    std::vector<Bytes> blobs(files.size());
    for (size_t i = 0; i < files.size(); i++)
        if (!readFile(files[i].full, blobs[i])) return false;
    size_t total = 0;
    if (!writePack(out, "LAANIPK1", files, blobs, total)) return false;
    std::printf("%zu files, %zu bytes\n", files.size(), total);
    return true;
}

// ---------------------------------------------------------------- maps.pak
bool wantedMapFile(const std::string& rel) {
    std::vector<std::string> parts;
    size_t pos = 0;
    while (true) {
        size_t e = rel.find('/', pos);
        parts.push_back(rel.substr(pos, e == std::string::npos ? e : e - pos));
        if (e == std::string::npos) break;
        pos = e + 1;
    }
    if (parts.size() == 2 && endsWith(parts[1], ".data")) return true;
    if (parts.size() == 3 && parts[1] == "maps") return endsWith(parts[2], ".map") || endsWith(parts[2], ".map.data");
    if (parts.size() == 4 && parts[1] == "maps" && parts[2] == "tilesets") return endsWith(parts[3], ".txt");
    return false;
}

// LZ4 block, greedy with a 4-byte hash: same choices as lz4_block() in pack_maps.py
// (the table always holds the latest position of every 4-byte key seen at a scan step).
Bytes lz4Block(const Bytes& data) {
    const size_t n = data.size();
    Bytes out;
    std::unordered_map<uint32_t, size_t> table;
    size_t anchor = 0, i = 0;
    auto emit = [&](size_t litBegin, size_t litEnd, bool hasMatch, size_t matchLen, size_t offset) {
        size_t lit = litEnd - litBegin;
        size_t tl = std::min<size_t>(lit, 15);
        size_t tm = hasMatch ? std::min<size_t>(matchLen - 4, 15) : 0;
        out.push_back((uint8_t)((tl << 4) | tm));
        if (lit >= 15) {
            size_t r = lit - 15;
            while (r >= 255) { out.push_back(255); r -= 255; }
            out.push_back((uint8_t)r);
        }
        out.insert(out.end(), data.begin() + (std::ptrdiff_t)litBegin, data.begin() + (std::ptrdiff_t)litEnd);
        if (!hasMatch) return;
        put16(out, (uint32_t)offset);
        if (matchLen - 4 >= 15) {
            size_t r = matchLen - 4 - 15;
            while (r >= 255) { out.push_back(255); r -= 255; }
            out.push_back((uint8_t)r);
        }
    };
    const long long limit = (long long)n - 12;
    while ((long long)i < limit) {
        uint32_t key = get32(&data[i]);
        auto found = table.find(key);
        bool has = found != table.end();
        size_t cand = has ? found->second : 0;
        table[key] = i;
        if (has && i - cand <= 65535) {
            size_t m = 4;
            const size_t maxm = n - 5 - i;
            while (m < maxm && data[cand + m] == data[i + m]) m++;
            emit(anchor, i, true, m, i - cand);
            i += m;
            anchor = i;
            continue;
        }
        i++;
    }
    emit(anchor, n, false, 0, 0);
    return out;
}

bool lz4Check(const Bytes& src, const Bytes& want) {
    Bytes out;
    size_t ip = 0;
    while (ip < src.size()) {
        uint8_t t = src[ip++];
        size_t lit = t >> 4;
        if (lit == 15) { uint8_t b; do { b = src[ip++]; lit += b; } while (b == 255); }
        out.insert(out.end(), src.begin() + (std::ptrdiff_t)ip, src.begin() + (std::ptrdiff_t)(ip + lit));
        ip += lit;
        if (ip >= src.size()) break;
        size_t off = get16(&src[ip]); ip += 2;
        size_t m = (t & 15) + 4;
        if ((t & 15) == 15) { uint8_t b; do { b = src[ip++]; m += b; } while (b == 255); }
        if (off == 0 || off > out.size()) return false;
        for (size_t k = 0; k < m; k++) out.push_back(out[out.size() - off]);
    }
    return out == want;
}

struct Gap { uint32_t srcSize, begin, end; };

// key -> gap for the XNB entries of textures.pak (texpack_gaps in pack_maps.py).
std::map<std::string, Gap> texpackGaps(const fs::path& pak) {
    std::map<std::string, Gap> gaps;
    Bytes b;
    if (!readFile(pak, b) || b.size() < 32 || std::memcmp(b.data(), "LADXTPK1", 8) != 0) return gaps;
    uint32_t count = get32(&b[12]), indexBytes = get32(&b[16]);
    if (b.size() < 32 + (size_t)indexBytes) return gaps;
    const uint8_t* idx = &b[32];
    size_t p = 0;
    for (uint32_t k = 0; k < count && p + 2 <= indexBytes; k++) {
        size_t n = get16(idx + p); p += 2;
        if (p + n + 36 > indexBytes) break;
        std::string key((const char*)idx + p, n); p += n;
        uint32_t srcSize = get32(idx + p);
        uint32_t w = get16(idx + p + 8), h = get16(idx + p + 10);
        uint8_t kind = idx[p + 19];
        uint32_t dataOff = get32(idx + p + 32);
        p += 36;
        if (kind == 1) gaps[key] = {srcSize, dataOff, dataOff + w * h * 4};
        else if (kind == 2) gaps[key] = {srcSize, dataOff, srcSize};
    }
    return gaps;
}

bool packMaps(const fs::path& root, const fs::path& out, const fs::path& texPak) {
    std::map<std::string, Gap> gaps = texpackGaps(texPak);
    std::vector<Item> all;
    for (Item& it : walk(root, "Data"))
        if (wantedMapFile(it.rel)) all.push_back(std::move(it));
    for (Item& it : walk(root, "Content"))
        if (endsWith(it.rel, ".xnb") && !startsWith(it.rel, "content/soundeffects/")) all.push_back(std::move(it));
    std::sort(all.begin(), all.end(), [](const Item& a, const Item& b) { return a.rel < b.rel; });

    std::vector<Item> files;
    std::vector<Bytes> blobs;
    int xnbGap = 0, xnbWhole = 0, packedLz4 = 0;
    for (Item& it : all) {
        Bytes data;
        if (!readFile(it.full, data)) return false;
        if (endsWith(it.rel, ".xnb")) {
            auto g = gaps.find(it.rel);
            if (g != gaps.end() && g->second.srcSize == data.size() && g->second.begin <= g->second.end && g->second.end <= data.size()) {
                Bytes x;
                putTag(x, "XGAP");
                put32(x, g->second.begin);
                put32(x, g->second.end - g->second.begin);
                put32(x, (uint32_t)data.size());
                x.insert(x.end(), data.begin(), data.begin() + g->second.begin);
                x.insert(x.end(), data.begin() + g->second.end, data.end());
                data = std::move(x);
                xnbGap++;
            } else if (data.size() <= 512 * 1024) {
                xnbWhole++;
            } else {
                continue;
            }
        }
        files.push_back(std::move(it));
        blobs.push_back(std::move(data));
    }
    for (Bytes& b : blobs) {
        if (b.size() < 8192) continue;
        Bytes c = lz4Block(b);
        if ((double)(c.size() + 8) < (double)b.size() * 0.8) {
            if (!lz4Check(c, b)) { std::fprintf(stderr, "maps.pak: LZ4 self-check failed\n"); return false; }
            Bytes x;
            putTag(x, "LZ4M");
            put32(x, (uint32_t)b.size());
            x.insert(x.end(), c.begin(), c.end());
            b = std::move(x);
            packedLz4++;
        }
    }
    size_t total = 0;
    if (!writePack(out, "LAMAPPK1", files, blobs, total)) return false;
    std::printf("%zu files (%d compressed, %d + %d XNB), %zu bytes\n", files.size(), packedLz4, xnbGap, xnbWhole, total);
    return true;
}

// ---------------------------------------------------------------- driver
bool hasGame(const fs::path& p) {
    std::error_code ec;
    return fs::is_directory(p / "Data", ec) && fs::is_directory(p / "Content", ec);
}

// Accepts the folder with Data/ and Content/, or a folder up to two levels above it.
bool findGame(const fs::path& start, fs::path& game, int depth = 0) {
    if (hasGame(start)) { game = start; return true; }
    if (depth >= 2) return false;
    std::error_code ec;
    for (fs::directory_iterator it(start, ec), end; !ec && it != end; it.increment(ec))
        if (it->is_directory() && findGame(it->path(), game, depth + 1)) return true;
    return false;
}

fs::path programDir(const char* argv0) {
#ifdef _WIN32
    char buf[MAX_PATH * 4];
    DWORD n = GetModuleFileNameA(nullptr, buf, sizeof buf);
    if (n > 0 && n < sizeof buf) return fs::path(std::string(buf, n)).parent_path();
#endif
    (void)argv0;
    return fs::current_path();
}

int run(std::vector<std::string> a) {
    std::vector<char*> argv;
    for (std::string& s : a) argv.push_back(s.data());
    argv.push_back(nullptr);
    std::fflush(stdout);
    return a[0] == "mksfxpack" ? mksfxpack_main((int)a.size(), argv.data()) : texpack_tool_main((int)a.size(), argv.data());
}

} // namespace

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    // Started by double click or drag and drop: the console belongs to us alone.
    DWORD pids[2];
    g_pause = GetConsoleProcessList(pids, 2) <= 1;
#endif
    if (argc < 2 || argc > 3) {
        std::printf(
            "prepare_sd: builds the SD card folder for Link's Awakening DS HD (3DS).\n\n"
#ifdef _WIN32
            "Drag your \"Link's Awakening DX HD\" folder (the one with Data and Content)\n"
            "onto prepare_sd.exe, or run:  prepare_sd.exe \"<game folder>\" [output folder]\n");
#else
            "usage: prepare_sd \"<game folder with Data/ and Content/>\" [output folder]\n");
#endif
        return finish(1);
    }
    fs::path game;
    if (!findGame(fs::path(argv[1]), game)) {
        std::fprintf(stderr, "Error: no Data and Content folders found in \"%s\".\n", argv[1]);
        return finish(1);
    }
    const fs::path out = argc == 3 ? fs::path(argv[2]) : programDir(argv[0]) / "sd";
    const fs::path dest = out / "3ds" / "ladxhd";
    std::error_code ec;
    fs::create_directories(dest / "cache", ec);
    if (ec) {
        std::fprintf(stderr, "Error: cannot create \"%s\".\n", dest.string().c_str());
        return finish(1);
    }

    std::printf("Game folder: %s\n\n[1/5] Copying Data and Content (about 80 MB)...\n", game.string().c_str());
    std::fflush(stdout);
    for (const char* d : {"Data", "Content"}) {
        fs::copy(game / d, dest / d, fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
        if (ec) {
            std::fprintf(stderr, "Error: copying %s failed: %s\n", d, ec.message().c_str());
            return finish(1);
        }
    }

    std::printf("[2/5] Sound effect pack...\n");
    if (run({"mksfxpack", "--quiet", (game / "Content" / "SoundEffects").string(), (dest / "Content" / "SoundEffects.pack").string()}) != 0) {
        std::fprintf(stderr, "Error: the sound effect pack failed.\n");
        return finish(1);
    }

    std::printf("[3/5] Texture pack...\n");
    const std::string tex = (dest / "cache" / "textures.pak").string();
    if (run({"texpack_tool", "build", game.string(), tex}) != 0 || run({"texpack_tool", "verify", game.string(), tex}) != 0) {
        std::fprintf(stderr, "Error: the texture pack failed.\n");
        return finish(1);
    }

    std::printf("[4/5] Animation pack... ");
    if (!packAnimations(game, dest / "cache" / "animations.pak")) {
        std::fprintf(stderr, "\nError: the animation pack failed.\n");
        return finish(1);
    }

    std::printf("[5/5] Map pack... ");
    std::fflush(stdout);
    if (!packMaps(game, dest / "cache" / "maps.pak", dest / "cache" / "textures.pak")) {
        std::fprintf(stderr, "\nError: the map pack failed.\n");
        return finish(1);
    }

    std::printf("\nDone: %s\n", (out / "3ds").string().c_str());
    std::printf("Copy that \"3ds\" folder to the root of the SD card (merge it with the one already there),\n"
                "then install ladxhd3ds.cia with FBI.\n");
    return finish(0);
}
