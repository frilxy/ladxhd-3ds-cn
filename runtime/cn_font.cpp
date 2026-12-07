#include "cn_font.h"
#include "plat.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <unordered_map>
#include <vector>

extern "C" const uint8_t ladx_cn_glyphs[];

namespace cn {
namespace {
using ::Microsoft::Xna::Framework::Graphics::Texture2D;
constexpr int kAtlas = 256;
constexpr std::array<int, 4> kSizes{8, 10, 12, 16};

int face(int px) {
    const auto it = std::find(kSizes.begin(), kSizes.end(), px);
    return it == kSizes.end() ? 3 : static_cast<int>(it - kSizes.begin());
}
uint16_t u16(const uint8_t* p) { return static_cast<uint16_t>(p[0] | (p[1] << 8)); }
uint32_t u32(const uint8_t* p) { return static_cast<uint32_t>(u16(p)) | (static_cast<uint32_t>(u16(p + 2)) << 16); }

struct Glyph { const uint8_t* entry = nullptr; int side = 0; };
Glyph find(char16_t ch, int f) {
    const uint8_t* descriptor = ladx_cn_glyphs + 8 + f * 8;
    const auto* start = ladx_cn_glyphs + u32(descriptor);
    int px = kSizes[f], stride = 4 + px * ((px + 7) / 8);
    uint32_t low = 0, high = u32(descriptor + 4);
    while (low < high) {
        uint32_t mid = low + (high - low) / 2;
        auto* ptr = start + mid * stride;
        uint16_t key = u16(ptr);
        if (key == ch) return {ptr, px};
        if (key < ch) low = mid + 1;
        else high = mid;
    }
    return {};
}
Glyph lookup(char16_t ch, int f) {
    Glyph g = find(ch, f);
    if (!g.entry && f != 3) g = find(ch, 3);
    if (!g.entry) g = find(u'?', f);
    return g;
}
int step(Glyph g, int px) { return g.entry ? (g.entry[2] * px + g.side / 2) / g.side : px; }

// Atlas glyphs are uploaded once and never overwritten while a batch may refer
// to them. LA4 stores a 256x256 page in 64 KiB on 3DS.
struct Tile { Texture2D* tex; Rectangle rect; };
struct PageCache {
    std::vector<Texture2D*> pages;
    std::unordered_map<uint32_t, Tile> tiles;
    uint32_t used = 0;
};
PageCache cache[4];
Tile atlasTile(Glyph g, int f) {
    PageCache& c = cache[f];
    auto key = static_cast<uint32_t>(g.entry - ladx_cn_glyphs);
    auto found = c.tiles.find(key);
    if (found != c.tiles.end()) return found->second;
    const int px = kSizes[f], cell = px <= 8 ? 8 : 16, n = kAtlas / cell;
    const auto pageSize = static_cast<uint32_t>(n * n);
    int i = static_cast<int>(c.used % pageSize);
    if (c.pages.size() == c.used / pageSize) {
        auto* t = Texture2D::withFormat(kAtlas, kAtlas, static_cast<uint8_t>(plat::RawFormat::PicaLA4));
        if (!t || !t->tex) return {nullptr, {}};
        ::System::gc::pin(static_cast<::System::Object*>(t));
        c.pages.push_back(t);
    }
    Texture2D* tex = c.pages[c.used / pageSize];
    Rectangle r((i % n) * cell, (i / n) * cell, px, px);
    std::array<uint8_t, 16 * 16 * 4> pixels{};
    int rowbytes = (g.side + 7) / 8;
    for (int y = 0; y < px; ++y) {
        const auto* p = g.entry + 4 + (y * g.side / px) * rowbytes;
        auto row = rowbytes == 1 ? *p : u16(p);
        for (int x = 0; x < px; ++x)
            if (row & (1u << (x * g.side / px)))
                std::fill_n(pixels.data() + (y * px + x) * 4, 4, uint8_t{255});
    }
    tex->setPixels(r, pixels.data());
    ++c.used;
    return c.tiles.emplace(key, Tile{tex, r}).first->second;
}

bool invisible(char16_t ch) { return ch == u'\r' || ch == u'\u00ad' || ch == u'\u200b' || ch == u'\ufeff'; }

char16_t next(const std::u16string& str, size_t& i) {
    auto ch = str[i++];
    if (ch >= 0xd800 && ch <= 0xdbff && i < str.size() && str[i] >= 0xdc00 && str[i] <= 0xdfff) {
        ++i;
        return u'\ufffd';  // non-BMP player input gets one replacement rather than two
    }
    return ch;
}
}

float advance(char16_t ch, int px) {
    if (invisible(ch) || ch == u'\n') return 0;
    const int f = face(px);
    return static_cast<float>(step(lookup(ch, f), kSizes[f]));
}

Vector2 measure(::System::String* text, int px) {
    if (!text || text->s.empty()) return {0, 0};
    const int f = face(px), size = kSizes[f];
    int width = 0, maxWidth = 0, height = size;
    for (size_t i = 0; i < text->s.size();) {
        const auto ch = next(text->s, i);
        if (invisible(ch)) continue;
        if (ch == u'\n') { maxWidth = std::max(maxWidth, width); width = 0; height += size; }
        else width += step(lookup(ch, f), size);
    }
    return {static_cast<float>(std::max(width, maxWidth)), static_cast<float>(height)};
}

void draw(SpriteBatch* sb, ::System::String* text, Vector2 pos, Color color, int px) {
    draw(sb, text, pos, color, px, 0.0f, {0, 0}, {1, 1}, SpriteEffects::None, 0.0f, {});
}

void draw(SpriteBatch* sb, ::System::String* text, Vector2 pos, Color color, int px,
          float rotation, Vector2 origin, Vector2 scale, SpriteEffects effects,
          float depth, Nullable<Rectangle> clipping) {
    if (!sb || !text || text->s.empty() || scale.X <= 0 || scale.Y <= 0) return;
    const int f = face(px), size = kSizes[f];
    const Vector2 bounds = effects == SpriteEffects::None ? Vector2(0, 0) : measure(text, size);
    const int flags = static_cast<int>(effects);
    int x = 0, y = 0;
    for (size_t i = 0; i < text->s.size();) {
        auto ch = next(text->s, i);
        if (invisible(ch)) continue;
        if (ch == u'\n') { x = 0; y += size; continue; }
        auto g = lookup(ch, f);
        const int dx = step(g, size);
        if (g.entry && ch != u' ' && ch != u'\u3000' && ch != u'\u00a0') {
            auto tile = atlasTile(g, f);
            Rectangle r = tile.rect;
            int w = dx == 0 ? size : dx;
            r.Width = w;
            float gx = flags & 1 ? bounds.X - x - w : static_cast<float>(x);
            float gy = flags & 2 ? bounds.Y - y - size : static_cast<float>(y);
            // Game UI clips scrolling text in screen coordinates (no rotation/flips).
            if (clipping.HasValue && rotation == 0 && flags == 0) {
                auto clip = clipping.get_Value();
                float sx = pos.X + (gx - origin.X) * scale.X;
                float sy = pos.Y + (gy - origin.Y) * scale.Y;
                int left = static_cast<int>(std::ceil(std::max(0.0f, (clip.X - sx) / scale.X)));
                int top = static_cast<int>(std::ceil(std::max(0.0f, (clip.Y - sy) / scale.Y)));
                int right = static_cast<int>(std::floor(std::min(static_cast<float>(r.Width), (clip.X + clip.Width - sx) / scale.X)));
                int bottom = static_cast<int>(std::floor(std::min(static_cast<float>(r.Height), (clip.Y + clip.Height - sy) / scale.Y)));
                r = {r.X + left, r.Y + top, right - left, bottom - top};
                gx += left;
                gy += top;
            }
            if (tile.tex && r.Width > 0 && r.Height > 0)
                sb->Draw(tile.tex, pos, Nullable<Rectangle>(r), color, rotation, {origin.X - gx, origin.Y - gy}, scale, effects, depth);
        }
        x += dx;
    }
}
} // namespace cn

namespace MonoGame::Extended::BitmapFonts {
SizeF BitmapFont::MeasureString(::System::String* s) {
    auto bounds = ::cn::measure(s, get_LineHeight());
    return {bounds.X, bounds.Y};
}

void BitmapFontExtensions::DrawString(SB* sb, BitmapFont* font, ::System::String* s, V2 p, C c,
                                     ::System::Nullable<R> clip) {
    DrawString(sb, font, s, p, c, 0.0f, {0, 0}, {1, 1}, ::cn::SpriteEffects::None, 0.0f, clip);
}

void BitmapFontExtensions::DrawString(SB* sb, BitmapFont* font, ::System::String* s, V2 p, C c,
                                     float rotation, V2 origin, V2 scale, ::cn::SpriteEffects effects,
                                     float depth, ::System::Nullable<R> clip) {
    if (font) ::cn::draw(sb, s, p, c, font->get_LineHeight(), rotation, origin, scale, effects, depth, clip);
}
}
