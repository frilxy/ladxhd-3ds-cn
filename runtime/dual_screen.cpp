// Bottom screen (320x240) of the 3DS port.
//
// Native UI uses Simplified Chinese independent of the HD game language. Artwork
// and game state still come from the HD resources; the Chinese .lng files supply
// shared menu labels and map names when installed.
//
// Screen modes:
//   * Intro / title / file select: an animated panorama that continues the top-screen
//     intro scene below it (storm at sea, beach, title), plus a logo card and hints.
//   * In game: three tabs (Inventory, Map, Settings) with a tab bar at the bottom.
//     START pauses like the HD (inventory with button controls -> settings -> resume) and
//     SELECT jumps to the map; the HD inventory and the HD options menu no longer open on
//     the top screen, so no menu is ever shown twice. The Settings tab always pauses.
//
// The frame loop must not allocate: managed strings are built only when their content
// changes and are kept alive through GC roots.

#include "dual_screen.h"
#include "cn_font.h"
#include "cn_terms.h"
#include "types.h"
#include "plat.h"

#include <algorithm>
#include <cstdarg>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

namespace dual {

using ::Microsoft::Xna::Framework::Color;
using ::Microsoft::Xna::Framework::Matrix;
using ::Microsoft::Xna::Framework::Nullable;
using ::Microsoft::Xna::Framework::Point;
using ::Microsoft::Xna::Framework::Rectangle;
using ::Microsoft::Xna::Framework::Vector2;
using ::Microsoft::Xna::Framework::Vector3;
using ::Microsoft::Xna::Framework::Graphics::BlendState;
using ::Microsoft::Xna::Framework::Graphics::GraphicsDevice;
using ::Microsoft::Xna::Framework::Graphics::RasterizerState;
using ::Microsoft::Xna::Framework::Graphics::RenderTarget2D;
using ::Microsoft::Xna::Framework::Graphics::SamplerState;
using ::Microsoft::Xna::Framework::Graphics::SpriteBatch;
using ::Microsoft::Xna::Framework::Graphics::SpriteEffects;
using ::Microsoft::Xna::Framework::Graphics::SpriteFont;
using ::Microsoft::Xna::Framework::Graphics::SpriteSortMode;
using ::Microsoft::Xna::Framework::Graphics::Texture2D;
using ::ProjectZ::Game1;
using ::ProjectZ::Base::UI::UiRectangle;
using ::ProjectZ::InGame::Controls::ControlHandler;
using ::ProjectZ::InGame::GameObjects::Base::Animator;
using ::ProjectZ::InGame::Graphics::DictAtlasEntry;
using ::ProjectZ::InGame::Graphics::DrawHelper;
using ::ProjectZ::InGame::Graphics::HdTexture;
using ::ProjectZ::InGame::Graphics::ItemDrawHelper;
using ::ProjectZ::InGame::Graphics::Resources;
using ::ProjectZ::InGame::Map::Camera;
using ::ProjectZ::InGame::Map::Map;
using ::ProjectZ::InGame::Map::MapManager;
using ::ProjectZ::InGame::Overlay::HUDOverlay;
using ::ProjectZ::InGame::Overlay::InventoryOverlay;
using ::ProjectZ::InGame::Overlay::ItemSlotOverlay;
using ::ProjectZ::InGame::Overlay::MapOverlay;
using ::ProjectZ::InGame::Overlay::OverlayManager;
using ::ProjectZ::InGame::Overlay::OverlayManager_MenuState;
using ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad;
using ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad;
using ::ProjectZ::InGame::Screens::IntroScreen;
using ::ProjectZ::InGame::Screens::IntroScreen_States;
using ::ProjectZ::InGame::Screens::MenuScreen;
using ::ProjectZ::InGame::Screens::ScreenManager;
using ::ProjectZ::InGame::Things::GameItemCollected;
using ::ProjectZ::InGame::Things::GameManager;
using ::ProjectZ::InGame::Things::GameManager_MiniMap;
using ::ProjectZ::InGame::Things::GameManager_MiniMapTile;
using ::ProjectZ::InGame::Things::GameSettings;
using ::ProjectZ::InGame::Things::Language;
using ::ProjectZ::InGame::Things::Values;
using ::System::String;

// [heartsize] Size of the hearts on the top screen (1x-3x; the HD's own value is the UI
// scale, 1x on the 400x240 screen). Saved in the HD settings file (SettingsSaveLoad,
// key "PortHeartScale", gen/part06.cpp).
int g_heartScale = 2;
// [hudpanel] Parchment boxes behind the top-screen HUD (hearts, rupees, keys, item slots).
// Off by default = the Switch remake look, sprites straight over the game. Key "PortHudPanel".
int g_hudPanel = 0;
int g_modernRupees = 1;
int g_textScale = 1;   // [textsize] dialog box scale (Video "Text Size"), key "PortTextScale"   // [rupees] Modern Rupees (Video), on by default
// [zoom15] 3DS zoom steps (GameSettings.GameScale 1..3): 1x, 2x, 3x (4 = Auto).
// The fractional middle step (1.5x, then 1.875x) was dropped for beta 0.9 (user request).
float zoomForStep(int step) {
    static const float k[] = {1.0f, 1.0f, 2.0f, 3.0f};
    return k[std::clamp(step, 0, 3)];
}

namespace {

// ============================================================================ constants

constexpr int SCREEN_W = 320;
constexpr int SCREEN_H = 240;
constexpr int CONTENT_H = 208;   // tab bar below
constexpr int TAB_Y = 208;

// XNA Buttons bits as produced by plat::input().pad
constexpr uint32_t PAD_START = 16u;
constexpr uint32_t PAD_BACK  = 32u;          // SELECT
constexpr uint32_t PAD_ZR    = 4194304u;     // RightTrigger
constexpr uint32_t PAD_ZL    = 8388608u;     // LeftTrigger
constexpr uint32_t PAD_UP    = 1u, PAD_DOWN = 2u, PAD_LEFT = 4u, PAD_RIGHT = 8u;   // D-pad
constexpr uint32_t PAD_L     = 256u, PAD_R = 512u;                                // shoulders
constexpr uint32_t PAD_A     = 4096u, PAD_B = 8192u, PAD_X = 16384u, PAD_Y = 32768u;
constexpr uint32_t STICK_UP  = 268435456u, STICK_DOWN = 536870912u;               // circle pad
constexpr uint32_t STICK_LEFT = 2097152u, STICK_RIGHT = 1073741824u;

// HD interface colours (InterfaceButton / InterfaceToggle / InterfaceSlider defaults).
const Color kBlack     (0, 0, 0, 255);
const Color kWhite     (255, 255, 255, 255);
const Color kBtn       (40, 64, 128, 255);
const Color kBtnSel    (90, 110, 170, 255);
const Color kBtnOff    (100, 100, 100, 255);
const Color kTogOnBg   (90, 110, 170, 255);
const Color kTogOnKnob (40, 64, 128, 255);
const Color kTogOffBg  (188, 188, 188, 255);
const Color kTogOffKnob(79, 79, 79, 255);
const Color kSliderBg  (79, 79, 79, 255);
// HD inventory panel: (255,255,220) at 75% over a dark backdrop, as the HD shows it.
const Color kPaper     (191, 191, 165, 255);
const Color kRed       (200, 40, 40, 255);
// Flat versions of the HD slot shading (black at 15% / 25% over the paper), drawn opaque so
// nothing is blended: the bottom screen only uses solid palette colours.
const Color kPaperShade (162, 162, 140, 255);
const Color kPaperShade2(143, 143, 124, 255);
const Color kInk        (16, 16, 32, 255);       // label / card background
const Color kSeaDark    (16, 0, 104, 255);       // HD intro ocean bottom, used for outlines

// Solid label: dark fill with a 1px HD-blue border.
void drawSolidBox(struct DrawCtx& c, int x, int y, int w, int h);

// Only used for whole-screen flashes/fades (uniform colour, quantised to 3 steps).
Color premul(Color c, float a) {
    a = std::clamp(a, 0.0f, 1.0f);
    return Color(static_cast<int>(c.R * a), static_cast<int>(c.G * a), static_cast<int>(c.B * a), static_cast<int>(255 * a));
}

enum TopHudBits : int { HUD_HEARTS = 1 << 0, HUD_RUPEES = 1 << 1, HUD_ITEMS = 1 << 2 };

enum class Tab : int { Inventory = 0, Map = 1, Settings = 2, Journey = 3 };   // Inventory = the Items page
enum class Mode : int { Boot, Intro, Menu, Game };

enum BtnId : int {
    BTN_TAB_BASE     = 100,   // + Tab
    BTN_INV_HAND     = 200,   // + hand slot 0..5
    BTN_INV_ITEM     = 220,   // + bag slot 0..n
    BTN_MAP_VIEW     = 260,
    BTN_ZOOM_OUT     = 261,
    BTN_ZOOM_IN      = 262,
    BTN_TELEPORT     = 263,
    BTN_MAP_TOGGLE   = 264,
    BTN_SET_CAT      = 300,   // + category; +100/+101 page arrows
    BTN_SET_ROW      = 520,   // + row (toggle / whole row)
    BTN_SET_PREV     = 560,   // + row
    BTN_SET_NEXT     = 600,   // + row
    BTN_SET_LIST     = 640,   // list background (drag to scroll)
    BTN_SET_SAVE     = 650,
    BTN_SET_QUIT     = 651,
    BTN_SET_YES      = 652,
    BTN_SET_NO       = 653,
    BTN_SET_RESUME   = 654,
    BTN_INTRO_TAP    = 700,
};

struct Btn { int id, x, y, w, h; };

// ============================================================================ state

Mode   g_mode = Mode::Boot;
Mode   g_prevMode = Mode::Boot;
float  g_fade = 1.0f;            // black overlay used for mode transitions
int    g_frame = 0;
int    g_topHudMask = HUD_HEARTS;
Tab    g_tab = Tab::Inventory;

std::vector<Btn> g_btnsNow;
std::vector<Btn> g_btnsLast;
bool     g_prevTouch = false;
uint32_t g_prevPad = 0;
int      g_pressId = -1;         // button under the finger when the touch started
int      g_touchX = 0, g_touchY = 0, g_startX = 0, g_startY = 0;
bool     g_dragMoved = false;

// Inventory interaction
int  g_armedHand = -1;           // hand slot waiting for an item
int  g_armedTimer = 0;
int  g_dragKind = 0;             // 0 none, 1 bag item, 2 hand item
int  g_dragIndex = -1;

// Map tab
int   g_mapZoom = 2;             // 1..3
bool  g_mapIsland = false;       // in a dungeon: show the island instead
bool  g_mapPanned = false;
float g_mapPanX = 0, g_mapPanY = 0, g_panOrgX = 0, g_panOrgY = 0;
int   g_selX = -1, g_selY = -1;  // selected overworld room
float g_selPop = 0;              // pop-in animation for the selection label/icon

// Settings tab
int  g_setCat = 0;
int  g_setScroll = 0;
int  g_setScrollOrg = 0;
int  g_savedTimer = 0;
bool g_quitConfirm = false;
bool g_pausedByUs = false;
bool g_settingsDirty = false;

std::string g_scenario;         // host test scenario (LADXHD_TEST_SCENARIO)

// Cached object pointers (never freed by the game)
MenuScreen* g_menuScreen = nullptr;
RasterizerState* g_scissorRs = nullptr;

// ============================================================================ managed text cache

int g_langStamp = 0;             // invalidates text cached before the HD language is available

// GC roots must point at the Object sub-object (String derives from Object virtually),
// so every rooted String* is mirrored by an Object* anchor.
struct Txt {
    String* s = nullptr;
    ::System::Object* anchor = nullptr;
    int stamp = -1;
    int value = INT32_MIN;
    float w = 0, h = 0;
    bool rooted = false;
};

void txtRoot(Txt& t) {
    if (!t.rooted) {
        ::System::gc::addRoot(&t.anchor);
        t.rooted = true;
    }
}

void txtSet(Txt& t, String* s) {
    t.s = s;
    t.anchor = s ? static_cast<::System::Object*>(s) : nullptr;
}

constexpr int kUiSmallPx = 8;
constexpr int kUiBodyPx = 10;
constexpr int kUiHeaderPx = 12;

void txtMeasure(Txt& t) {
    Vector2 m = t.s ? ::cn::measure(t.s, kUiBodyPx) : Vector2(0, 0);
    t.w = m.X;
    t.h = m.Y;
}

String* managed(const char* s) { return String::FromUtf8(std::string(s)); }

// Load the PC Chinese UI and map text directly into a separate dictionary. Never
// change the HD language index or refresh/repoint its active textures to read UI text.
// The fixed Chinese HD language can share its table; a separate table is only
// needed by host builds or when HD draws another language.
String* uiCnStr(const char* key, const char* fallback = nullptr) {
    using UiStrings = ::System::Collections::Generic::Dictionary<String*, String*>;
    using GameFS = ::ProjectZ::InGame::Things::GameFS;
    static UiStrings* strings = nullptr;
    auto* lang = Game1::LanguageManager;
    const bool liveIsChinese = lang && lang->_languageStrings && lang->CurrentLanguageCode &&
                               lang->CurrentLanguageCode->s == u"chn";
    if (!liveIsChinese && !strings && lang && lang->_languageStrings && Values::PathDataFolder) {
        strings = ::System::gc_new<UiStrings>(
            static_cast<::System::Collections::Generic::IEqualityComparer<String*>*>(
                ::System::StringComparer::get_OrdinalIgnoreCase()));
        ::System::gc::pin(static_cast<::System::Object*>(strings));
        auto* dir = ::System::IO::Path::Combine(Values::PathDataFolder, managed("Languages"));
        for (const char* file : {"chn.lng", "dialog_chn.lng"}) {
            auto* path = ::System::IO::Path::Combine(dir, managed(file));
            if (GameFS::Exists(path)) lang->LoadFile(strings, path);
        }
    }
    auto* strKey = managed(key);
    String* value = nullptr;
    auto* chinese = liveIsChinese ? lang->get_Strings() : strings;
    if (chinese && chinese->TryGetValue(strKey, value) && value && !value->s.empty()) {
        // Some PC menu entries are still in English. Keep the port's Chinese
        // fallback in that case (numeric/ASCII-only labels use the fallback too).
        // The shipped Chinese dungeon names retain an English "Level N--"
        // first line. Keep the actual dungeon name and replace only that prefix.
        if (std::strncmp(key, "map_level_", 10) == 0 && value->s.compare(0, 6, u"Level ") == 0) {
            const size_t end = value->s.find(u"--", 6);
            if (end != std::u16string::npos)
                return ::cn::terms(String::New(u"第 " + value->s.substr(6, end - 6) + u" 座迷宫" + value->s.substr(end + 2)));
        }
        if (!fallback || std::any_of(value->s.begin(), value->s.end(), [](char16_t c) {
            return c >= 0x3400 && c <= 0x9fff;
        })) return ::cn::terms(value);
    }
    if (!fallback && lang && lang->_languageStrings && lang->_languageStrings->get_Length() != 0 &&
        lang->_languageStrings->at(0)->TryGetValue(strKey, value) && value) return ::cn::terms(value);
    return ::cn::terms(managed(fallback ? fallback : ""));
}

// Legacy settings helpers still consume the live language; the current layout
// uses uiCnStr instead.
String* lngStr(const char* key, const char* fallback = nullptr) {
    auto* lang = Game1::LanguageManager;
    auto* def = managed(fallback ? fallback : key);
    return lang ? lang->GetString(managed(key), def, false, false) : def;
}

Txt& lng(Txt& t, const char* key, const char* fallback = nullptr) {
    if (t.stamp == g_langStamp && t.s) return t;
    txtRoot(t);
    txtSet(t, uiCnStr(key, fallback));
    t.stamp = g_langStamp;
    txtMeasure(t);
    return t;
}

Txt& lit(Txt& t, const char* s) {
    if (t.stamp == g_langStamp && t.s) return t;
    txtRoot(t);
    txtSet(t, managed(s));
    t.stamp = g_langStamp;
    txtMeasure(t);
    return t;
}

// Formatted text that depends on one integer value.
Txt& fmt(Txt& t, int value, const char* f, const char* a = "") {
    if (t.stamp == g_langStamp && t.value == value && t.s) return t;
    txtRoot(t);
    char buf[160];
    std::snprintf(buf, sizeof(buf), f, a, value);
    txtSet(t, managed(buf));
    t.stamp = g_langStamp;
    t.value = value;
    txtMeasure(t);
    return t;
}

// Arbitrary managed string (e.g. built from two .lng entries); rebuilt when `value` changes.
Txt& own(Txt& t, int value, String* s) {
    txtRoot(t);
    txtSet(t, s);
    t.stamp = g_langStamp;
    t.value = value;
    txtMeasure(t);
    return t;
}

// ============================================================================ game helpers

void playSfx(const char* key) {
    auto* am = Game1::AudioManager;
    if (!am || !Resources::SoundEffects) return;
    static std::vector<std::pair<const char*, String*>> cache;
    String* k = nullptr;
    for (auto& e : cache) if (e.first == key) k = e.second;
    if (!k) {
        k = managed(key);
        ::System::gc::pin(static_cast<::System::Object*>(k));
        cache.emplace_back(key, k);
    }
    if (Resources::SoundEffects->ContainsKey(k)) am->PlaySoundEffect_s_b_f_f_b_f(k, true, 1.0f, 0.0f, false, 0.0f);
}
void sfxSelect() { playSfx("D360-10-0A"); }   // HD cursor move
void sfxEquip()  { playSfx("D360-19-13"); }   // HD equip / map open
void sfxClick()  { playSfx("D360-21-15"); }   // HD menu confirm
void sfxBump()   { playSfx("D360-09-09"); }   // HD "can't do that"

String* screenStr(const char* id) {
    static String* s_game = nullptr;
    static String* s_menu = nullptr;
    static String* s_intro = nullptr;
    String** slot = (std::strcmp(id, "GAME") == 0) ? &s_game : (std::strcmp(id, "MENU") == 0) ? &s_menu : &s_intro;
    if (!*slot) {
        *slot = managed(id);
        ::System::gc::pin(static_cast<::System::Object*>(*slot));
    }
    return *slot;
}

bool hasItem(GameManager* gm, const char* key) {
    static std::vector<std::pair<const char*, String*>> cache;
    if (!gm) return false;
    String* k = nullptr;
    for (auto& e : cache) if (e.first == key) k = e.second;
    if (!k) {
        k = managed(key);
        ::System::gc::pin(static_cast<::System::Object*>(k));
        cache.emplace_back(key, k);
    }
    return gm->GetItem(k) != nullptr;
}

GameItemCollected* getItem(GameManager* gm, const char* key) {
    static std::vector<std::pair<const char*, String*>> cache;
    if (!gm) return nullptr;
    String* k = nullptr;
    for (auto& e : cache) if (e.first == key) k = e.second;
    if (!k) {
        k = managed(key);
        ::System::gc::pin(static_cast<::System::Object*>(k));
        cache.emplace_back(key, k);
    }
    return gm->GetItem(k);
}

void clearUiRect(UiRectangle* r) {
    if (!r) return;
    r->BackgroundColor = Color(0, 0, 0, 0);
    r->BlurColor = Color(0, 0, 0, 0);
    r->Rectangle = Rectangle(0, 0, 0, 0);
}

// [rupees] "Modern Rupees" (Video): rupee colours as in the later Zeldas: 1 green,
// 5/10 blue, 20/30 red, 200 silver; the HUD icon turns green. Only the game's own
// rupee sprites are used, recoloured where the colour does not exist (blue 5 with
// the green one's shine frames, silver 200, green HUD icon). The item sprites are
// re-checked every frame because the game rebuilds them (language, Classic Sprites).
namespace {
struct RupeePal { uint8_t from[3][3]; uint8_t to[3][3]; int n; };
const RupeePal kGreenToBlue = {{{34, 179, 74}, {33, 74, 42}}, {{112, 168, 248}, {0, 0, 255}}, 2};
const RupeePal kBlueToSilver = {{{112, 168, 248}, {0, 0, 255}}, {{236, 236, 244}, {136, 144, 160}}, 2};
const RupeePal kHudToGreen = {{{255, 251, 140}, {206, 0, 41}, {82, 0, 33}}, {{184, 248, 136}, {34, 179, 74}, {33, 74, 42}}, 3};

// Copy of `src` (`frames` animation frames, ItemDrawHelper steps Width + TextureScale)
// in its own texture, colours mapped by nearest palette entry.
DictAtlasEntry* recolorEntry(DictAtlasEntry* src, int frames, const RupeePal& pal) {
    if (!src || !src->Texture) return nullptr;
    const Rectangle r = src->ScaledRectangle;
    const int step = (int)r.Width + std::max<int>(1, (int)src->TextureScale);
    const int w = (frames - 1) * step + r.Width, h = r.Height;
    if (r.Width <= 0 || h <= 0 || w > 256 || h > 256 || r.X + w > src->Texture->w || r.Y + h > src->Texture->h) return nullptr;
    std::vector<uint8_t> px((size_t)w * h * 4);
    src->Texture->getPixels(Rectangle(r.X, r.Y, w, h), px.data());
    for (size_t i = 0; i < px.size(); i += 4) {
        if (px[i + 3] == 0) continue;
        int best = -1, bestD = 48 * 48 * 3;
        for (int k = 0; k < pal.n; ++k) {
            int d = 0;
            for (int c = 0; c < 3; ++c) { int e = (int)px[i + c] - pal.from[k][c]; d += e * e; }
            if (d < bestD) { bestD = d; best = k; }
        }
        if (best >= 0) for (int c = 0; c < 3; ++c) px[i + c] = pal.to[best][c];
    }
    Texture2D* tex = Texture2D::fromRGBA(w, h, px);
    if (!tex || !tex->tex) return nullptr;
    auto* e = ::System::gc_alloc<DictAtlasEntry>()->__ctor(tex, src->SourceRectangle, src->Origin, src->TexelScale);
    e->SourceRectangle.X -= r.X; e->SourceRectangle.Y -= r.Y;
    e->ScaledRectangle = Rectangle(0, 0, r.Width, r.Height);
    e->ScaledOrigin = src->ScaledOrigin;
    e->TextureScale = src->TextureScale;
    e->Scale = src->Scale;
    ::System::gc::pin(static_cast<::System::Object*>(tex));
    ::System::gc::pin(static_cast<::System::Object*>(e));
    return e;
}

// One cached recolour per (source sprite, palette).
DictAtlasEntry* recolorCached(DictAtlasEntry* src, int frames, const RupeePal& pal) {
    struct C { DictAtlasEntry* src; const RupeePal* pal; DictAtlasEntry* out; };
    static std::vector<C> s_cache;
    for (auto& c : s_cache) if (c.src == src && c.pal == &pal) return c.out;
    DictAtlasEntry* out = recolorEntry(src, frames, pal);
    if (src) ::System::gc::pin(static_cast<::System::Object*>(src));
    s_cache.push_back({src, &pal, out});
    return out;
}

struct RupeeSlot { const char* name; DictAtlasEntry* orig; bool origAnim; DictAtlasEntry* applied; ::ProjectZ::InGame::Things::GameItem* item; };
RupeeSlot s_rupeeSlots[] = {
    {"ruby", nullptr, false, nullptr, nullptr},        // 1: blue -> green
    {"rubyGreen", nullptr, false, nullptr, nullptr},   // 5 (shining): green -> blue
    {"ruby5", nullptr, false, nullptr, nullptr},       // 5: red -> blue
    {"ruby200", nullptr, false, nullptr, nullptr},     // 200: blue -> silver
};
DictAtlasEntry* s_hudOrig = nullptr;
DictAtlasEntry* s_hudApplied = nullptr;
DictAtlasEntry* s_heartOrig = nullptr;
DictAtlasEntry* s_heartApplied = nullptr;

// Classic Zelda red heart strip (5 frames: full, 3/4, 1/2, 1/4, empty) with subtle
// dark interior fill so empty/partial hearts read cleanly without a HUD background panel.
DictAtlasEntry* recolorHeartEntry(DictAtlasEntry* src) {
    if (!src || !src->Texture) return nullptr;
    const Rectangle r = src->ScaledRectangle;
    const int step = r.Width + std::max<int>(1, static_cast<int>(src->TextureScale));
    const int w = 4 * step + r.Width, h = r.Height;
    if (r.Width <= 0 || h <= 0 || w > 256 || h > 256 || r.X + w > src->Texture->w || r.Y + h > src->Texture->h) return nullptr;
    std::vector<uint8_t> px(static_cast<size_t>(w) * h * 4);
    src->Texture->getPixels(Rectangle(r.X, r.Y, w, h), px.data());

    std::vector<uint8_t> interior(static_cast<size_t>(r.Width) * h, 0);
    for (int ly = 0; ly < h; ++ly) {
        for (int lx = 0; lx < r.Width; ++lx) {
            size_t idx = (static_cast<size_t>(ly) * w + lx) * 4;
            if (px[idx + 3] > 0 && static_cast<int>(px[idx]) + px[idx + 1] + px[idx + 2] > 24)
                interior[static_cast<size_t>(ly) * r.Width + lx] = 1;
        }
    }
    for (int f = 0; f < 5; ++f) {
        for (int ly = 0; ly < h; ++ly) {
            for (int lx = 0; lx < r.Width; ++lx) {
                size_t idx = (static_cast<size_t>(ly) * w + f * step + lx) * 4;
                uint8_t cr = px[idx], cg = px[idx + 1], cb = px[idx + 2], ca = px[idx + 3];
                if (ca == 0) {
                    if (interior[static_cast<size_t>(ly) * r.Width + lx]) {
                        px[idx] = 48; px[idx + 1] = 24; px[idx + 2] = 24; px[idx + 3] = 255;
                    }
                    continue;
                }
                if (static_cast<int>(cr) + cg + cb <= 24) {
                    px[idx] = 16; px[idx + 1] = 8; px[idx + 2] = 8; px[idx + 3] = 255;
                } else if (cr >= 160) {
                    px[idx] = 232; px[idx + 1] = 32; px[idx + 2] = 32; px[idx + 3] = 255;
                } else {
                    px[idx] = 168; px[idx + 1] = 16; px[idx + 2] = 24; px[idx + 3] = 255;
                }
            }
        }
    }
    Texture2D* tex = Texture2D::fromRGBA(w, h, px);
    if (!tex || !tex->tex) return nullptr;
    auto* e = ::System::gc_alloc<DictAtlasEntry>()->__ctor(tex, src->SourceRectangle, src->Origin, src->TexelScale);
    e->SourceRectangle.X -= r.X; e->SourceRectangle.Y -= r.Y;
    e->ScaledRectangle = Rectangle(0, 0, r.Width, r.Height);
    e->ScaledOrigin = src->ScaledOrigin;
    e->TextureScale = src->TextureScale;
    e->Scale = src->Scale;
    ::System::gc::pin(static_cast<::System::Object*>(tex));
    ::System::gc::pin(static_cast<::System::Object*>(e));
    return e;
}

DictAtlasEntry* recolorHeartCached(DictAtlasEntry* src) {
    struct C { DictAtlasEntry* src; DictAtlasEntry* out; };
    static std::vector<C> s_cache;
    for (auto& c : s_cache) if (c.src == src) return c.out;
    DictAtlasEntry* out = recolorHeartEntry(src);
    if (src) ::System::gc::pin(static_cast<::System::Object*>(src));
    s_cache.push_back({src, out});
    return out;
}
} // namespace

void syncHearts() {
    DictAtlasEntry* cur = ItemDrawHelper::SpriteHeart;
    if (cur && cur != s_heartApplied) { s_heartOrig = cur; s_heartApplied = nullptr; }
    if (s_heartOrig) {
        if (auto* h = recolorHeartCached(s_heartOrig)) {
            ItemDrawHelper::SpriteHeart = h;
            ItemDrawHelper::RecHeart = h->ScaledRectangle;
            s_heartApplied = h;
        }
    }
}


void syncRupees(GameManager* gm) {
    auto* im = gm ? gm->ItemManager : nullptr;
    if (!im || !im->_items) return;
    // names made once (this runs every frame)
    static String* s_names[6] = {};
    if (!s_names[0]) {
        const char* n[6] = {"ruby", "rubyGreen", "ruby5", "ruby200", "rubyGreen", "rubyBlue"};
        for (int k = 0; k < 6; ++k) { s_names[k] = managed(n[k]); ::System::gc::pin(static_cast<::System::Object*>(s_names[k])); }
    }
    for (int i = 0; i < 4; ++i) {
        RupeeSlot& sl = s_rupeeSlots[i];
        auto* it = im->get_Item(s_names[i]);
        if (!it) continue;
        // a new item object, or the game reset the sprite under us: start over
        if (it != sl.item || (sl.applied && it->Sprite != sl.applied)) { sl.item = it; sl.applied = nullptr; }
        if (!sl.applied) { sl.orig = it->Sprite; sl.origAnim = it->AnimateSprite; }
        DictAtlasEntry* want = nullptr;
        bool anim = sl.origAnim;
        if (g_modernRupees && sl.orig) {
            switch (i) {
            case 0: want = Resources::GetSprite(s_names[4]); anim = false; break;
            case 1: want = recolorCached(sl.orig, 4, kGreenToBlue); break;
            case 2: want = Resources::GetSprite(s_names[5]); anim = false; break;
            case 3: want = recolorCached(sl.orig, 1, kBlueToSilver); break;
            }
        }
        if (want) {
            if (it->Sprite != want) { it->Sprite = want; it->AnimateSprite = anim; }
            sl.applied = want;
        } else if (sl.applied) {
            it->Sprite = sl.orig;
            it->AnimateSprite = sl.origAnim;
            sl.applied = nullptr;
        }
    }
    // HUD counter icon (ItemDrawHelper.SpriteRubee, reset by RefreshImagesUI)
    DictAtlasEntry* cur = ItemDrawHelper::SpriteRubee;
    if (cur && cur != s_hudApplied) { s_hudOrig = cur; s_hudApplied = nullptr; }
    if (g_modernRupees && s_hudOrig) {
        // DrawRubee draws with RecRubee, which Load() copied from the sprite once
        if (auto* g = recolorCached(s_hudOrig, 1, kHudToGreen)) { ItemDrawHelper::SpriteRubee = g; ItemDrawHelper::RecRubee = g->ScaledRectangle; s_hudApplied = g; }
    } else if (s_hudApplied) {
        ItemDrawHelper::SpriteRubee = s_hudOrig;
        ItemDrawHelper::RecRubee = s_hudOrig->ScaledRectangle;
        s_hudApplied = nullptr;
    }
}

// The top HUD only keeps what is not shown below (hearts by default).
void syncTopHud(GameManager* gm) {
    if (!gm || !gm->InGameOverlay || !gm->InGameOverlay->InGameHud) return;
    HUDOverlay* hud = gm->InGameOverlay->InGameHud;
    const bool showHearts = (g_topHudMask & HUD_HEARTS) != 0;
    const bool showRupees = (g_topHudMask & HUD_RUPEES) != 0;
    const bool showItems  = (g_topHudMask & HUD_ITEMS)  != 0;
    hud->custom_heart_show = showHearts;
    syncHearts();
    syncRupees(gm);
    // [loadhearts] the loading indicator draws the HUD's own heart sprite
    static bool s_loadHearts = false;
    static int s_loadScale = 0, s_loadPanel = -1;
    if (!s_loadHearts || s_loadScale != g_heartScale || s_loadPanel != g_hudPanel) {
        s_loadHearts = true;
        s_loadScale = g_heartScale;
        s_loadPanel = g_hudPanel;
        if (auto* spr = ItemDrawHelper::SpriteHeart ? ItemDrawHelper::SpriteHeart : Resources::GetSprite(managed("ui heart")); spr && spr->Texture) {
            const Rectangle src = spr->SourceRectangle;
            const int gap = std::max(1, (int)std::lround(1.0f * spr->Scale));   // ItemDrawHelper._heartsDistanceB
            if (src.Width > 0 && src.Height > 0 && src.Width <= 64 && src.Height <= 64) {
                std::vector<unsigned char> px((size_t)src.Width * src.Height * 4 * 5);
                for (int t = 0; t < 5; ++t)
                    spr->Texture->getPixels(Rectangle(src.X + t * (src.Width + gap), src.Y, src.Width, src.Height),
                                            px.data() + (size_t)t * src.Width * src.Height * 4);
                loadingSetHeartSprite(px.data(), src.Width, src.Height, g_heartScale, g_hudPanel != 0);
            }
        }
    }
    if (hud->custom_heart_scale != g_heartScale) {
        hud->custom_heart_scale = g_heartScale;
        hud->ResolutionChange();
    }
    hud->custom_rupee_show = showRupees;
    hud->custom_keys_show  = showRupees;
    hud->custom_items_show = showItems;
    if (!showHearts) clearUiRect(hud->_heartBackground);
    if (!showRupees) {
        clearUiRect(hud->_rupeeBackground);
        clearUiRect(hud->_keyBackground);
    }
    if (!showItems && ItemSlotOverlay::_uiBackgroundBoxes) {
        int n = ItemSlotOverlay::_uiBackgroundBoxes->get_Length();
        for (int i = 0; i < n; ++i) clearUiRect(ItemSlotOverlay::_uiBackgroundBoxes->at(i));
    }
}

void init3dsDefaults(GameManager* gm) {
    static bool s_done = false;
    if (s_done) return;
    if (!Game1::get_FinishedLoading() || !gm || !gm->InGameOverlay) return;
    s_done = true;
    // Six buttons: A B X Y L R all hold items; ZL/ZR zoom the game like in the HD
    // (OverlayManager::ButtonScaleChange uses LT/RT when SixButtons is on).
    GameSettings::SixButtons = true;
    Values::HandItemSlots = 6;
    gm->InGameOverlay->UpdateInventoryButtons(true);
    gm->UpdateEquipment();
    GameSettings::TriggersScale = true;
    GameSettings::Controller = managed("Nintendo");
    ControlHandler::SetControllerIndex();
    syncTopHud(gm);
}

void swapEquipment(GameManager* gm, int a, int b) {
    if (!gm || !gm->Equipment) return;
    int len = gm->Equipment->get_Length();
    if (a < 0 || a >= len || b < 0 || b >= len || a == b) return;
    if (gm->MapManager && MapManager::ObjLink) {
        gm->ChangeItem(a, b);
    } else {
        GameItemCollected* tmp = gm->Equipment->at(a);
        gm->Equipment->at(a) = gm->Equipment->at(b);
        gm->Equipment->at(b) = tmp;
        gm->UpdateEquipment();
    }
}

OverlayManager* overlay() {
    GameManager* gm = Game1::GameManager;
    return gm ? gm->InGameOverlay : nullptr;
}

Map* currentMap() {
    GameManager* gm = Game1::GameManager;
    return (gm && gm->MapManager) ? gm->MapManager->CurrentMap : nullptr;
}

// While the bottom screen holds the pause (OverlayManager in the Menu state), the HD would
// close it on SELECT (ToggleState(Menu)). Unmap SELECT from the HD's button table for that
// time; it is put back as soon as the pause ends and before the settings are saved (the
// button table is part of the HD settings file).
void maskHdSelect(bool on) {
    using ::ProjectZ::InGame::Controls::ButtonMapper;
    using ::ProjectZ::InGame::Controls::CButtons;
    using XButtons = ::Microsoft::Xna::Framework::Input::Buttons;
    using XKeys = ::Microsoft::Xna::Framework::Input::Keys;
    static ButtonMapper* s_mapper = nullptr;
    static ::System::Array<XButtons>* s_buttons = nullptr;
    static ::System::Array<XKeys>* s_keys = nullptr;
    static ::System::Array<XButtons>* s_noButtons = nullptr;
    static ::System::Array<XKeys>* s_noKeys = nullptr;
    auto* dict = ControlHandler::ButtonDictionary;
    if (!dict) return;
    ButtonMapper* m = nullptr;
    if (!dict->TryGetValue(CButtons::Select, m) || !m) return;
    if (!s_noButtons) {
        s_noButtons = ::System::Array<XButtons>::New(0);
        s_noKeys = ::System::Array<XKeys>::New(0);
        ::System::gc::pin(static_cast<::System::Object*>(s_noButtons));
        ::System::gc::pin(static_cast<::System::Object*>(s_noKeys));
    }
    bool masked = m->Buttons == s_noButtons;
    if (on && !masked) {
        if (m != s_mapper || m->Buttons != s_buttons) {
            s_mapper = m;
            s_buttons = m->Buttons;
            s_keys = m->Keys;
            if (s_buttons) ::System::gc::pin(static_cast<::System::Object*>(s_buttons));
            if (s_keys) ::System::gc::pin(static_cast<::System::Object*>(s_keys));
        }
        m->Buttons = s_noButtons;
        m->Keys = s_noKeys;
    } else if (!on && masked && m == s_mapper) {
        m->Buttons = s_buttons;
        m->Keys = s_keys;
    }
}

void saveSettings() {
    maskHdSelect(false);
    SettingsSaveLoad::SaveSettings();
}

// Pause the game like the HD options menu does (top screen dims), without opening its pages.
void setPaused(bool on) {
    OverlayManager* o = overlay();
    if (!o) return;
    if (on) {
        if (g_pausedByUs) return;
        if (o->_currentMenuState != OverlayManager_MenuState::None) return;
        if (o->TextboxOverlay && o->TextboxOverlay->IsOpen) return;
        if (MapManager::ObjLink && MapManager::ObjLink->IsTransitioning) return;
        if (Game1::AudioManager) Game1::AudioManager->PauseSoundEffects();
        o->_fading = true;
        o->_fadeDir = 1;
        o->_lastMenuState = o->_currentMenuState;
        o->_currentMenuState = OverlayManager_MenuState::Menu;
        g_pausedByUs = true;
    } else {
        if (!g_pausedByUs) return;
        g_pausedByUs = false;
        if (o->_currentMenuState == OverlayManager_MenuState::Menu) o->CloseOverlay();
    }
}

bool g_invFocus = false;         // paused by START/SELECT: controller drives items (Inventory) or map (Map)
bool g_gearFocus = false;        // paused items: D-pad went up past the top row onto the gear
int  g_menuSkip = 0;
int  g_navSkip = 0;              // frames without page navigation after Settings opens
uint32_t g_prevPadForGear = 0;             // frames to keep the HD inventory cursor still after leaving the gear
bool g_settingsFromPause = false;   // Settings opened from the pause list (B returns there)
Tab  g_tabBeforeSettings = Tab::Inventory;
int  g_lastHdState = 0;          // OverlayManager menu state seen last frame
// Controller navigation of the Settings page: -1 header, 0..n-1 rows, kFocusActions = buttons.
constexpr int kFocusActions = 1000;
int  g_setFocus = -1;
int  g_setBtn = 0;               // 0 Save & Continue, 1 Quit to Menu
int  g_confirmSel = 1;           // quit confirmation: 0 Yes, 1 No
int  g_resetGuard = 0;           // frames to keep START/SELECT away from the HD overlay manager
int  g_hdMenuBlocked = 0;        // safety-net closes (host test statistics)

// [menus] Layout A & Settings v9 forward declarations (included further down).
namespace la {
bool pauseOpen();
void focusBagTap(int bag);
void focusHandTap(int hand);
void journeyTap(int k);
void mapTapped();
void floorTap(int f);
void reopenPause();
bool quitHoldTick(bool inside);
void quitHoldEnd();
void changePage(int dir);
void pauseActivate(int i);
void closePause();
void focusCurrentPage();
void drawPauseTopCard(DrawCtx& d);
}

namespace sv9 {
void onOpen();
void setPage(int p);
void drawBottom(DrawCtx& d);
void drawTop(DrawCtx& d);
void onStart();
void nav(uint32_t dirs, uint32_t pressedPad);
bool handleTap(int id);
bool handleTouchHold(int id, int tx, int ty, bool justDown);
bool endTouchHold();
uint64_t sig();
}

void setTab(Tab t, bool sound = true, bool keepPause = false) {
    if (t == g_tab) return;
    // START pause: Inventory <-> Map keep the pause and the controller navigation;
    // Settings takes the pause over (it always pauses).
    if (t == Tab::Settings) {
        if (g_tab != Tab::Settings) g_tabBeforeSettings = g_tab;
        g_settingsFromPause = g_invFocus || la::pauseOpen();
        g_invFocus = false;
    }
    g_gearFocus = false;
    if (g_tab == Tab::Settings) {
        if (!(keepPause && g_pausedByUs)) setPaused(false);
        g_quitConfirm = false;
        if (g_settingsDirty) {
            saveSettings();
            g_settingsDirty = false;
        }
    }
    g_tab = t;
    g_armedHand = -1;
    g_dragKind = 0;
    if (t == Tab::Settings) {
        setPaused(true);
        g_setFocus = -1;
        g_setBtn = 0;
        g_confirmSel = 1;
        sv9::onOpen();
    }
    if (t == Tab::Map) {
        g_mapPanned = false;
        g_selPop = 0;
    }
    if (sound) sfxClick();
}

// START: pause with the controller on the items. SELECT: pause with the controller on the map.
void focusPaused(Tab t) {
    bool wasPaused = g_pausedByUs;
    setTab(t, false, true);
    if (!g_pausedByUs) setPaused(true);
    g_invFocus = g_pausedByUs;
    g_gearFocus = false;
    g_menuSkip = 2;   // the HD sees the button that got us here one frame later: ignore it
    if (g_invFocus && !wasPaused) playSfx("D360-17-11");   // HD menu open
    else if (g_invFocus) sfxEquip();
}

void resumeGame() {
    g_invFocus = false;
    g_gearFocus = false;
    if (g_tab == Tab::Settings) setTab(g_tabBeforeSettings, false);
    if (g_pausedByUs) {
        setPaused(false);
        playSfx("D360-18-12");   // HD menu close
    }
}

// Settings was opened from the pause list: go back to it (the game stays paused).
void resumeFromSettings() {
    if (g_settingsFromPause) {
        setTab(g_tabBeforeSettings, false, true);
        if (g_pausedByUs) { la::reopenPause(); sfxClick(); return; }
    }
    resumeGame();
}

// ============================================================================ drawing context

struct DrawCtx {
    SpriteBatch* sb = nullptr;
    Texture2D* white = nullptr;
    bool open = false;
    Matrix mat;
    bool hasMat = false;
    bool scissor = false;

    void begin() {
        if (open || !sb) return;
        sb->Begin(SpriteSortMode::Deferred, BlendState::AlphaBlend, SamplerState::PointClamp, nullptr,
                  scissor ? g_scissorRs : RasterizerState::CullNone, nullptr,
                  hasMat ? Nullable<Matrix>(mat) : Nullable<Matrix>());
        open = true;
    }
    void end() {
        if (!open || !sb) return;
        sb->End();
        open = false;
    }
    void setMatrix(const Matrix* m) {
        end();
        hasMat = (m != nullptr);
        if (m) mat = *m;
    }
    void clip(int x, int y, int w, int h) {
        end();
        scissor = true;
        if (GraphicsDevice::instance) GraphicsDevice::instance->set_ScissorRectangle(Rectangle(x, y, w, h));
    }
    void unclip() {
        end();
        scissor = false;
    }

    void fill(int x, int y, int w, int h, Color c) {
        if (w <= 0 || h <= 0 || c.A == 0 || !white) return;
        begin();
        sb->Draw(white, Rectangle(x, y, w, h), c);
    }
    // Pixel-art rounded rectangle (HD radius 3 at 1x looks like a 2px cut).
    void round(int x, int y, int w, int h, Color c) {
        if (w < 5 || h < 5) { fill(x, y, w, h, c); return; }
        fill(x + 2, y, w - 4, 1, c);
        fill(x + 1, y + 1, w - 2, 1, c);
        fill(x, y + 2, w, h - 4, c);
        fill(x + 1, y + h - 2, w - 2, 1, c);
        fill(x + 2, y + h - 1, w - 4, 1, c);
    }
    void frame(int x, int y, int w, int h, Color c) {
        fill(x + 2, y, w - 4, 1, c);
        fill(x + 2, y + h - 1, w - 4, 1, c);
        fill(x, y + 2, 1, h - 4, c);
        fill(x + w - 1, y + 2, 1, h - 4, c);
        fill(x + 1, y + 1, 1, 1, c);
        fill(x + w - 2, y + 1, 1, 1, c);
        fill(x + 1, y + h - 2, 1, 1, c);
        fill(x + w - 2, y + h - 2, 1, 1, c);
    }
    void tex(Texture2D* t, Rectangle dst, Rectangle src, Color c = Color(255, 255, 255, 255)) {
        if (!t || !t->tex || dst.Width <= 0 || dst.Height <= 0) return;
        begin();
        sb->Draw(t, dst, Nullable<Rectangle>(src), c);
    }
    void atlas(DictAtlasEntry* e, int x, int y, int scale = 1, Color c = Color(255, 255, 255, 255)) {
        if (!e || !e->Texture || !e->Texture->tex) return;
        tex(e->Texture, Rectangle(x, y, e->SourceRectangle.Width * scale, e->SourceRectangle.Height * scale), e->ScaledRectangle, c);
    }
    void text(Txt& t, float x, float y, Color c) {
        if (!t.s) return;
        begin();
        ::cn::draw(sb, t.s, Vector2(std::floor(x), std::floor(y)), c, kUiBodyPx);
    }
    void textC(Txt& t, float cx, float y, Color c) { text(t, cx - std::floor(t.w / 2), y, c); }
    // White text with a 1px dark outline, for text over artwork.
    void textOutlined(Txt& t, float x, float y, Color c, Color o) {
        text(t, x - 1, y, o); text(t, x + 1, y, o); text(t, x, y - 1, o); text(t, x, y + 1, o);
        text(t, x, y, c);
    }
    void header(Txt& t, float cx, float y, Color c) {
        if (!t.s) return;
        begin();
        Vector2 m = ::cn::measure(t.s, kUiHeaderPx);
        ::cn::draw(sb, t.s, Vector2(std::floor(cx - m.X / 2), std::floor(y)), c, kUiHeaderPx);
    }
};

DrawCtx g_ctx;

void regBtn(int id, int x, int y, int w, int h) { g_btnsNow.push_back({id, x, y, w, h}); }

int hitTest(const std::vector<Btn>& btns, int x, int y) {
    for (int i = static_cast<int>(btns.size()) - 1; i >= 0; --i) {
        const Btn& b = btns[i];
        if (x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h) return b.id;
    }
    return -1;
}

const Btn* findBtn(const std::vector<Btn>& btns, int id) {
    for (const Btn& b : btns) if (b.id == id) return &b;
    return nullptr;
}

bool pressed(int id) { return g_pressId == id && g_prevTouch; }

// HD InterfaceButton look.
void drawButton(DrawCtx& c, int x, int y, int w, int h, Txt& label, bool selected, bool enabled = true) {
    Color col = !enabled ? kBtnOff : (selected ? kBtnSel : kBtn);
    c.round(x, y, w, h, col);
    c.textC(label, x + w / 2.0f, y + (h - 10) / 2.0f - 1, kWhite);
}

void drawSolidBox(DrawCtx& c, int x, int y, int w, int h) {
    c.round(x, y, w, h, kBtn);
    c.round(x + 1, y + 1, w - 2, h - 2, kInk);
}

// HD InterfaceToggle look (knob slides left/right).
void drawToggle(DrawCtx& c, int x, int y, bool on) {
    const int w = 30, h = 16;
    c.round(x, y, w, h, on ? kTogOnBg : kTogOffBg);
    int kx = on ? x + w - 14 : x + 2;
    c.round(kx, y + 2, 12, 12, on ? kTogOnKnob : kTogOffKnob);
}

// ============================================================================ background: HD menu border

MenuScreen* menuScreen() {
    if (g_menuScreen) return g_menuScreen;
    ScreenManager* sm = Game1::ScreenManager;
    if (!sm || !sm->_screens) return nullptr;
    int n = sm->_screens->get_Count();
    for (int i = 0; i < n; ++i) {
        if (auto* m = dynamic_cast<MenuScreen*>(sm->_screens->get_Item(i))) {
            g_menuScreen = m;
            break;
        }
    }
    return g_menuScreen;
}

// Tiles the menu border texture picked in the HD settings (LADX bricks / Original / Black).
void drawBricks(DrawCtx& c, int x0, int y0, int w, int h) {
    MenuScreen* ms = menuScreen();
    Texture2D* t = ms ? ms->_sprBackground : nullptr;
    if (!t || !t->tex) {
        c.fill(x0, y0, w, h, kBlack);
        return;
    }
    int tw = std::max(1, static_cast<int>(HdTexture::LogicalWidth(t)));
    int th = std::max(1, static_cast<int>(HdTexture::LogicalHeight(t)));
    int sc = std::max(1, static_cast<int>(HdTexture::GetScale(t)));
    for (int y = (y0 / th) * th; y < y0 + h; y += th) {
        for (int x = (x0 / tw) * tw; x < x0 + w; x += tw) {
            int cx0 = std::max(x, x0), cy0 = std::max(y, y0);
            int cx1 = std::min(x + tw, x0 + w), cy1 = std::min(y + th, y0 + h);
            if (cx1 <= cx0 || cy1 <= cy0) continue;
            c.tex(t, Rectangle(cx0, cy0, cx1 - cx0, cy1 - cy0),
                  Rectangle((cx0 - x) * sc, (cy0 - y) * sc, (cx1 - cx0) * sc, (cy1 - cy0) * sc));
        }
    }
}

// ============================================================================ HD inventory (tab 1)

constexpr int INV_X = 26, INV_Y = 0, INV_W = 268, INV_H = 208;

InventoryOverlay* inventory() {
    OverlayManager* o = overlay();
    return o ? o->_inventoryOverlay : nullptr;
}

int bagCount(GameManager* gm) {
    if (!gm || !gm->Equipment) return 0;
    return std::max<int>(0, gm->Equipment->get_Length() - Values::HandItemSlots);
}

bool g_invRendered = false;

void drawPaperBacking(DrawCtx& c, int x, int y, int w, int h) {
    c.round(x - 1, y - 1, w + 2, h + 2, kBlack);
}

// HD overworld minimap (frame, map, fog) at any position/scale.
void drawOverworldMap(DrawCtx& c, int ox, int oy, int scale, bool selection) {
    OverlayManager* o = overlay();
    GameManager* gm = Game1::GameManager;
    if (!o || !o->_mapOverlay || !gm || !gm->MapVisibility) return;
    MapOverlay* mo = o->_mapOverlay;
    Matrix m = Matrix::CreateScale(static_cast<float>(scale));
    m.M41 = static_cast<float>(ox);
    m.M42 = static_cast<float>(oy);
    c.setMatrix(&m);
    c.begin();
    mo->DrawMap(c.sb);
    c.setMatrix(nullptr);
    // Markers stay at the HD's 1x size and sit in the middle of the (zoomed) room.
    c.begin();
    int half = (scale - 1) * 4;
    if (gm->PlayerMapPosition.HasValue && mo->_animationPlayer) {
        Point p = gm->PlayerMapPosition.Value;
        mo->_animationPlayer->DrawBasic(c.sb, Vector2(static_cast<float>(ox + (8 + p.X * 8) * scale + 2 + half),
                                                      static_cast<float>(oy + (8 + p.Y * 8) * scale + 2 + half)), kWhite, 1.0f);
    }
    if (selection && g_selX >= 0 && mo->_animationSelection) {
        mo->_animationSelection->DrawBasic(c.sb, Vector2(static_cast<float>(ox + (8 + g_selX * 8) * scale + 1 + half),
                                                         static_cast<float>(oy + (8 + g_selY * 8) * scale + 1 + half)), kWhite, 1.0f);
    }
}

// Dungeon floor keys ("<location>_<n>") are rebuilt only when the location changes.
struct DungeonCache {
    String* location = nullptr;
    String* keys[8] = {};          // "<location>_<floor>"
    String* mapKeys[8] = {};       // "<location>_<floor>_map" (save key of the alternative map)
    String* altSuffix[8] = {};
    GameManager_MiniMap* alt[8] = {};
    ::System::Object* anchors[33] = {};
    int count = 0;
    bool rooted = false;
} g_dun;

void dunAnchor(int slot, ::System::Object* o) { g_dun.anchors[slot] = o; }

void refreshDungeonKeys(Map* map) {
    if (!g_dun.rooted) {
        for (auto& a : g_dun.anchors) ::System::gc::addRoot(&a);
        g_dun.rooted = true;
    }
    if (!map || !map->LocationName) { g_dun.count = 0; g_dun.location = nullptr; return; }
    if (g_dun.location && String::op_Equality(g_dun.location, map->LocationName) && (g_dun.count > 0 || g_frame % 60 != 0)) return;
    g_dun.location = map->LocationName;
    dunAnchor(32, static_cast<::System::Object*>(g_dun.location));
    g_dun.count = 0;
    GameManager* gm = Game1::GameManager;
    for (int lvl = 0; lvl < 8 && gm && gm->DungeonMaps; ++lvl) {
        char suf[8];
        std::snprintf(suf, sizeof(suf), "_%d", lvl);
        String* key = String::Concat(map->LocationName, managed(suf));
        GameManager_MiniMap* mm = nullptr;
        if (!gm->DungeonMaps->TryGetValue(key, mm) || !mm) break;
        int f = g_dun.count++;
        g_dun.keys[f] = key;
        g_dun.mapKeys[f] = String::Concat(key, managed("_map"));
        g_dun.altSuffix[f] = nullptr;
        g_dun.alt[f] = nullptr;
        dunAnchor(f, static_cast<::System::Object*>(key));
        dunAnchor(8 + f, static_cast<::System::Object*>(g_dun.mapKeys[f]));
        dunAnchor(16 + f, nullptr);
        dunAnchor(24 + f, nullptr);
    }
}

// DungeonOverlay.GetAlternativeMap, cached: only rebuilds its key when the save value changes.
GameManager_MiniMap* floorMap(GameManager* gm, int f, GameManager_MiniMap* normal) {
    static String* s_empty = nullptr;
    if (!s_empty) { s_empty = managed(""); ::System::gc::pin(static_cast<::System::Object*>(s_empty)); }
    if (!gm->SaveManager) return normal;
    String* suf = gm->SaveManager->GetString_s_s(g_dun.mapKeys[f], s_empty);
    if (!suf || suf->s.empty()) return normal;
    if (!g_dun.altSuffix[f] || !String::op_Equality(suf, g_dun.altSuffix[f])) {
        g_dun.altSuffix[f] = suf;
        dunAnchor(16 + f, static_cast<::System::Object*>(suf));
        GameManager_MiniMap* m = nullptr;
        gm->DungeonMaps->TryGetValue(String::Concat(g_dun.keys[f], suf), m);
        g_dun.alt[f] = m;
        dunAnchor(24 + f, m ? static_cast<::System::Object*>(m) : nullptr);
    }
    return (g_dun.alt[f] && g_dun.alt[f]->Tiles) ? g_dun.alt[f] : normal;
}

// Bounding box of all floors of the current dungeon map, in DungeonOverlay units.
bool dungeonBounds(int& x0, int& y0, int& x1, int& y1) {
    GameManager* gm = Game1::GameManager;
    Map* map = currentMap();
    if (!gm || !map || !gm->DungeonMaps) return false;
    refreshDungeonKeys(map);
    x0 = y0 = 9999;
    x1 = y1 = -9999;
    for (int f = 0; f < g_dun.count; ++f) {
        GameManager_MiniMap* mm = nullptr;
        if (!gm->DungeonMaps->TryGetValue(g_dun.keys[f], mm) || !mm || !mm->Tiles) continue;
        x0 = std::min<int>(x0, mm->OffsetX);
        y0 = std::min<int>(y0, mm->OffsetY);
        x1 = std::max<int>(x1, mm->OffsetX + mm->Tiles->GetLength(0) * 8);
        y1 = std::max<int>(y1, mm->OffsetY + mm->Tiles->GetLength(1) * 8);
    }
    return x1 > x0 && y1 > y0;
}

// Port of DungeonOverlay.DrawOnRenderTarget's map part, drawn directly with a transform.
void drawDungeonMap(DrawCtx& c, int ox, int oy, int scale, int only = -1) {
    GameManager* gm = Game1::GameManager;
    Map* map = currentMap();
    OverlayManager* o = overlay();
    if (!gm || !map || !gm->DungeonMaps) return;
    refreshDungeonKeys(map);
    Texture2D* mini = Resources::get_SprMiniMap();
    if (!mini) return;
    Matrix m = Matrix::CreateScale(static_cast<float>(scale));
    m.M41 = static_cast<float>(ox);
    m.M42 = static_cast<float>(oy);
    c.setMatrix(&m);
    c.begin();
    const bool hasMap = hasItem(gm, "dmap");
    const bool hasCompass = hasItem(gm, "compass");
    for (int f = 0; f < g_dun.count; ++f) {
        if (only >= 0 && f != only) continue;
        GameManager_MiniMap* normal = nullptr;
        if (!gm->DungeonMaps->TryGetValue(g_dun.keys[f], normal) || !normal || !normal->Tiles) continue;
        GameManager_MiniMap* dm = floorMap(gm, f, normal);
        int px = dm->OffsetX, py = dm->OffsetY;
        int gw = dm->Tiles->GetLength(0), gh = dm->Tiles->GetLength(1);
        for (int y = 0; y < gh; ++y) {
            for (int x = 0; x < gw; ++x) {
                const GameManager_MiniMapTile& t = dm->Tiles->at(x, y);
                int ti;
                bool disc = (x < normal->Tiles->GetLength(0) && y < normal->Tiles->GetLength(1)) ? normal->Tiles->at(x, y).DiscoveryState : false;
                if (!disc && t.TileIndex > 4) ti = hasMap ? 3 : 4;   // fog: no spoilers
                else ti = t.TileIndex;
                c.sb->Draw(mini, Rectangle(px + x * 8, py + y * 8, 8, 8), Nullable<Rectangle>(Rectangle(2 + (ti - 1) * 10, 160, 8, 8)), kWhite);
                if (hasCompass && t.HintTileIndex > 0) {
                    String* v = (t.HintKey && gm->SaveManager) ? gm->SaveManager->GetString_s(t.HintKey) : nullptr;
                    if (v && v->s.size() == 1 && v->s[0] == u'1') continue;
                    c.sb->Draw(mini, Rectangle(px + x * 8, py + y * 8, 8, 8), Nullable<Rectangle>(Rectangle(2 + (t.HintTileIndex - 1) * 10, 170, 8, 8)), kWhite);
                }
            }
        }
        if (map->LocationFullName && String::op_Equality(map->LocationFullName, g_dun.keys[f]) && o && o->_dungeonOverlay &&
            o->_dungeonOverlay->_animationPlayer) {
            o->_dungeonOverlay->_animationPlayer->Draw(c.sb, Vector2(px + gm->PlayerDungeonPosition.X * 8 + 1.0f,
                                                                    py + gm->PlayerDungeonPosition.Y * 8 + 1.0f), kWhite);
        }
    }
    c.setMatrix(nullptr);
}

void drawGearButton(DrawCtx& c, int x, int y, int w, int h) {
    bool on = g_tab == Tab::Settings || g_gearFocus;
    regBtn(BTN_TAB_BASE + static_cast<int>(Tab::Settings), x - 2, y - 2, w + 4, h + 4);
    c.round(x, y, w, h, on ? kBtnSel : Color(26, 36, 70, 255));
    if (Resources::SprIconOptions && Resources::SprIconOptions->tex) {
        Texture2D* gi = Resources::SprIconOptions;
        int gw = HdTexture::LogicalWidth(gi), gh = HdTexture::LogicalHeight(gi), sc = HdTexture::GetScale(gi);
        c.tex(gi, Rectangle(x + (w - gw) / 2, y + (h - gh) / 2, gw, gh), Rectangle(0, 0, gw * sc, gh * sc),
              on ? kWhite : Color(130, 140, 170, 255));
    }
    if (g_gearFocus) c.frame(x - 1, y - 1, w + 2, h + 2, kWhite);
}

// Bottom bar of the settings page: back to the main screen + gear.
void drawBottomBar(DrawCtx& c) {
    static Txt tBack;
    c.fill(0, TAB_Y, SCREEN_W, SCREEN_H - TAB_Y, kBlack);
    const int y = TAB_Y + 4, h = 24;
    regBtn(BTN_TAB_BASE + static_cast<int>(Tab::Inventory), 0, TAB_Y, 200, SCREEN_H - TAB_Y);
    bool hot = pressed(BTN_TAB_BASE + static_cast<int>(Tab::Inventory));
    c.round(4, y, 160, h, hot ? kBtnSel : kBtn);
    Txt& lab = lng(tBack, "settings_menu_back", "Back");
    float total = 9 + lab.w;
    int ax = static_cast<int>(84 - total / 2);
    for (int i = 0; i < 3; ++i) c.fill(ax + i, y + h / 2 - i, 1, 2 * i + 1, kWhite);   // left arrow
    c.text(lab, ax + 9, y + 6, kWhite);
    drawGearButton(c, 284, y, 32, h);
}

// ============================================================================ Map tab

int MAP_VX = 8, MAP_VY = 8, MAP_VW = 218, MAP_VH = 192;               // viewport (per layout)

const char* const kOwlRedirect[][2] = {
    {"map_owl_shore", "map_toronbo_shores"}, {"map_owl_woods_entry", "map_mysterious_woods"},
    {"map_owl_woods", "map_mysterious_woods"}, {"map_owl_level_1", "map_south_village"},
    {"map_owl_tal_tal_heights", "map_tal_tal_heights"}, {"map_owl_level_3", "map_ukuku_prairie"},
    {"map_owl_desert", "map_yarna_desert"}, {"map_owl_prairie", "map_koholint_prairie"},
    {"map_owl_level_6", "map_face_shrine"}, {"map_owl_shrine", "map_face_shrine"},
    {"map_owl_level_6_post", "map_face_shrine"}, {"map_owl_mountain", "map_tal_tal"},
    {"map_owl_bridge", "map_tal_tal"}, {"map_owl_fish", "map_tal_tal"},
};

bool roomDiscovered(int x, int y) {
    GameManager* gm = Game1::GameManager;
    if (!gm || !gm->MapVisibility || x < 0 || y < 0 || x >= gm->MapVisibility->GetLength(0) || y >= gm->MapVisibility->GetLength(1)) return false;
    OverlayManager* o = overlay();
    return gm->MapVisibility->at(x, y) || (o && o->get_MapFreeNavigation());
}

// A two-line native UI textbox. HD .lng uses both actual and escaped newlines
// and often adds ASCII spaces to indent the second line.
struct NameLines { Txt l1, l2; int key = -1; };
NameLines g_nameLines;

std::string trimSpaces(const std::string& t) {
    constexpr char spaces[] = " \t\r\n";
    size_t a = t.find_first_not_of(spaces), b = t.find_last_not_of(spaces);
    return a == std::string::npos ? std::string() : t.substr(a, b - a + 1);
}

std::string normalizeUiBreaks(std::string text) {
    for (size_t pos = 0; (pos = text.find("\\n", pos)) != std::string::npos;) text.replace(pos, 2, "\n");
    return text;
}

float measureUi(const std::u16string& t) {
    return t.empty() ? 0.0f : ::cn::measure(String::New(t), kUiBodyPx).X;
}

String* fitUiLine(const std::u16string& line, float maxW) {
    if (measureUi(line) <= maxW) return String::New(line);
    for (size_t i = line.size(); i > 0; --i) {
        if (i < line.size() && line[i] >= 0xdc00 && line[i] <= 0xdfff) continue;
        std::u16string candidate = line.substr(0, i) + u"…";
        if (measureUi(candidate) <= maxW) return String::New(candidate);
    }
    return String::New(u"…");
}

NameLines& nameLinesFor(String* v, int key, float maxW) {
    if (g_nameLines.key == key && g_nameLines.l1.s) return g_nameLines;
    g_nameLines.key = key;
    std::string in = trimSpaces(normalizeUiBreaks(v ? v->utf8() : std::string()));
    std::string a, b;
    size_t nl = in.find('\n');
    if (nl == std::string::npos) a = in;
    else {
        a = trimSpaces(in.substr(0, nl));
        b = trimSpaces(in.substr(nl + 1));
        std::replace(b.begin(), b.end(), '\n', ' ');
    }
    std::u16string left = managed(a.c_str())->s, right = managed(b.c_str())->s;
    if (right.empty() && measureUi(left) > maxW) {
        // Try every glyph boundary (not UTF-8 bytes). Keep English words and
        // avoid beginning the second line with Chinese closing punctuation.
        const auto& text = left;
        auto asciiWord = [](char16_t c) { return (c >= u'A' && c <= u'Z') ||
            (c >= u'a' && c <= u'z') || (c >= u'0' && c <= u'9'); };
        size_t best = 0, fallback = 0;
        for (size_t i = 1; i < text.size(); ++i) {
            char16_t next = text[i];
            if (next >= 0xdc00 && next <= 0xdfff) continue;
            if (measureUi(text.substr(0, i)) > maxW) break;
            fallback = i;
            if (asciiWord(text[i - 1]) && asciiWord(next)) continue;
            if (std::u16string_view(u"，。！？、：；）》】」』").find(next) != std::u16string_view::npos) continue;
            best = i;
        }
        if (best || fallback) {
            const size_t i = best ? best : fallback;
            right = text.substr(i);
            left.resize(i);
            while (!left.empty() && left.back() == u' ') left.pop_back();
            while (!right.empty() && right.front() == u' ') right.erase(0, 1);
        }
    }
    // Flush each line independently: a forced break or a very long name can
    // still exceed the available width even after wrapping.
    own(g_nameLines.l1, key, fitUiLine(left, maxW));
    own(g_nameLines.l2, key, fitUiLine(right, maxW));
    return g_nameLines;
}

String* placeString(int x, int y) {
    OverlayManager* o = overlay();
    String* dialogKey = (o && o->_mapOverlay && o->_mapOverlay->_mapDialog) ? o->_mapOverlay->_mapDialog->at(y, x) : nullptr;
    std::string k = dialogKey ? dialogKey->utf8() : std::string("map_tal_tal");
    for (auto& r : kOwlRedirect) if (k == r[0]) k = r[1];
    // The photo booth uses a prompt as its room text; the strip needs the place it stands in.
    if (k == "map_photo_both") k = "map_mabe_village";
    return uiCnStr(k.c_str());
}

int mapScaleFor() { return std::clamp(g_mapZoom, 1, 3); }

// Origin of the 144x144 HD minimap inside the viewport for the current zoom/pan.
void overworldOrigin(int& ox, int& oy, int& z) {
    z = mapScaleFor();
    int size = 144 * z;
    GameManager* gm = Game1::GameManager;
    if (size <= MAP_VW && size <= MAP_VH) {
        ox = MAP_VX + (MAP_VW - size) / 2;
        oy = MAP_VY + (MAP_VH - size) / 2;
        g_mapPanX = g_mapPanY = 0;
        return;
    }
    if (!g_mapPanned) {
        int fx = 8, fy = 8;
        if (g_selX >= 0) { fx = g_selX; fy = g_selY; }
        else if (gm && gm->PlayerMapPosition.HasValue) { fx = gm->PlayerMapPosition.Value.X; fy = gm->PlayerMapPosition.Value.Y; }
        g_mapPanX = (8 + fx * 8 + 4) * z - MAP_VW / 2.0f;
        g_mapPanY = (8 + fy * 8 + 4) * z - MAP_VH / 2.0f;
    }
    g_mapPanX = std::clamp(g_mapPanX, 0.0f, static_cast<float>(std::max(0, size - MAP_VW)));
    g_mapPanY = std::clamp(g_mapPanY, 0.0f, static_cast<float>(std::max(0, size - MAP_VH)));
    ox = size <= MAP_VW ? MAP_VX + (MAP_VW - size) / 2 : MAP_VX - static_cast<int>(g_mapPanX);
    oy = size <= MAP_VH ? MAP_VY + (MAP_VH - size) / 2 : MAP_VY - static_cast<int>(g_mapPanY);
}

bool teleportTarget(Vector2& target) {
    OverlayManager* o = overlay();
    if (!o || g_selX < 0 || !MapManager::ObjLink || !MapManager::ObjLink->Map) return false;
    if (GameSettings::MapTeleport == 0) return false;
    return o->TryGetMapTeleportTarget(Point(g_selX, g_selY), target);
}

// The HD check builds strings, so it is evaluated only when the selection or setting changes.
bool teleportAvailable() {
    static int s_key = -1;
    static bool s_ok = false;
    int key = (g_selY * 16 + g_selX) * 8 + GameSettings::MapTeleport + (g_frame / 120) * 4096;
    if (key != s_key) {
        s_key = key;
        Vector2 t;
        s_ok = teleportTarget(t);
    }
    return s_ok;
}

// Same steps as MapOverlay.UpdateInput's teleport (X button in the HD map).
void doTeleport() {
    Vector2 target;
    if (!teleportTarget(target)) { sfxBump(); return; }
    auto* link = MapManager::ObjLink;
    auto* body = link->get_Body();
    Camera::SnapCameraTimer = 100.0f;
    body->Position->Set_Vector2(target);
    body->Velocity = Vector3::get_Zero();
    body->VelocityTarget = Vector2::get_Zero();
    link->Direction = 3;
    if (link->Followers) {
        for (auto* follower : ::System::iter(*(link->Followers))) {
            follower->EntityPosition->Set_Vector2(Vector2(target.X, target.Y - 16.0f));
            follower->SetFacingDirection(3);
        }
    }
    auto* fx = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(
        link->Map, static_cast<int32_t>(target.X), static_cast<int32_t>(target.Y) - 8, Values::LayerTop,
        managed("Particles/pieceOfPowerExplosion"), managed("run"), true);
    link->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fx));
    playSfx("D360-27-1B");
    link->ManboTeleport = false;
    g_selX = g_selY = -1;
    setTab(Tab::Inventory, false);
}

// ============================================================================ Settings tab

enum class RowKind { Toggle, Cycle, Slider, Text };

struct Row {
    RowKind kind;
    const char* label;          // lng key
    int (*get)();
    void (*set)(int);
    int min, max, step;
    const char* const* values;  // lng keys for Cycle (nullptr: numeric)
    Txt t, v;
};

template <class P> P* page() {
    if (!Game1::UiPageManager) return nullptr;
    return dynamic_cast<P*>(Game1::UiPageManager->GetPage(::System::TypeOf<P>()));
}

void markDirty() { g_settingsDirty = true; }

// ---- getters / setters (side effects follow the HD settings pages)
std::string fromLangCode() {
    auto* lang = Game1::LanguageManager;
    return (lang && lang->CurrentLanguageCode) ? lang->CurrentLanguageCode->utf8() : std::string("?");
}

int gBorder() { return GameSettings::MenuBorder; }
void sBorder(int v) {
    GameSettings::MenuBorder = v;
    if (auto* p = page<::ProjectZ::InGame::Pages::GameSettingsPage>()) p->SetMenuBrickTex(v);
    else if (MenuScreen* ms = menuScreen(); ms && Game1::Instance) ms->SetMenuBorderTexture(Game1::Instance->get_Content(), v);
}

#define BOOL_ROW(name, field) \
    int g_##name() { return GameSettings::field ? 1 : 0; } \
    void s_##name(int v) { GameSettings::field = v != 0; }
BOOL_ROW(classicSword, ClassicSword)
BOOL_ROW(autosave, Autosave)
BOOL_ROW(hideAch, HideAchievement)
BOOL_ROW(dialogSkip, DialogSkip)
BOOL_ROW(unmissables, Unmissables)
BOOL_ROW(noAnimalDmg, NoAnimalDamage)
BOOL_ROW(fog, ModernFogEnabled)
BOOL_ROW(smoothCam, SmoothCamera)
BOOL_ROW(camLock, CameraLock)
BOOL_ROW(itemDrops, ClassicItemDrop)
BOOL_ROW(pixelSnap, PixelSnapping)
BOOL_ROW(epilepsy, EpilepsySafe)
BOOL_ROW(fogFx, FogEffects)
BOOL_ROW(globalLights, GlobalLights)
BOOL_ROW(shake, ScreenShake)
BOOL_ROW(exShake, ExScreenShake)
BOOL_ROW(heartBeep, HeartBeep)
BOOL_ROW(muteAch, MuteAchievement)
BOOL_ROW(oldMove, OldMovement)
BOOL_ROW(digitalAnalog, DigitalAnalog)
#undef BOOL_ROW
// [options] Settings whose HD page handler does more than store the value.
int g_mutePowerups() { return GameSettings::MutePowerups ? 1 : 0; }
void s_mutePowerups(int v) {
    GameSettings::MutePowerups = v != 0;
    // The HD only checks it when a powerup starts: apply it to one already running too.
    GameManager* gm = Game1::GameManager;
    auto* am = Game1::AudioManager;
    if (!gm || !am || !(gm->PieceOfPowerIsActive || gm->GuardianAcornIsActive)) return;
    if (v) am->StopPowerupMusic();
    else am->StartPowerupMusic(1);
}
int g_heartSize() { return g_heartScale; }
void s_heartSize(int v) { g_heartScale = std::clamp(v, 1, 3); }
int g_textSize() { return g_textScale; }
void s_textSize(int v) {
    g_textScale = std::clamp(v, 1, 2);
    if (OverlayManager* o = overlay(); o && o->TextboxOverlay) o->TextboxOverlay->ResolutionChange();
}
int g_hudPanelGet() { return g_hudPanel; }
void s_hudPanel(int v) { g_hudPanel = v ? 1 : 0; }
int g_modernRupeesGet() { return g_modernRupees; }
void s_modernRupees(int v) { g_modernRupees = v ? 1 : 0; }

using ::ProjectZ::InGame::Pages::AudioSettingsPage;
using ::ProjectZ::InGame::Pages::CameraSettingsPage;
using ::ProjectZ::InGame::Pages::GraphicsSettingsPage;
using ::ProjectZ::InGame::Pages::ReduxSettingsPage;

int g_vwf() { return GameSettings::VarWidthFont ? 1 : 0; }
void s_vwf(int v) {
    if (auto* p = page<ReduxSettingsPage>()) { p->PressButtonDialogFontChange(v != 0); p->SetVariableWidthFont(v != 0); }
    else {
        // ReduxSettingsPage.PressButtonDialogFontChange without the page: the textbox
        // sizes itself from the font, so it must be laid out again.
        GameSettings::VarWidthFont = v != 0;
        if (OverlayManager* o = overlay(); o && o->TextboxOverlay) o->TextboxOverlay->ResolutionChange();
    }
    ++g_langStamp;
}
int g_noHelp() { return GameSettings::NoHelperText ? 1 : 0; }
void s_noHelp(int v) { if (auto* p = page<ReduxSettingsPage>()) { p->PressButtonToggleHelpers(v != 0); p->SetDisableHelperText(v != 0); } else GameSettings::NoHelperText = v != 0; }
int g_uncensor() { return GameSettings::Uncensored ? 1 : 0; }
void s_uncensor(int v) { if (auto* p = page<ReduxSettingsPage>()) { p->PressButtonToggleUncensored(v != 0); p->SetDisableCensorship(v != 0); } else GameSettings::Uncensored = v != 0; ++g_langStamp; }
int g_photos() { return GameSettings::PhotosColor ? 1 : 0; }
void s_photos(int v) { if (auto* p = page<ReduxSettingsPage>()) { p->PressButtonTogglePhotosColor(v != 0); p->SetColoredPhotographs(v != 0); } else GameSettings::PhotosColor = v != 0; }
int g_teleport() { return GameSettings::MapTeleport; }
void s_teleport(int v) { GameSettings::MapTeleport = v; if (auto* p = page<ReduxSettingsPage>()) p->SetMapTeleportValue(v); }
int g_camType() { return GameSettings::CameraMode; }
void s_camType(int v) {
    GameSettings::CameraMode = v;
    Game1::ScaleChanged = true;
    Camera::SnapCameraTimer = 20.0f;
    if (auto* p = page<CameraSettingsPage>()) { p->SetCameraActiveType(v); p->UpdateCameraSettings(false); }
}
int g_classicSprites() { return GameSettings::ClassicSprites ? 1 : 0; }
void s_classicSprites(int v) {
    if (auto* p = page<GraphicsSettingsPage>()) { p->PressButtonToggleClassicItemSprites(v != 0); p->SetClassicSprites(v != 0); }
    else GameSettings::ClassicSprites = v != 0;
}
int g_classicMusic() { return GameSettings::ClassicMusic ? 1 : 0; }
void s_classicMusic(int v) {
    if (auto* p = page<AudioSettingsPage>()) { p->ToggleMusicCues(v != 0); p->SetClassicAudio(v != 0); return; }
    // AudioSettingsPage.ToggleMusicCues without the page: reload the overworld music tile.
    GameSettings::ClassicMusic = v != 0;
    auto* link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    Map* map = link ? link->Map : nullptr;
    if (!map || !map->Objects) return;
    auto* objs = map->Objects->GetObjectsOfType_Type(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMusicTile>());
    for (int i = 0; objs && i < objs->get_Count(); ++i)
        if (auto* mt = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjMusicTile*>(objs->get_Item(i))) mt->UpdateMusicData();
}
int g_music() { return GameSettings::get_MusicVolume(); }
void s_music(int v) { GameSettings::set_MusicVolume(v); if (auto* p = page<AudioSettingsPage>()) p->SetMusicVolume(v); }
int g_effects() { return GameSettings::get_EffectVolume(); }
void s_effects(int v) {
    if (Game1::AudioManager) Game1::AudioManager->UpdateSoundEffects();
    GameSettings::set_EffectVolume(v);
    if (auto* p = page<AudioSettingsPage>()) p->SetSoundVolume(v);
    sfxSelect();
}
int g_swap() { return GameSettings::SwapButtons ? 1 : 0; }
void s_swap(int v) { GameSettings::SwapButtons = v != 0; ControlHandler::SetConfirmCancelButtons(); }
int g_scale() {
    int maxScale = Game1::MaxGameScale + 1;
    return GameSettings::GameScale >= maxScale ? 0 : GameSettings::GameScale;
}
void s_scale(int v) {
    int maxScale = Game1::MaxGameScale + 1;
    GameSettings::GameScale = (v <= 0) ? maxScale : std::min(v, maxScale - 1);
    Game1::ScaleChanged = true;
}

const char* const kBorderVals[] = {"settings_game_menubricksA", "settings_game_menubricksB", "settings_game_menubricksC"};
const char* const kTeleVals[] = {"settings_redux_dungeonteleport_01", "settings_redux_dungeonteleport_02",
                                 "settings_redux_dungeonteleport_03", "settings_redux_dungeonteleport_04"};
const char* const kCamVals[] = {"settings_camera_cameratypeA", "settings_camera_cameratypeB", "settings_camera_cameratypeC"};

Row kGameRows[] = {
    {RowKind::Cycle, "settings_game_menubricks", gBorder, sBorder, 0, 2, 1, kBorderVals, {}, {}},
    {RowKind::Toggle, "settings_game_classicsword", g_classicSword, s_classicSword, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_game_autosave", g_autosave, s_autosave, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_game_hide_achievement", g_hideAch, s_hideAch, 0, 1, 1, nullptr, {}, {}},
};
Row kReduxRows[] = {
    {RowKind::Cycle, "settings_redux_dungeonteleport", g_teleport, s_teleport, 0, 3, 1, kTeleVals, {}, {}},
    {RowKind::Toggle, "settings_redux_vwfont", g_vwf, s_vwf, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_redux_nohelptext", g_noHelp, s_noHelp, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_redux_dialogskip", g_dialogSkip, s_dialogSkip, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_redux_uncensor", g_uncensor, s_uncensor, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_redux_unmissables", g_unmissables, s_unmissables, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_redux_photoscolor", g_photos, s_photos, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_redux_noanimaldmg", g_noAnimalDmg, s_noAnimalDmg, 0, 1, 1, nullptr, {}, {}},
};
Row kCameraRows[] = {
    {RowKind::Cycle, "settings_camera_cameratype", g_camType, s_camType, 0, 2, 1, kCamVals, {}, {}},
    {RowKind::Toggle, "settings_camera_fogdiscovery", g_fog, s_fog, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_camera_smoothcamera", g_smoothCam, s_smoothCam, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_camera_cameralock", g_camLock, s_camLock, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_camera_persistentitems", g_itemDrops, s_itemDrops, 0, 1, 1, nullptr, {}, {}},
};
// [menus] Disable UI Blur, GBC Color Correction, Dynamic Shadows and Object Lighting are
// not listed: they need shaders/passes the 3DS build does not have (no visible effect).
Row kVideoRows[] = {
    {RowKind::Cycle, "settings_video_game_scale", g_scale, s_scale, 0, 6, 1, nullptr, {}, {}},
    {RowKind::Cycle, "Heart Size", g_heartSize, s_heartSize, 1, 3, 1, nullptr, {}, {}},   // [heartsize] port option (no .lng key)
    {RowKind::Cycle, "Text Size", g_textSize, s_textSize, 1, 2, 1, nullptr, {}, {}},   // [textsize] port option (no .lng key)
    {RowKind::Toggle, "HUD Background", g_hudPanelGet, s_hudPanel, 0, 1, 1, nullptr, {}, {}},   // [hudpanel] port option (no .lng key)
    {RowKind::Toggle, "Modern Rupees", g_modernRupeesGet, s_modernRupees, 0, 1, 1, nullptr, {}, {}},   // [rupees] port option (no .lng key)
    {RowKind::Toggle, "settings_video_pixelsnap", g_pixelSnap, s_pixelSnap, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_video_epilepsysafe", g_epilepsy, s_epilepsy, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_graphics_fogeffects", g_fogFx, s_fogFx, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_graphics_globallights", g_globalLights, s_globalLights, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_graphics_screenshake", g_shake, s_shake, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_graphics_exscreenshake", g_exShake, s_exShake, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_graphics_classicsprites", g_classicSprites, s_classicSprites, 0, 1, 1, nullptr, {}, {}},
};
Row kAudioRows[] = {
    {RowKind::Slider, "settings_audio_music_volume", g_music, s_music, 0, 100, 10, nullptr, {}, {}},
    {RowKind::Slider, "settings_audio_effect_volume", g_effects, s_effects, 0, 100, 10, nullptr, {}, {}},
    {RowKind::Toggle, "settings_audio_classic_music", g_classicMusic, s_classicMusic, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_audio_heartbeep", g_heartBeep, s_heartBeep, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_audio_mute_powerups", g_mutePowerups, s_mutePowerups, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_audio_mute_achievement", g_muteAch, s_muteAch, 0, 1, 1, nullptr, {}, {}},
};
Row kControlRows[] = {
    {RowKind::Toggle, "settings_controls_swapbuttons", g_swap, s_swap, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_controls_classicmove", g_oldMove, s_oldMove, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Toggle, "settings_controls_digitalanalog", g_digitalAnalog, s_digitalAnalog, 0, 1, 1, nullptr, {}, {}},
    {RowKind::Text, "START  pause on the items (again: resume)", nullptr, nullptr, 0, 0, 0, nullptr, {}, {}},
    {RowKind::Text, "SELECT  pause on the map (again: resume)", nullptr, nullptr, 0, 0, 0, nullptr, {}, {}},
    {RowKind::Text, "Paused: Up past the items = settings", nullptr, nullptr, 0, 0, 0, nullptr, {}, {}},
    {RowKind::Text, "ZL / ZR  zoom the game", nullptr, nullptr, 0, 0, 0, nullptr, {}, {}},
    {RowKind::Text, "Tap an item, then a button slot", nullptr, nullptr, 0, 0, 0, nullptr, {}, {}},
};

struct Category { const char* key; Row* rows; int count; Txt t; };
Category g_cats[] = {
    {"settings_menu_game", kGameRows, static_cast<int>(sizeof(kGameRows) / sizeof(Row)), {}},
    {"settings_menu_redux", kReduxRows, static_cast<int>(sizeof(kReduxRows) / sizeof(Row)), {}},
    {"settings_menu_camera", kCameraRows, static_cast<int>(sizeof(kCameraRows) / sizeof(Row)), {}},
    {"settings_menu_video", kVideoRows, static_cast<int>(sizeof(kVideoRows) / sizeof(Row)), {}},
    {"settings_menu_audio", kAudioRows, static_cast<int>(sizeof(kAudioRows) / sizeof(Row)), {}},
    {"settings_menu_controls", kControlRows, static_cast<int>(sizeof(kControlRows) / sizeof(Row)), {}},
};
constexpr int kCatCount = static_cast<int>(sizeof(g_cats) / sizeof(Category));

// Settings page: full-width HD menu panel. Header with page arrows, scrolling rows,
// "Save & Continue" / "Quit to Menu" at the bottom (HD game-menu strings).
constexpr int SET_PX = 4, SET_PY = 4, SET_PW = 312, SET_PH = 200;
constexpr int ROW_H = 23, LIST_Y = 38, LIST_H = 138;
constexpr int ACT_Y = 180;

int listContentH(const Category& cat) { return cat.count * ROW_H; }

// Value text for a cycle/slider row, e.g. "Map Only" or "70%".
Txt& rowValue(Row& r) {
    int v = r.get ? r.get() : 0;
    if (r.kind == RowKind::Slider) return fmt(r.v, v, "%s%d%%");
    if (std::strcmp(r.label, "Heart Size") == 0 || std::strcmp(r.label, "Text Size") == 0) return fmt(r.v, v, "%s%dx");
    if (std::strcmp(r.label, "settings_video_game_scale") == 0) {
        if (v <= 0) {
            if (r.v.value != -1000 - g_langStamp || !r.v.s) own(r.v, -1000 - g_langStamp, lngStr("settings_video_autodetect", "Auto"));
            return r.v;
        }
#ifdef __3DS__
        return fmt(r.v, (int)zoomForStep(v), "%s%dx");
#else
        return fmt(r.v, v, "%s%dx");
#endif
    }
    if (r.values) {
        int idx = std::clamp(v, r.min, r.max);
        if (r.v.value != idx * 1000 + g_langStamp || !r.v.s) own(r.v, idx * 1000 + g_langStamp, lngStr(r.values[idx]));
        return r.v;
    }
    return fmt(r.v, v, "%s%d");
}

void drawArrow(DrawCtx& c, int cx, int cy, int dir, Color col) {
    // Small HD-style triangle (5px tall).
    for (int i = 0; i < 3; ++i) c.fill(cx + (dir < 0 ? i : -i), cy - i, 1, 2 * i + 1, col);
}

// Controller cursor: solid 1px white outline (plus the HD selection fill on the element).
void drawFocus(DrawCtx& c, int x, int y, int w, int h) {
    c.frame(x - 1, y - 1, w + 2, h + 2, kWhite);
}

void drawSettingsTab(DrawCtx& c) {
    static Txt tSave, tQuit, tSaved, tSure, tYes, tNo;
    c.round(SET_PX, SET_PY, SET_PW, SET_PH, kBlack);

    if (g_quitConfirm) {
        c.header(lng(tSure, "game_menu_exit_header", "Are you sure?"), SCREEN_W / 2.0f, SET_PY + 62, kWhite);
        int bw = 84, by = SET_PY + 104;
        regBtn(BTN_SET_YES, SCREEN_W / 2 - bw - 3, by, bw, 25);
        regBtn(BTN_SET_NO, SCREEN_W / 2 + 3, by, bw, 25);
        drawButton(c, SCREEN_W / 2 - bw - 3, by, bw, 25, lng(tYes, "game_menu_exit_yes", "Yes"), g_confirmSel == 0 || pressed(BTN_SET_YES));
        drawButton(c, SCREEN_W / 2 + 3, by, bw, 25, lng(tNo, "game_menu_exit_no", "No"), g_confirmSel == 1 || pressed(BTN_SET_NO));
        drawFocus(c, g_confirmSel == 0 ? SCREEN_W / 2 - bw - 3 : SCREEN_W / 2 + 3, by, bw, 25);
        return;
    }

    // Header: "<  Game Settings  >" plus one dot per HD settings page.
    static const char* const kHeaders[] = {"settings_game_header", "settings_redux_header", "settings_camera_header",
                                           "settings_video_header", "settings_audio_header", "settings_controls_header"};
    static Txt tHeaders[kCatCount];
    regBtn(BTN_SET_CAT + 100, SET_PX, SET_PY, 40, 32);
    regBtn(BTN_SET_CAT + 101, SET_PX + SET_PW - 40, SET_PY, 40, 32);
    c.round(SET_PX + 6, SET_PY + 5, 24, 20, pressed(BTN_SET_CAT + 100) ? kBtnSel : kBtn);
    c.round(SET_PX + SET_PW - 30, SET_PY + 5, 24, 20, pressed(BTN_SET_CAT + 101) ? kBtnSel : kBtn);
    drawArrow(c, SET_PX + 16, SET_PY + 15, -1, kWhite);
    drawArrow(c, SET_PX + SET_PW - 17, SET_PY + 15, 1, kWhite);
    bool headFocus = g_setFocus == -1;
    if (headFocus) {
        c.round(SET_PX + 6, SET_PY + 5, 24, 20, kBtnSel);
        c.round(SET_PX + SET_PW - 30, SET_PY + 5, 24, 20, kBtnSel);
        drawArrow(c, SET_PX + 16, SET_PY + 15, -1, kWhite);
        drawArrow(c, SET_PX + SET_PW - 17, SET_PY + 15, 1, kWhite);
        drawFocus(c, SET_PX + 6, SET_PY + 5, 24, 20);
        drawFocus(c, SET_PX + SET_PW - 30, SET_PY + 5, 24, 20);
    }
    c.header(lng(tHeaders[g_setCat], kHeaders[g_setCat]), SCREEN_W / 2.0f, SET_PY + 4, kWhite);
    int dotsW = kCatCount * 10;
    for (int i = 0; i < kCatCount; ++i) {
        int dx = SCREEN_W / 2 - dotsW / 2 + i * 10 + 2;
        regBtn(BTN_SET_CAT + i, dx - 3, SET_PY + 24, 10, 10);
        c.round(dx, SET_PY + 27, 6, 5, i == g_setCat ? kWhite : kBtn);
    }

    Category& cat = g_cats[g_setCat];
    int maxScroll = std::max(0, listContentH(cat) - LIST_H);
    g_setScroll = std::clamp(g_setScroll, 0, maxScroll);
    regBtn(BTN_SET_LIST, SET_PX, LIST_Y, SET_PW, LIST_H);
    c.clip(SET_PX, LIST_Y, SET_PW, LIST_H);
    for (int i = 0; i < cat.count; ++i) {
        Row& r = cat.rows[i];
        int y = LIST_Y + i * ROW_H - g_setScroll;
        if (y + ROW_H <= LIST_Y || y >= LIST_Y + LIST_H) continue;
        int x = SET_PX + 8, w = SET_PW - 16 - (maxScroll > 0 ? 6 : 0), h = ROW_H - 3;
        bool hot = pressed(BTN_SET_ROW + i) || pressed(BTN_SET_PREV + i) || pressed(BTN_SET_NEXT + i) || g_setFocus == i;
        switch (r.kind) {
            case RowKind::Toggle: {
                int on = r.get();
                regBtn(BTN_SET_ROW + i, x, y, w, h);
                c.round(x, y, w - 38, h, hot ? kBtnSel : kBtn);
                Txt& lab = lng(r.t, r.label);
                c.textC(lab, x + (w - 38) / 2.0f, y + (h - 10) / 2.0f - 1, kWhite);
                drawToggle(c, x + w - 34, y + (h - 16) / 2, on != 0);
                break;
            }
            case RowKind::Cycle:
            case RowKind::Slider: {
                regBtn(BTN_SET_PREV + i, x, y, w / 2, h);
                regBtn(BTN_SET_NEXT + i, x + w / 2, y, w - w / 2, h);
                c.round(x, y, w, h, hot ? kBtnSel : kBtn);
                Txt& lab = lng(r.t, r.label);
                Txt& val = rowValue(r);
                float tw = lab.w + (val.s && val.w > 0 ? val.w + 6 : 0);
                float tx = x + (w - tw) / 2.0f;
                int ty = y + (h - 10) / 2 - 1;
                if (r.kind == RowKind::Slider) ty -= 3;
                c.text(lab, tx, ty, kWhite);
                if (val.s && val.w > 0) c.text(val, tx + lab.w + 6, ty, Color(255, 236, 140, 255));
                drawArrow(c, x + 7, y + h / 2, -1, kWhite);
                drawArrow(c, x + w - 8, y + h / 2, 1, kWhite);
                if (r.kind == RowKind::Slider) {
                    int bx = x + 18, bw = w - 36, by = y + h - 6;
                    c.fill(bx, by, bw, 3, kSliderBg);
                    int fillw = (bw * (r.get() - r.min)) / std::max(1, r.max - r.min);
                    c.fill(bx, by, fillw, 3, kTogOnBg);
                    c.round(bx + fillw - 2, by - 2, 5, 7, kWhite);
                }
                break;
            }
            case RowKind::Text: {
                Txt& lab = lit(r.t, r.label);
                c.textC(lab, x + w / 2.0f, y + (h - 10) / 2.0f, Color(190, 196, 220, 255));
                break;
            }
        }
        if (g_setFocus == i) drawFocus(c, x, y, w, h);
    }
    c.unclip();
    if (maxScroll > 0) {
        int th = std::max(12, LIST_H * LIST_H / listContentH(cat));
        int ty = LIST_Y + (LIST_H - th) * g_setScroll / maxScroll;
        c.fill(SET_PX + SET_PW - 9, LIST_Y, 2, LIST_H, kSliderBg);
        c.round(SET_PX + SET_PW - 10, ty, 4, th, kBtnSel);
    }

    // Game menu actions.
    int bw = (SET_PW - 24) / 2;
    regBtn(BTN_SET_SAVE, SET_PX + 8, ACT_Y, bw, 20);
    regBtn(BTN_SET_QUIT, SET_PX + 16 + bw, ACT_Y, bw, 20);
    bool actFocus = g_setFocus == kFocusActions;
    if (g_savedTimer > 0) drawButton(c, SET_PX + 8, ACT_Y, bw, 20, lit(tSaved, "Saved!"), true);
    else drawButton(c, SET_PX + 8, ACT_Y, bw, 20, lng(tSave, "game_menu_save_continue", "Save & Continue"),
                    pressed(BTN_SET_SAVE) || (actFocus && g_setBtn == 0));
    drawButton(c, SET_PX + 16 + bw, ACT_Y, bw, 20, lng(tQuit, "game_menu_exit_to_the_menu", "Quit to Menu"),
               pressed(BTN_SET_QUIT) || (actFocus && g_setBtn == 1));
    if (actFocus) drawFocus(c, g_setBtn == 0 ? SET_PX + 8 : SET_PX + 16 + bw, ACT_Y, bw, 20);
}

void settingsRowAction(int row, int dir) {
    Category& cat = g_cats[g_setCat];
    if (row < 0 || row >= cat.count) return;
    Row& r = cat.rows[row];
    if (!r.get || !r.set) return;
    if (r.kind == RowKind::Toggle) {
        r.set(r.get() ? 0 : 1);
    } else {
        int v = r.get() + dir * r.step;
        if (r.kind == RowKind::Slider) v = std::clamp(v, r.min, r.max);
        else if (v > r.max) v = r.min;
        else if (v < r.min) v = r.max;
        if (std::strcmp(r.label, "settings_video_game_scale") == 0) {
            int maxScale = Game1::MaxGameScale + 1;
            if (v >= maxScale) v = 0;
            if (v < 0) v = maxScale - 1;
        }
        r.set(v);
    }
    markDirty();
    sfxClick();
}

void doSave() {
    GameManager* gm = Game1::GameManager;
    if (!gm || !gm->SaveManager) return;
    saveSettings();
    SaveGameSaveLoad::SaveGame(gm, true);
    ::ProjectZ::InGame::SaveLoad::AchievementManager::Save();
    g_settingsDirty = false;
    g_savedTimer = 120;
    sfxClick();
}

// Same steps as QuitGamePage.OnClickYes: back to the file select, never closes the app.
void doQuitToMenu() {
    GameManager* gm = Game1::GameManager;
    setPaused(false);
    g_quitConfirm = false;
    Game1::InProgress = false;
    if (gm && gm->SaveManager && gm->SaveManager->_historyEnabled) {
        gm->SaveManager->RevertHistory();
        gm->SaveManager->DisableHistory();
    }
    if (GameSettings::Autosave && gm) {
        saveSettings();
        SaveGameSaveLoad::SaveGame(gm, false);
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Save();
    }
    MapManager::CameraOffset = Vector2(0.0f, 0.0f);
    if (Game1::ScreenManager) Game1::ScreenManager->ChangeScreen(screenStr("MENU"));
    g_tab = Tab::Inventory;
    sfxClick();
}

// ============================================================================ tab bar

// ============================================================================ intro / title / file select

IntroScreen* intro() { return Game1::ScreenManager ? Game1::ScreenManager->Intro : nullptr; }

// Tiles a 32px-wide strip horizontally across [x0, x0+w) in world space, scrolled by `scroll`.
void tileStrip(DrawCtx& c, Texture2D* t, Rectangle src, int x0, int w, int y, float scroll, Color col) {
    if (!t || !t->tex) return;
    int sw = src.Width;
    int off = static_cast<int>(std::floor(scroll)) % sw;
    if (off < 0) off += sw;
    int start = x0 - ((x0 % sw) + sw) % sw - sw + off;
    for (int x = start; x < x0 + w; x += sw) c.tex(t, Rectangle(x, y, sw, src.Height), src, col);
}

void drawRain(DrawCtx& c, Texture2D* rain, int left, int top, int w, int h, float offX, float offY) {
    if (!rain || !rain->tex) return;
    int tw = HdTexture::LogicalWidth(rain), th = HdTexture::LogicalHeight(rain);
    float ox = std::fmod(std::fmod(offX, static_cast<float>(tw)) + tw, static_cast<float>(tw));
    float oy = std::fmod(std::fmod(offY, static_cast<float>(th)) + th, static_cast<float>(th));
    for (float y = top - oy; y < top + h; y += th)
        for (float x = left - ox; x < left + w; x += tw)
            c.tex(rain, Rectangle(static_cast<int>(x), static_cast<int>(y), tw, th), Rectangle(0, 0, tw, th));
}

// Draws the part of the HD intro world that lies just below the top-screen camera.
void drawIntroWorld(DrawCtx& c, IntroScreen* in, bool menuScene) {
    int st = static_cast<int>(in->_currentState);
    bool storm = !menuScene && (st == 0 || st == 2);
    bool picture = !menuScene && st == 1;
    float s = static_cast<float>(std::max<int>(1, in->_scale));
    float camX = menuScene ? 0.0f : in->_cameraCenter.X;
    float camY = menuScene ? 64.0f : in->_cameraCenter.Y;
    int left = static_cast<int>(std::floor(camX - 160.0f / s));
    int top = static_cast<int>(std::floor(camY + 120.0f / s));
    int vw = static_cast<int>(std::ceil(320.0f / s)) + 2, vh = static_cast<int>(std::ceil(240.0f / s)) + 2;

    double t = Game1::TotalTime;
    Matrix m = Matrix::CreateScale(s);
    m.M41 = -left * s;
    m.M42 = -top * s;

    if (storm || picture) {
        c.fill(0, 0, SCREEN_W, SCREEN_H, picture ? kBlack : in->_raftLowerColor);
        c.setMatrix(&m);
        if (storm) {
            // Ocean bands continuing the top-screen sea, getting darker with depth.
            Rectangle wave = in->_oceanRectangle;
            wave.Y += in->_thunderIndex * (wave.Height + 16);
            int base = static_cast<int>(in->_oceanPosition3.Y) + 16;
            for (int k = 0; k < 6; ++k) {
                int y = base + k * 40;
                if (y + wave.Height < top || y > top + vh) continue;
                tileStrip(c, in->_sprOcean, wave, left, vw, y, in->_oceanPosition3.X * (1.0f - k * 0.15f) + k * 11, kWhite);
            }
        }
        float rx = static_cast<float>(t / 2.5 + std::sin(t / 500.0) * 5.0);
        float ry = static_cast<float>(t / 2.3);
        drawRain(c, in->_sprRain, left, top, vw, vh, -rx - left, -ry - top);
        c.setMatrix(nullptr);
        if (storm && in->_thunderTransition > 0) c.fill(0, 0, SCREEN_W, SCREEN_H, premul(kWhite, std::ceil(std::clamp(in->_thunderTransition * 1.5f, 0.0f, 1.0f) * 3.0f) / 3.0f));
        return;
    }

    // Beach / title / file select: trees, sand and surf, then the open sea with swell.
    c.fill(0, 0, SCREEN_W, SCREEN_H, in->_islandOcean);
    c.setMatrix(&m);
    Texture2D* waves = in->_sprWaves;
    Texture2D* introTex = IntroScreen::get__sprIntro();
    if (in->_spriteBackground && in->_spriteMountain && introTex) {
        float mo = camX * 0.5f;
        int bw = in->_spriteBackground->SourceRectangle.Width;
        c.tex(introTex, Rectangle(static_cast<int>(-bw / 2 + mo), 0, bw, in->_spriteBackground->SourceRectangle.Height), in->_spriteBackground->ScaledRectangle);
        Rectangle ms = in->_spriteMountain->SourceRectangle;
        c.tex(introTex, Rectangle(static_cast<int>(in->_mountainRightPosition.X + mo), 0, ms.Width, ms.Height), ms);
        c.begin();
        c.sb->Draw(introTex, Vector2(in->_mountainLeftPosition.X + mo, 0), Nullable<Rectangle>(ms), kWhite, 0.0f, Vector2(0, 0), 1.0f, SpriteEffects::FlipHorizontally, 0.0f);
    }
    float treeOff = camX * 0.075f;
    int treeY = static_cast<int>(in->_treePosition.Y);
    tileStrip(c, waves, in->_treesRectangle, left, vw, treeY, treeOff, kWhite);
    tileStrip(c, waves, in->_sandRectangle, left, vw, treeY + in->_treesRectangle.Height, 0, kWhite);
    Rectangle wr = in->_waveRectangle;
    int frame = in->_currentFrame;
    if (menuScene) frame = static_cast<int>(t / 220.0) % 10;
    Rectangle w0 = wr;
    w0.Y += frame * 32;
    int waveY = static_cast<int>(in->_wavePosition.Y);
    tileStrip(c, waves, w0, left, vw, waveY, 0, kWhite);
    // Extra swell rows (the HD world ends here): the same foam frames, offset and fading out.
    for (int k = 1; k < 9; ++k) {
        int y = waveY + k * 30;
        if (y > top + vh) break;
        Rectangle wk = wr;
        wk.Y += ((frame + k * 3) % 10) * 32;
        // Opaque foam rows, tinted with one flat HD lavender (colour multiply, no alpha).
        tileStrip(c, waves, wk, left, vw, y, static_cast<float>(k * 13 + std::sin(t / 900.0 + k) * 4.0), Color(168, 160, 255, 255));
    }
    c.setMatrix(nullptr);
    if (!menuScene && in->_strandFadeCount > 0)
        c.fill(0, 0, SCREEN_W, SCREEN_H, premul(kWhite, std::ceil(std::clamp(in->_strandFadeCount / std::max(1.0f, in->StrandFadeTime), 0.0f, 1.0f) * 3.0f) / 3.0f));
}

// Copy of a logo sprite with its dark (black) pixels turned white, alpha kept.
// Built once per source texture/rectangle (the logo texture changes with language).
Texture2D* whiteLogoText(Texture2D* srcTex, Rectangle r) {
    static Texture2D* s_src = nullptr;
    static Rectangle s_rect;
    static Texture2D* s_white = nullptr;
    if (!srcTex || r.Width <= 0 || r.Height <= 0) return nullptr;
    if (s_white && s_src == srcTex && s_rect == r) return s_white;
    std::vector<uint8_t> px((size_t)r.Width * r.Height * 4);
    srcTex->getPixels(r, px.data());
    for (size_t i = 0; i < px.size(); i += 4) {
        if (px[i + 3] && px[i] < 96 && px[i + 1] < 96 && px[i + 2] < 96) px[i] = px[i + 1] = px[i + 2] = 255;
    }
    s_white = Texture2D::fromRGBA(r.Width, r.Height, px);
    ::System::gc::pin(s_white);
    s_src = srcTex; s_rect = r;
    return s_white;
}

// The logo opens/closes vertically like the HD title logo (no alpha fade).
void drawLogoCard(DrawCtx& c, IntroScreen* in, float alpha, int y) {
    if (alpha <= 0.01f) return;
    Color col = kWhite;
    if (in->_spriteLogo0 && in->_spriteLogo1) {
        int w = in->_spriteLogo0->SourceRectangle.Width, h = in->_spriteLogo0->SourceRectangle.Height;
        int x = (SCREEN_W - w * 2) / 2;
        float k = std::sin(std::clamp(alpha, 0.0f, 1.0f) * 1.5707963f);
        int lh = static_cast<int>(h * 2 * k) & ~1;
        int ly = y + (h * 2 - lh) / 2;
        c.tex(in->_spriteLogo0->Texture, Rectangle(x, ly, w * 2, lh), in->_spriteLogo0->ScaledRectangle, col);
        // "THE LEGEND OF" / "LINK'S AWAKENING" are black, made for the HD title's
        // light sky; here they sit on the dark storm sea, so draw them white.
        Rectangle src1 = in->_spriteLogo1->ScaledRectangle;
        if (Texture2D* white = whiteLogoText(in->_spriteLogo1->Texture, src1))
            c.tex(white, Rectangle(x, ly, w * 2, lh), Rectangle(0, 0, src1.Width, src1.Height), col);
        else
            c.tex(in->_spriteLogo1->Texture, Rectangle(x, ly, w * 2, lh), src1, col);
        if (in->_spriteDX && alpha >= 1.0f) {
            int dw = in->_spriteDX->SourceRectangle.Width, dh = in->_spriteDX->SourceRectangle.Height;
            c.tex(in->_spriteDX->Texture, Rectangle(x + w * 2 - dw + 6, y + h * 2 - 2, dw, dh), in->_spriteDX->ScaledRectangle, col);
        }
    }
}

void drawPrompt(DrawCtx& c, Txt& t, int y, bool blink, bool big = false) {
    if (blink && (g_frame / 32) % 4 == 3) return;   // classic on/off blink
    Color fg = kWhite, bg = kSeaDark;
    if (big) {
        float cx = SCREEN_W / 2.0f;
        c.header(t, cx - 1, y, bg); c.header(t, cx + 1, y, bg); c.header(t, cx, y - 1, bg); c.header(t, cx, y + 1, bg);
        c.header(t, cx + 1, y + 2, bg);
        c.header(t, cx, y, fg);
        return;
    }
    c.textOutlined(t, std::floor(SCREEN_W / 2.0f - t.w / 2), static_cast<float>(y), fg, bg);
}

// File select: what the touch screen will do once the adventure starts.
void drawMenuCard(DrawCtx& c) {
    static Txt tHead, tInv, tInvD, tMap, tMapD, tSet, tSetD, tFoot;
    int x = 12, y = 56, w = SCREEN_W - 24, h = 132;
    drawSolidBox(c, x, y, w, h);
    c.header(lit(tHead, "触摸屏"), SCREEN_W / 2.0f, y + 4, kWhite);
    GameManager* gm = Game1::GameManager;
    struct Line { Txt* t; Txt* d; const char* key; const char* fb; const char* desc; };
    Line lines[3] = {
        {&tInv, &tInvD, "overlay_inventory", "道具栏", "先点道具，再点按键"},
        {&tMap, &tMapD, "overlay_map", "地图", "点选地点；用 - / + 缩放"},
        {&tSet, &tSetD, "settings_menu_header", "设置", "齿轮：设置、保存、退出"},
    };
    for (int i = 0; i < 3; ++i) {
        int ly = y + 30 + i * 30;
        c.round(x + 8, ly, 30, 24, kBtn);
        // Icons straight from the game: sword, map marker, options gear.
        if (i == 0 && gm && gm->ItemManager) {
            c.begin();
            static String* s_sword = nullptr;
            if (!s_sword) { s_sword = managed("sword1"); ::System::gc::pin(static_cast<::System::Object*>(s_sword)); }
            ItemDrawHelper::DrawItem(c.sb, gm->ItemManager->get_Item(s_sword), Vector2(x + 8 + 11, ly + 4), kWhite, 1, false);
        } else if (i == 1 && overlay() && overlay()->_mapOverlay && overlay()->_mapOverlay->_animationSelection) {
            c.begin();
            overlay()->_mapOverlay->_animationSelection->DrawBasic(c.sb, Vector2(x + 8 + 8, ly + 5), kWhite, 1.0f);
        } else if (i == 2 && Resources::SprIconOptions) {
            Texture2D* gi = Resources::SprIconOptions;
            int gw = HdTexture::LogicalWidth(gi), gh = HdTexture::LogicalHeight(gi), sc = HdTexture::GetScale(gi);
            c.tex(gi, Rectangle(x + 8 + (30 - gw) / 2, ly + (24 - gh) / 2, gw, gh), Rectangle(0, 0, gw * sc, gh * sc));
        }
        c.text(lng(*lines[i].t, lines[i].key, lines[i].fb), x + 44, ly + 1, kWhite);
        c.text(lit(*lines[i].d, lines[i].desc), x + 44, ly + 12, Color(170, 180, 210, 255));
    }
    c.textC(lit(tFoot, "START 道具　SELECT 地图"), SCREEN_W / 2.0f, y + h - 13, Color(200, 200, 200, 255));
}

bool psActive();
void psDrawBottom(DrawCtx& c);

void drawIntroMode(DrawCtx& c, bool menu) {
    if (menu && psActive()) { psDrawBottom(c); return; }
    IntroScreen* in = intro();
    if (!in || !in->_sprOcean) {
        c.fill(0, 0, SCREEN_W, SCREEN_H, kBlack);
        return;
    }
    drawIntroWorld(c, in, menu);
    static Txt tStart, tLoading, tTap;
    static int s_logoFrames = 0;
    if (menu) {
        drawMenuCard(c);
        return;
    }
    int st = static_cast<int>(in->_currentState);
    bool title = st == static_cast<int>(IntroScreen_States::StrandLogo);
    // The logo lives on the bottom screen until the top screen shows it (no duplicates).
    static int s_lastFrame = 0;
    int step = std::clamp(g_frame - s_lastFrame, 1, 10);
    s_lastFrame = g_frame;
    if (!title) s_logoFrames = std::min(s_logoFrames + step, 60);
    else s_logoFrames = std::max(s_logoFrames - 3 * step, 0);
    float logoA = s_logoFrames / 60.0f;
    if (st == 1) logoA *= 0.0f;   // Link close-up: keep the bottom dark
    drawLogoCard(c, in, logoA, 40);
    if (!Game1::get_FinishedLoading()) {
        static int s_dots = 0;
        s_dots = (g_frame / 20) % 4;
        drawPrompt(c, fmt(tLoading, s_dots, "正在加载%s", s_dots == 0 ? "" : s_dots == 1 ? "." : s_dots == 2 ? ".." : "..."), 200, false);
        return;
    }
    if (title) {
        drawPrompt(c, lit(tStart, "按 START"), 132, true, true);
        drawPrompt(c, lit(tTap, "或轻触屏幕"), 156, false);
    } else {
        drawPrompt(c, lit(tStart, "按 START"), 196, true, true);
    }
    regBtn(BTN_INTRO_TAP, 0, 0, SCREEN_W, SCREEN_H);
}

// ============================================================================ input

int bagFromBtn(int id) {
    GameManager* gm = Game1::GameManager;
    int n = bagCount(gm);
    if (id >= BTN_INV_ITEM && id < BTN_INV_ITEM + n) return id - BTN_INV_ITEM;
    return -1;
}
int handFromBtn(int id) {
    if (id >= BTN_INV_HAND && id < BTN_INV_HAND + Values::HandItemSlots) return id - BTN_INV_HAND;
    return -1;
}

void equip(int hand, int bag) {
    GameManager* gm = Game1::GameManager;
    if (!gm || hand < 0 || bag < 0) return;
    swapEquipment(gm, hand, bag + Values::HandItemSlots);
    sfxEquip();
}

// [menus] A tap on an item only focuses it (its name goes to the strip); equipping is a drag
// while playing, or a button press while paused (the HD inventory cursor).
void tapBag(int bag) {
    InventoryOverlay* inv = inventory();
    GameManager* gm = Game1::GameManager;
    if (!inv || !gm) return;
    if (inv->_selectedItemSlot == bag) {
        GameItemCollected* it = gm->Equipment->at(bag + Values::HandItemSlots);
        if (it && it->Name && it->Name->utf8() == "ocarina") {
            if (!inv->MoveOcarinaSelection(1) && !inv->MoveOcarinaSelection(-1)) sfxBump();
            else sfxSelect();
            la::focusBagTap(bag);
            return;
        }
    }
    inv->_selectedItemSlot = bag;
    la::focusBagTap(bag);
    sfxSelect();
}

void tapHand(int hand) { la::focusHandTap(hand); }

void handleTap(int id) {
    if (id < 0) return;
    if (id == BTN_INTRO_TAP) {
        if (Game1::get_FinishedLoading() && Game1::ScreenManager) {
            Game1::ScreenManager->ChangeScreen(screenStr("MENU"));
            sfxClick();
        }
        return;
    }
    if (id == BTN_TAB_BASE + static_cast<int>(Tab::Inventory) && g_tab == Tab::Settings) { resumeFromSettings(); return; }
    // [menus] layout A
    if (id == 270) { la::changePage(-1); return; }                       // la::ID_PAGE_PREV
    if (id == 271) { la::changePage(1); return; }                        // la::ID_PAGE_NEXT
    if (id == 272) { if (g_invFocus) resumeGame(); return; }             // la::ID_STRIP (paused: resume)
    if (id >= 280 && id < 284) { la::pauseActivate(id - 280); return; }  // la::ID_PAUSE_ROW
    if (id == 290) { la::closePause(); return; }                         // la::ID_PAUSE_RESUME
    if (id == 291) { la::focusCurrentPage(); return; }                   // la::ID_PAUSE_FOCUS
    if (id >= 720 && id < 760) { la::journeyTap(id - 720); return; }     // la::ID_JOUR
    if (id >= 770 && id < 778) { la::floorTap(id - 770); return; }       // la::ID_FLOOR
    if (id == 780) { g_mapIsland = true; g_mapPanned = false; sfxEquip(); return; }   // la::ID_DUN_MAP
    if (id >= BTN_TAB_BASE && id < BTN_TAB_BASE + 3) { setTab(static_cast<Tab>(id - BTN_TAB_BASE)); return; }
    if (int h = handFromBtn(id); h >= 0) { tapHand(h); return; }
    if (int b = bagFromBtn(id); b >= 0) { g_armedTimer = -1; tapBag(b); return; }

    Map* map = currentMap();
    bool dungeon = map && map->IsDungeon;
    bool island = !dungeon || g_mapIsland;
    if (id == BTN_MAP_TOGGLE) {
        if (dungeon) { g_mapIsland = !g_mapIsland; g_mapPanned = false; sfxEquip(); }
        return;
    }
    if (id == BTN_ZOOM_OUT) {
        if (island && g_mapZoom > 1) { --g_mapZoom; g_mapPanned = false; sfxSelect(); }
        else sfxBump();
        return;
    }
    if (id == BTN_ZOOM_IN) {   // [menus] the zoom plate toggles 1x / 2x
        if (island) { g_mapZoom = g_mapZoom > 1 ? 1 : 2; g_mapPanned = false; sfxSelect(); }
        else sfxBump();
        return;
    }
    if (id == BTN_TELEPORT) { doTeleport(); return; }
    if (g_tab == Tab::Settings && !la::pauseOpen() && sv9::handleTap(id)) return;
    if (id >= BTN_SET_CAT && id < BTN_SET_CAT + kCatCount) {
        g_setCat = id - BTN_SET_CAT; g_setScroll = 0; g_quitConfirm = false; g_setFocus = -1; sfxClick(); return;
    }
    if (id == BTN_SET_CAT + 100 || id == BTN_SET_CAT + 101) {
        g_setCat = (g_setCat + (id == BTN_SET_CAT + 100 ? kCatCount - 1 : 1)) % kCatCount;
        g_setScroll = 0; g_setFocus = -1; sfxClick(); return;
    }
    if (id >= BTN_SET_ROW && id < BTN_SET_ROW + 40) { g_setFocus = id - BTN_SET_ROW; settingsRowAction(id - BTN_SET_ROW, 1); return; }
    if (id >= BTN_SET_PREV && id < BTN_SET_PREV + 40) { g_setFocus = id - BTN_SET_PREV; settingsRowAction(id - BTN_SET_PREV, -1); return; }
    if (id >= BTN_SET_NEXT && id < BTN_SET_NEXT + 40) { g_setFocus = id - BTN_SET_NEXT; settingsRowAction(id - BTN_SET_NEXT, 1); return; }
    if (id == BTN_SET_SAVE) { g_setFocus = kFocusActions; g_setBtn = 0; doSave(); return; }
    if (id == BTN_SET_QUIT) { g_setFocus = kFocusActions; g_setBtn = 1; g_quitConfirm = true; g_confirmSel = 1; sfxClick(); return; }
    if (id == BTN_SET_NO) { g_quitConfirm = false; sfxClick(); return; }
    if (id == BTN_SET_YES) { doQuitToMenu(); return; }
    if (id == BTN_SET_RESUME) { setTab(Tab::Inventory); return; }
}

void mapTap(int tx, int ty) {
    int ox, oy, z;
    overworldOrigin(ox, oy, z);
    int mx = (tx - ox) / z - 8, my = (ty - oy) / z - 8;
    if (mx < 0 || my < 0 || mx >= 128 || my >= 128) { g_selX = g_selY = -1; return; }
    int rx = mx / 8, ry = my / 8;
    if (!roomDiscovered(rx, ry)) { sfxBump(); return; }
    if (rx == g_selX && ry == g_selY) { g_selX = g_selY = -1; sfxSelect(); return; }
    g_selX = rx;
    g_selY = ry;
    g_selPop = 0;
    g_mapPanned = true;   // keep the view where the player is looking
    la::mapTapped();
    sfxSelect();
}

// Host test hook: LADXHD_TEST_TAPS="f:x,y;f:x,y>x2,y2;..." replays taps/drags at game frames
// (counted from the first in-game frame); also "f:START", "f:SELECT", "f:ZL", "f:ZR".
struct TestTouch { bool down; int x, y; uint32_t pad; };
// Game-mode events count game frames (LADXHD_TEST_TAPS); Menu-mode events count frames spent
// on the MENU screen (LADXHD_TEST_MENU_TAPS).
int g_menuFrames = 0;
TestTouch testTouch(int gameFrame, bool menu = false) {
    static std::vector<std::pair<int, std::string>> s_gameEvents, s_menuEvents;
    static bool s_parsed[2] = {false, false};
    std::vector<std::pair<int, std::string>>& s_events = menu ? s_menuEvents : s_gameEvents;
    if (!s_parsed[menu]) {
        s_parsed[menu] = true;
        if (const char* e = std::getenv(menu ? "LADXHD_TEST_MENU_TAPS" : "LADXHD_TEST_TAPS")) {
            std::string all(e);
            size_t pos = 0;
            while (pos < all.size()) {
                size_t end = all.find(';', pos);
                if (end == std::string::npos) end = all.size();
                std::string ev = all.substr(pos, end - pos);
                size_t colon = ev.find(':');
                if (colon != std::string::npos) s_events.emplace_back(std::atoi(ev.c_str()), ev.substr(colon + 1));
                pos = end + 1;
            }
        }
    }
    TestTouch t{false, 0, 0, 0};
    for (auto& ev : s_events) {
        int d = gameFrame - ev.first;
        if (d < 0 || d > 120) continue;
        const std::string& a = ev.second;
        // "START" holds 2 frames, "START*20" holds 20 frames.
        std::string name = a.substr(0, a.find('*'));
        int hold = a.find('*') != std::string::npos ? std::atoi(a.c_str() + a.find('*') + 1) : 2;
        static const struct { const char* n; uint32_t bit; } kPadNames[] = {
            {"START", PAD_START}, {"SELECT", PAD_BACK}, {"ZL", PAD_ZL}, {"ZR", PAD_ZR}, {"UP", PAD_UP}, {"DOWN", PAD_DOWN},
            {"LEFT", PAD_LEFT}, {"RIGHT", PAD_RIGHT}, {"A", PAD_A}, {"B", PAD_B}, {"X", PAD_X}, {"Y", PAD_Y},
            {"L", PAD_L}, {"R", PAD_R}, {"SUP", STICK_UP}, {"SDOWN", STICK_DOWN}};
        bool isPad = false;
        for (auto& pn : kPadNames) {
            if (name == pn.n) {
                isPad = true;
                if (d < hold) t.pad |= pn.bit;
            }
        }
        if (isPad) continue;
        int x1 = 0, y1 = 0, x2 = -1, y2 = -1;
        if (std::sscanf(a.c_str(), "%d,%d>%d,%d", &x1, &y1, &x2, &y2) < 2) continue;
        // "x,y" taps for 3 frames; "x,y*N" holds the touch for N frames.
        if (x2 < 0) { if (d < (a.find('*') != std::string::npos ? hold : 3)) { t.down = true; t.x = x1; t.y = y1; } continue; }
        if (d > 12) continue;
        if (d < 11) { t.down = true; t.x = x1 + (x2 - x1) * d / 10; t.y = y1 + (y2 - y1) * d / 10; }
    }
    return t;
}

int g_gameFrames = 0;

void updateTouch(bool isGame) {
    plat::Input in = plat::input();
    if (!g_scenario.empty()) {
        TestTouch t = testTouch(g_gameFrames);
        if (t.down) { in.touchDown = true; in.touchX = t.x; in.touchY = t.y; }
    }
    bool down = in.touchDown;
    bool justDown = down && !g_prevTouch;
    bool justUp = !down && g_prevTouch;
    g_prevTouch = down;
    if (down) { g_touchX = in.touchX; g_touchY = in.touchY; }

    if (justDown) {
        g_pressId = hitTest(g_btnsLast, in.touchX, in.touchY);
        g_startX = in.touchX;
        g_startY = in.touchY;
        g_dragMoved = false;
        g_dragKind = 0;
        g_panOrgX = g_mapPanX;
        g_panOrgY = g_mapPanY;
        g_setScrollOrg = g_setScroll;
        if (isGame && g_tab == Tab::Inventory && !la::pauseOpen()) {
            if (int b = bagFromBtn(g_pressId); b >= 0) {
                GameManager* gm = Game1::GameManager;
                if (gm && gm->Equipment->at(b + Values::HandItemSlots)) { g_dragKind = 1; g_dragIndex = b; }
            } else if (int h = handFromBtn(g_pressId); h >= 0) {
                GameManager* gm = Game1::GameManager;
                if (gm && gm->Equipment->at(h)) { g_dragKind = 2; g_dragIndex = h; }
            }
        }
        if (isGame && g_tab == Tab::Settings && !la::pauseOpen()) {
            if (sv9::handleTouchHold(g_pressId, in.touchX, in.touchY, true)) return;
        }
        return;
    }
    if (down && g_pressId >= 0) {
        int dx = in.touchX - g_startX, dy = in.touchY - g_startY;
        if (!g_dragMoved && dx * dx + dy * dy >= 64) g_dragMoved = true;   // 8 px: below that it is a tap
        if (isGame && g_tab == Tab::Settings && !la::pauseOpen()) {
            if (sv9::handleTouchHold(g_pressId, in.touchX, in.touchY, false)) return;
        }
        if (g_pressId == 283) {   // la::ID_PAUSE_ROW + 3: Quit without Saving is a 1 s hold
            const Btn* b = findBtn(g_btnsLast, 283);
            bool inside = b && in.touchX >= b->x && in.touchX < b->x + b->w && in.touchY >= b->y && in.touchY < b->y + b->h;
            if (!inside) { la::quitHoldEnd(); g_pressId = -1; return; }
            if (la::quitHoldTick(true)) { g_pressId = -1; return; }
            return;
        }
        if (g_dragMoved && g_pressId == BTN_MAP_VIEW) {
            g_mapPanned = true;
            g_mapPanX = g_panOrgX - dx;
            g_mapPanY = g_panOrgY - dy;
        }
        if (g_dragMoved && (g_pressId == BTN_SET_LIST || (g_pressId >= BTN_SET_ROW && g_pressId < BTN_SET_NEXT + 40))) {
            g_setScroll = g_setScrollOrg - dy;
            // A slider follows the finger instead of scrolling.
        }
        return;
    }
    if (justUp && g_pressId >= 0) {
        int id = g_pressId;
        g_pressId = -1;
        if (isGame && g_tab == Tab::Settings && !la::pauseOpen() && sv9::endTouchHold()) return;
        if (id == 283) { la::quitHoldEnd(); return; }
        int upId = hitTest(g_btnsLast, g_touchX, g_touchY);
        if (g_dragMoved) {
            if (g_dragKind != 0) {
                int toHand = handFromBtn(upId), toBag = bagFromBtn(upId);
                if (g_dragKind == 1 && toHand >= 0) { inventory()->_selectedItemSlot = g_dragIndex; equip(toHand, g_dragIndex); }
                else if (g_dragKind == 2 && toHand >= 0 && toHand != g_dragIndex) { swapEquipment(Game1::GameManager, g_dragIndex, toHand); sfxEquip(); }
                else if (g_dragKind == 2 && toBag >= 0) { equip(g_dragIndex, toBag); }
            }
            g_dragKind = 0;
            return;
        }
        g_dragKind = 0;
        if (id == BTN_MAP_VIEW) { mapTap(g_startX, g_startY); return; }
        if (id == BTN_SET_LIST) return;
        if (upId == id) handleTap(id);
    }
}

// ============================================================================ controller navigation

// Direction "presses" from the D-pad or the circle pad, with key repeat (18 frames, then every 5).
uint32_t navDirections(uint32_t pad) {
    static uint32_t s_last = 0;
    static int s_held = 0;
    uint32_t dirs = 0;
    if (pad & (PAD_UP | STICK_UP)) dirs |= PAD_UP;
    if (pad & (PAD_DOWN | STICK_DOWN)) dirs |= PAD_DOWN;
    if (pad & (PAD_LEFT | STICK_LEFT)) dirs |= PAD_LEFT;
    if (pad & (PAD_RIGHT | STICK_RIGHT)) dirs |= PAD_RIGHT;
    uint32_t out = dirs & ~s_last;
    if (dirs && dirs == s_last) {
        ++s_held;
        if (s_held >= 18 && (s_held - 18) % 5 == 0) out = dirs;
    } else {
        s_held = 0;
    }
    s_last = dirs;
    return out;
}

#include "player_select.inc"
bool psActive() { return ps::S.active; }
void psDrawBottom(DrawCtx& c) { ps::drawBottom(c); }

bool rowFocusable(const Row& r) { return r.kind != RowKind::Text; }

void settingsScrollToFocus() {
    if (g_setFocus < 0 || g_setFocus >= kFocusActions) return;
    int top = g_setFocus * ROW_H;
    if (top < g_setScroll) g_setScroll = top;
    if (top + ROW_H > g_setScroll + LIST_H) g_setScroll = top + ROW_H - LIST_H;
}

void settingsChangePage(int dir) {
    g_setCat = (g_setCat + dir + kCatCount) % kCatCount;
    g_setScroll = 0;
    g_setFocus = -1;
    sfxClick();
}


// Settings page: up/down between header, rows and the two action buttons; left/right change the
// value (or page / button); A activates; B backs out (closes the confirmation or resumes).
void settingsNav(uint32_t dirs, uint32_t pressedPad) {
    if (g_quitConfirm) {
        if (dirs & (PAD_LEFT | PAD_RIGHT)) { g_confirmSel ^= 1; sfxSelect(); }
        if (pressedPad & PAD_A) {
            if (g_confirmSel == 0) doQuitToMenu();
            else { g_quitConfirm = false; sfxClick(); }
        } else if (pressedPad & PAD_B) {
            g_quitConfirm = false;
            sfxClick();
        }
        return;
    }
    Category& cat = g_cats[g_setCat];
    if (pressedPad & PAD_L) { settingsChangePage(-1); return; }
    if (pressedPad & PAD_R) { settingsChangePage(1); return; }
    if (pressedPad & PAD_B) { resumeFromSettings(); return; }
    if (g_setFocus != -1 && g_setFocus != kFocusActions && (g_setFocus >= cat.count || !rowFocusable(cat.rows[g_setFocus])))
        g_setFocus = -1;

    if (dirs & PAD_DOWN) {
        int f = g_setFocus;
        if (f == kFocusActions) { sfxBump(); }
        else {
            int i = f + 1;
            while (i < cat.count && !rowFocusable(cat.rows[i])) ++i;
            g_setFocus = i < cat.count ? i : kFocusActions;
            sfxSelect();
        }
    } else if (dirs & PAD_UP) {
        int f = g_setFocus;
        if (f == -1) { sfxBump(); }
        else {
            int i = (f == kFocusActions ? cat.count : f) - 1;
            while (i >= 0 && !rowFocusable(cat.rows[i])) --i;
            g_setFocus = i;   // -1 = header
            sfxSelect();
        }
    }
    int dir = (dirs & PAD_LEFT) ? -1 : (dirs & PAD_RIGHT) ? 1 : 0;
    if (dir != 0) {
        if (g_setFocus == -1) settingsChangePage(dir);
        else if (g_setFocus == kFocusActions) { g_setBtn = dir < 0 ? 0 : 1; sfxSelect(); }
        else {
            Row& r = cat.rows[g_setFocus];
            if (r.kind == RowKind::Toggle) {
                int want = dir > 0 ? 1 : 0;
                if (r.get && r.get() != want) settingsRowAction(g_setFocus, 1);
                else sfxBump();
            } else {
                settingsRowAction(g_setFocus, dir);
            }
        }
    }
    if (pressedPad & PAD_A) {
        if (g_setFocus == -1) settingsChangePage(1);
        else if (g_setFocus == kFocusActions) {
            if (g_setBtn == 0) doSave();
            else { g_quitConfirm = true; g_confirmSel = 1; sfxClick(); }
        } else settingsRowAction(g_setFocus, 1);
    }
    settingsScrollToFocus();
}

// Paused map (START, then SELECT): the D-pad moves the HD room cursor over visited rooms like
// the HD map, A shows the place name again, X teleports (HD Map Teleporter), L/R zoom,
// Y switches dungeon / island inside a dungeon.
String* managedIdle() {
    static String* s = nullptr;
    if (!s) { s = managed("idle"); ::System::gc::pin(static_cast<::System::Object*>(s)); }
    return s;
}

void mapNav(uint32_t dirs, uint32_t pressedPad) {
    GameManager* gm = Game1::GameManager;
    OverlayManager* o = overlay();
    Map* map = currentMap();
    bool dungeon = map && map->IsDungeon;
    if ((pressedPad & PAD_Y) && dungeon) { g_mapIsland = !g_mapIsland; g_mapPanned = false; sfxEquip(); }
    bool island = !dungeon || g_mapIsland;
    if (!island || !gm || !gm->MapVisibility) return;
    if (pressedPad & PAD_L) handleTap(BTN_ZOOM_OUT);
    if (pressedPad & PAD_R) handleTap(BTN_ZOOM_IN);
    if (g_selX < 0) {
        if (gm->PlayerMapPosition.HasValue) { g_selX = gm->PlayerMapPosition.Value.X; g_selY = gm->PlayerMapPosition.Value.Y; }
        else { g_selX = 8; g_selY = 8; }
    }
    int dx = (dirs & PAD_LEFT) ? -1 : (dirs & PAD_RIGHT) ? 1 : 0;
    int dy = (dirs & PAD_UP) ? -1 : (dirs & PAD_DOWN) ? 1 : 0;
    if (dx || dy) {
        int w = gm->MapVisibility->GetLength(0), h = gm->MapVisibility->GetLength(1);
        int nx = (g_selX + dx + w) % w, ny = (g_selY + dy + h) % h;
        if (roomDiscovered(nx, ny)) {
            g_selX = nx;
            g_selY = ny;
            g_selPop = 0;
            g_mapPanned = false;   // the view follows the cursor
            if (o && o->_mapOverlay && o->_mapOverlay->_animationSelection) {
                o->_mapOverlay->_animationSelection->Stop();
                o->_mapOverlay->_animationSelection->Play_s(managedIdle());
            }
            sfxSelect();
        } else {
            sfxBump();
        }
    }
    if (pressedPad & PAD_A) { g_selPop = 0; sfxClick(); }
    if ((pressedPad & PAD_X) && teleportAvailable()) doTeleport();
}

// ============================================================================ test scenarios (host only)

void testSetupGame(GameManager* gm, const std::string& mode) {
    Game1::ScreenManager->ChangeScreen(screenStr("GAME"));
    gm->CreateNewSaveFile(0, managed("Link"));
    if (MapManager::ObjLink) {
        bool dungeon = mode.find("dungeon") != std::string::npos;
        MapManager::ObjLink->SaveMap = managed(dungeon ? "dungeon1.map" : "overworld.map");
        MapManager::ObjLink->SavePosition = dungeon ? Vector2(560.0f, 700.0f) : Vector2(416.0f, 1368.0f);
    }
    SaveGameSaveLoad::SaveGame(gm, false);
    gm->LoadSaveFile(0);
    auto give = [&](const char* name, int count, int slot = -1) {
        auto* ic = ::System::gc_alloc<GameItemCollected>();
        ic->__ctor(managed(name));
        ic->Count = count;
        gm->CollectItem(ic, slot, false, true);
    };
    give("sword1", 1, 1);
    give("feather", 1, 2);
    give("ocarina", 1, 3);
    give("powder", 15, 4);
    give("bomb", 20, 5);
    give("shovel", 1, 6);
    give("hookshot", 1, 7);
    give("bow", 23, 8);
    give("magicRod", 1, 9);
    give("boomerang", 1, 10);
    give("shield", 1, 11);
    give("ruby", 51);
    give("shell", 7);
    give("heartMeter", 2);
    give("instrument0", 1);
    give("instrument1", 1);
    give("instrument2", 1);
    give("dkey1", 1);
    give("dkey2", 1);
    give("trade1", 1);
    give("flippers", 1);
    if (mode.find("dungeon") != std::string::npos) {
        give("dmap", 1);
        give("compass", 1);
        give("smallkey", 2);
    }
    gm->MaxHearts = 6;
    gm->CurrentHealth = 22;
    gm->PlayerMapPosition = Nullable<Point>(Point(2, 10));
    if (gm->MapVisibility && gm->MapVisibility->GetLength(0) >= 16 && gm->MapVisibility->GetLength(1) >= 16) {
        for (int y = 8; y <= 15; ++y)
            for (int x = 0; x <= 7; ++x) gm->MapVisibility->at(x, y) = true;
        gm->MapVisibility->at(3, 13) = true;
    }
    ItemDrawHelper::Init();
}

// Runs once the game finished loading. Scenario names: intro, title, menu, inv, inv_armed,
// map, map_zoom1, map_zoom3, map_sel, dungeon, dungeon_island, set_game, set_redux,
// set_camera, set_video, set_audio, set_controls, set_quit, dialog.
void maybeRunTestScenario() {
    static bool s_done = false;
    static int s_wait = 0;
    if (s_done) return;
    const char* env = std::getenv("LADXHD_TEST_SCENARIO");
    if (!env || !env[0]) { s_done = true; return; }
    if (!Game1::get_FinishedLoading() || !Game1::GameManager || !Game1::ScreenManager) return;
    g_scenario = env;
    const std::string& mode = g_scenario;
    if (mode == "intro") { s_done = true; return; }
    if (mode == "title") {
        IntroScreen* in = intro();
        if (in && ++s_wait > 30) {
            // Same as pressing START during the intro: jump to the logo.
            in->_currentState = IntroScreen_States::StrandLogo;
            in->_logoState = 1;
            in->_cameraCenter = Vector2(0.0f, in->_logoPosition.Y + in->_spriteLogo0->ScaledRectangle.Height + 5);
            s_done = true;
        }
        return;
    }
    if (mode == "menu") {
        // The MENU screen is registered a few frames after loading; ChangeScreen ignores unknown ids.
        if (!Game1::ScreenManager->GetScreen(screenStr("MENU"))) return;
        Game1::ScreenManager->ChangeScreen(screenStr("MENU")); s_done = true; return;
    }
    if (!Game1::ScreenManager->GetScreen(screenStr("GAME"))) return;
    if (++s_wait < 30) return;
    s_done = true;
    testSetupGame(Game1::GameManager, mode);
}

void testLate() {
    static int s_frames = 0;
    if (g_scenario.empty() || g_mode != Mode::Game) return;
    ++s_frames;
    const std::string& mode = g_scenario;
    if (s_frames == 5) {
        if (mode.rfind("map", 0) == 0 || (mode.rfind("dungeon", 0) == 0 && mode != "dungeon_inv")) setTab(Tab::Map, false);
        if (mode == "map_zoom1") g_mapZoom = 1;
        if (mode == "map_zoom3") g_mapZoom = 3;
        if (mode == "map_sel") { g_selX = 2; g_selY = 9; }

        if (mode.rfind("set_", 0) == 0) {
            setTab(Tab::Settings, false);
            const char* cats[] = {"set_game", "set_redux", "set_camera", "set_video", "set_audio", "set_controls", "set_cheats"};
            for (int i = 0; i < 7; ++i) if (mode == cats[i]) { g_setCat = i; sv9::setPage(i); }
            if (mode == "set_quit") g_quitConfirm = true;
        }
        if (mode == "inv_armed") { g_armedHand = 3; if (inventory()) inventory()->_selectedItemSlot = 1; }
    }
    if (s_frames == 120 && mode == "dungeon_island") g_mapIsland = true;
    if (s_frames == 60 && mode == "dialog") Game1::GameManager->StartDialog(managed("ocarina_bad"));
    // Reproduce the shield pickup's two simultaneous messages without touching real saves.
    if (s_frames == 60 && (mode == "shield_toast" || mode == "shield_toast_large")) {
        s_textSize(mode == "shield_toast_large" ? 2 : 1);
        Game1::GameManager->StartDialog(managed("shield_intro"));
        ::ProjectZ::InGame::Overlay::AchievementOverlay::Push(1);
    }
    if (s_frames == 60 && mode == "map_hint") Game1::GameManager->StartDialog(managed("dmap"));

    // Unlock the photo album and open it so the Chinese photo atlas can be checked.
    if (s_frames == 40 && mode == "photos") {
        for (int i = 1; i <= 12; ++i) {
            char k[16];
            std::snprintf(k, sizeof k, "photo_%d", i);
            Game1::GameManager->SaveManager->SetString(String::FromUtf8(k), String::FromUtf8("1"));
        }
        Game1::GameManager->InGameOverlay->OpenPhotoOverlay();
    }
    // Select photo_6, one of the entries whose caption differs between the English and Chinese atlases.
    if (s_frames == 45 && mode == "photos" && Game1::GameManager->InGameOverlay->_photoOverlay) {
        auto* po = Game1::GameManager->InGameOverlay->_photoOverlay;
        po->_cursorIndex = 6;               // photo_7: caption differs between English and Chinese
        po->_isShowingImage = true;
        po->_transitionCounter = 130.0f;
        po->_transitionValue = 1.0f;
    }
    // "powtest": Mute Powerups on, pick up a Piece of Power, log the music state
    if (mode == "powtest" && s_frames == 60) {
        ::ProjectZ::InGame::Things::GameSettings::MutePowerups = std::getenv("POW_UNMUTED") == nullptr;
        if (Game1::AudioManager) Game1::AudioManager->InitPieceOfPower();
    }
    if (mode == "powtest" && (s_frames == 61 || s_frames == 300) && Game1::AudioManager) {
        auto* am = Game1::AudioManager;
        std::printf("[powtest] f=%d music=%d,%d,%d\n", s_frames, (int)am->_musicArray->at(0), (int)am->_musicArray->at(1), (int)am->_musicArray->at(2));
    }
    if (s_frames == 10) {
        if (std::getenv("LADXHD_TEST_VWF")) s_vwf(1);   // Variable Width Font through the menu setter
    }
    if (s_frames == 200) {
        if (OverlayManager* o = overlay()) if (o->TextboxOverlay && o->TextboxOverlay->IsOpen) o->TextboxOverlay->Init();
    }
}

Mode currentMode() {
    ScreenManager* sm = Game1::ScreenManager;
    String* id = sm ? sm->get_CurrentScreenId() : nullptr;
    if (!id) return Mode::Boot;
    if (String::op_Equality(id, screenStr("GAME"))) return Game1::GameManager && Game1::GameManager->InGameOverlay ? Mode::Game : Mode::Boot;
    if (String::op_Equality(id, screenStr("MENU"))) return Mode::Menu;
    return Mode::Intro;
}

#include "layout_a.inc"
#include "settings_v9.inc"

// ============================================================================ redraw scheduling
//
// The bottom target is persistent: when nothing visible changed, draw() returns without
// touching it. The HD inventory render target is refreshed only when its content changes.

struct Sig {
    uint64_t h = 1469598103934665603ull;
    void add(int64_t v) { h = (h ^ static_cast<uint64_t>(v)) * 1099511628211ull; }
    void ptr(const void* p) { add(static_cast<int64_t>(reinterpret_cast<uintptr_t>(p))); }
};

uint64_t g_lastInvSig = 0, g_lastScreenSig = 0, g_animSig = 0;
bool g_invValid = false;           // render target holds the current inventory
bool g_forceRedraw = true;
int  g_lastDrawFrame = -1000, g_lastInvFrame = -1000;
int  g_statFrames = 0, g_statDraws = 0, g_statRt = 0;

String* g_invKeys[40] = {};
int g_invKeyCount = 0;

void addItemSig(Sig& s, GameManager* gm) {
    if (g_invKeyCount == 0) {
        static const char* const kKeys[] = {
            "ruby", "shell", "goldLeaf", "flippers", "potion", "heartMeter", "smallkey", "dmap", "compass",
            "stonebeak", "nightmarekey", "dkey1", "dkey2", "dkey3", "dkey4", "dkey5",
            "instrument0", "instrument1", "instrument2", "instrument3", "instrument4", "instrument5", "instrument6", "instrument7",
            "trade0", "trade1", "trade2", "trade3", "trade4", "trade5", "trade6", "trade7", "trade8", "trade9",
            "trade10", "trade11", "trade12", "trade13", "trade14"};
        for (const char* k : kKeys) {
            String* m = managed(k);
            ::System::gc::pin(static_cast<::System::Object*>(m));
            g_invKeys[g_invKeyCount++] = m;
        }
    }
    for (int i = 0; i < g_invKeyCount; ++i) {
        GameItemCollected* ic = gm->GetItem(g_invKeys[i]);
        s.ptr(ic);
        if (ic) s.add(ic->Count);
    }
}

// Everything the HD inventory render target shows.
uint64_t inventorySig() {
    Sig s;
    GameManager* gm = Game1::GameManager;
    InventoryOverlay* inv = inventory();
    if (!gm || !inv || !gm->Equipment) return 0;
    s.ptr(inv->_renderTarget);
    int n = gm->Equipment->get_Length();
    for (int i = 0; i < n; ++i) {
        GameItemCollected* ic = gm->Equipment->at(i);
        s.ptr(ic);
        if (ic) s.add(ic->Count);
    }
    addItemSig(s, gm);
    s.add(inv->_selectedItemSlot);
    s.add(gm->SelectedOcarinaSong);
    if (gm->OcarinaSongs) for (int i = 0; i < gm->OcarinaSongs->get_Length(); ++i) s.add(gm->OcarinaSongs->at(i));
    s.add(gm->CurrentHealth);
    s.add(gm->MaxHearts);
    s.add(gm->CloakType);
    s.add(ItemDrawHelper::_rubyCount);
    s.add(ItemDrawHelper::_heartCount);
    s.add(Values::HandItemSlots);
    s.add(GameSettings::ClassicSprites);
    s.add(GameSettings::Uncensored);
    s.add(g_langStamp);
    // The HD cycles the instrument colours (8 s per cycle); follow it at ~1.7 Hz.
    bool anyInstrument = false;
    for (int i = 16; i < 24 && i < g_invKeyCount; ++i) if (gm->GetItem(g_invKeys[i])) anyInstrument = true;
    if (anyInstrument && ItemDrawHelper::instrument_color_cycle) s.add(static_cast<int64_t>(ItemDrawHelper::_colorCounter / 600.0f));
    return s.h;
}

int animFrame(Animator* a) { return a ? a->_currentFrameIndex : -1; }

// Everything else drawn on the bottom screen while in game.
uint64_t screenSig(uint64_t invSig) {
    uint64_t laSig = la::sig();
    Sig s;
    s.add(static_cast<int64_t>(laSig));
    GameManager* gm = Game1::GameManager;
    OverlayManager* o = overlay();
    Map* map = currentMap();
    s.add(static_cast<int>(g_tab));
    s.add(g_langStamp);
    s.add(GameSettings::MenuBorder);
    s.add(g_prevTouch);
    s.add(g_pressId);
    s.add(g_dragKind);
    s.add(g_dragMoved);
    if (g_dragKind != 0 && g_dragMoved) { s.add(g_touchX); s.add(g_touchY); }
    s.add(static_cast<int64_t>(g_fade * 64));
    s.ptr(map);
    if (g_tab == Tab::Inventory || g_tab == Tab::Map) {
        s.add(static_cast<int64_t>(invSig));
        s.add(g_armedHand);
        if (g_armedHand >= 0) s.add((g_frame / 10) % 2);
        s.add(g_invFocus);
        s.add(g_gearFocus);
        if (gm) {
            if (gm->PlayerMapPosition.HasValue) { s.add(gm->PlayerMapPosition.Value.X); s.add(gm->PlayerMapPosition.Value.Y); }
            s.add(gm->PlayerDungeonPosition.X);
            s.add(gm->PlayerDungeonPosition.Y);
            if (gm->MapVisibility) {
                int w = gm->MapVisibility->GetLength(0), h = gm->MapVisibility->GetLength(1);
                int64_t bits = 0;
                for (int y = 0; y < h; ++y)
                    for (int x = 0; x < w; ++x)
                        if (gm->MapVisibility->at(x, y)) bits += (x + 1) * 31 + (y + 1) * 1009;
                s.add(bits);
            }
        }
        // HD marker animations, sampled at 7.5 Hz at most.
        if (o && o->_mapOverlay && (g_frame % 8) == 0) {
            g_animSig = 0;
            Sig a;
            a.add(animFrame(o->_mapOverlay->_animationPlayer));
            if (g_tab == Tab::Map) a.add(animFrame(o->_mapOverlay->_animationSelection));
            if (map && map->IsDungeon && o->_dungeonOverlay) a.add(animFrame(o->_dungeonOverlay->_animationPlayer));
            g_animSig = a.h;
        }
        s.add(static_cast<int64_t>(g_animSig));
    }
    if (g_tab == Tab::Map) {
        s.add(g_mapZoom);
        s.add(g_mapIsland);
        s.add(g_mapPanned);
        s.add(static_cast<int64_t>(g_mapPanX));
        s.add(static_cast<int64_t>(g_mapPanY));
        s.add(g_selX);
        s.add(g_selY);
        s.add(static_cast<int64_t>(g_selPop * 16));
        s.add(GameSettings::MapTeleport);
        s.add(ItemDrawHelper::_rubyCount);
    }
    if (g_tab == Tab::Settings) {
        s.add(static_cast<int64_t>(sv9::sig()));
    }
    return s.h;
}

} // namespace

// ============================================================================ entry points

void update() {
    ++g_frame;
    if (g_savedTimer > 0) --g_savedTimer;
    if (g_armedTimer > 0 && --g_armedTimer == 0) g_armedHand = -1;
    if (g_btnsNow.capacity() < 160) { g_btnsNow.reserve(160); g_btnsLast.reserve(160); }

    GameManager* gm = Game1::GameManager;
    init3dsDefaults(gm);
    maybeRunTestScenario();

    if (!g_scenario.empty() && Game1::LanguageManager) {
        static int s_logged = -2;
        if (Game1::LanguageManager->CurrentLanguageIndex != s_logged) {
            s_logged = Game1::LanguageManager->CurrentLanguageIndex;
            std::fprintf(stderr, "[dual] language %s\n", fromLangCode().c_str());
        }
    }
    if (Game1::LanguageManager) {
        static String* s_lang = nullptr;
        String* lang = Game1::LanguageManager->CurrentLanguageCode;
        if (lang != s_lang) {
            s_lang = lang;
            ++g_langStamp;
        }
    }

    Mode mode = currentMode();
    if (mode != g_mode) {
        g_prevMode = g_mode;
        g_mode = mode;
        g_forceRedraw = true;
        g_invValid = false;
        g_fade = 1.0f;
        if (mode == Mode::Game) {
            if (!g_scenario.empty()) std::fprintf(stderr, "[dual] game mode at frame %d\n", g_frame);
            g_tab = Tab::Inventory;
            g_pausedByUs = false;
            g_selX = g_selY = -1;
            g_mapIsland = false;
        }
    }
    if (g_fade > 0) g_fade = std::max(0.0f, g_fade - 1.0f / 24.0f);
    testLate();

    if (mode == Mode::Game) ++g_gameFrames;
    if (mode == Mode::Menu) ++g_menuFrames;
    if (!g_scenario.empty()) {
        // Host tests: the injected buttons go into the platform input, so the HD sees them too.
        const_cast<plat::Input&>(plat::input()).pad |= mode == Mode::Menu ? testTouch(g_menuFrames, true).pad : testTouch(g_gameFrames).pad;
    }
    const plat::Input& in = plat::input();
    uint32_t pad = in.pad;
    uint32_t padPressed = pad & ~g_prevPad;
    g_prevPad = pad;

    if (mode == Mode::Game && gm) {
        syncTopHud(gm);
        OverlayManager* o = gm->InGameOverlay;
        // Safety net: the HD inventory / options menu must never be open on the top screen.
        if (o->_currentMenuState == OverlayManager_MenuState::Inventory ||
            (o->_currentMenuState == OverlayManager_MenuState::Menu && !g_pausedByUs)) {
            if (!g_scenario.empty()) std::fprintf(stderr, "[dual] safety net closed HD menu state %d at game frame %d\n",
                                                  static_cast<int>(o->_currentMenuState), g_gameFrames);
            o->CloseOverlay();
            ++g_hdMenuBlocked;
        }
        // Our pause ended elsewhere (e.g. SELECT closed it inside the HD overlay manager)?
        if (g_pausedByUs && o->_currentMenuState != OverlayManager_MenuState::Menu) g_pausedByUs = false;
        if (g_tab == Tab::Settings && !g_pausedByUs) setPaused(true);
        if (g_invFocus && !g_pausedByUs) g_invFocus = false;
        // [menus] Paused Items page: the HD inventory cursor moves over the bag and every
        // button (B included) equips the focused item.
        if (g_invFocus && g_tab == Tab::Inventory && o->_inventoryOverlay && gm->Equipment && !la::pauseOpen()) {
            if (g_menuSkip > 0) --g_menuSkip;
            else o->_inventoryOverlay->UpdateMenu();
        }
        g_prevPadForGear = pad;

        maskHdSelect(g_pausedByUs);
        Tab tabAtFrameStart = g_tab;
        // [menus] START: running -> pause list; pause list or a paused page -> resume.
        // SELECT: next page (also while paused on a page); nothing while the pause list is open.
        // Settings keeps its own handling (START / B go back to the pause list).
        // With a dialog open, START belongs to the dialog (HD "Enable Dialog Skip").
        const bool dialogOpen = o->TextboxOverlay && o->TextboxOverlay->IsOpen && !g_pausedByUs;
        if ((padPressed & PAD_START) && !dialogOpen) {
            o->DisableInventoryToggle = true;
            if (la::pauseOpen()) la::closePause();
            else if (g_tab == Tab::Settings) sv9::onStart();
            else if (g_invFocus) resumeGame();
            else la::openPause();
        }
        if (padPressed & PAD_BACK) {
            if (o->_currentMenuState == OverlayManager_MenuState::None) o->DisableOverlayToggle = true;
            if (la::pauseOpen()) la::focusCurrentPage();
            else if (g_tab != Tab::Settings) la::changePage(1);
        }
        Map* map = currentMap();
        bool dungeon = map && map->IsDungeon;
        // ZL / ZR are left to the game (top-screen zoom); the map zoom is touch-only.

        // Controller navigation while the game is paused by the bottom screen.
        uint32_t dirs = navDirections(pad);
        if (tabAtFrameStart == g_tab && !(padPressed & (PAD_START | PAD_BACK))) {
            if (g_navSkip > 0) --g_navSkip;
            else if (la::pauseOpen()) la::pauseNav(dirs, padPressed, pad);
            else if (g_tab == Tab::Settings && g_pausedByUs) sv9::nav(dirs, padPressed);
            else if (g_tab == Tab::Map && g_invFocus) mapNav(dirs, padPressed);
            else if (g_tab == Tab::Journey && g_invFocus) la::journeyNav(dirs);
        }

        // The HD reads START/SELECT itself in OverlayManager::Update (after this function) and
        // its edge detection does not always match ours (CloseOverlay resets its input state,
        // page changes poll input again...). So while START or SELECT is down, and for a few
        // frames after any overlay state change, keep it from opening its inventory/menu on the
        // top screen. The HD clears these flags at the end of every OverlayManager::Update, so
        // nothing stays blocked once the buttons are released.
        int hdState = static_cast<int>(o->_currentMenuState);
        if (hdState != g_lastHdState) g_resetGuard = 3;
        g_lastHdState = hdState;
        bool guard = g_resetGuard > 0;
        if (g_resetGuard > 0) --g_resetGuard;
        uint32_t held = pad;
        static const bool s_noGuard = std::getenv("LADXHD_TEST_NOGUARD") != nullptr;   // host regression test
        if (s_noGuard) { guard = false; held = padPressed; }
        if ((held & PAD_START) || guard) o->DisableInventoryToggle = true;
        if (((held & PAD_BACK) || guard) && o->_currentMenuState == OverlayManager_MenuState::None)
            o->DisableOverlayToggle = true;
        // Animate the HD map markers (the HD only does this while its inventory is open).
        if (o->_mapOverlay) {
            if (o->_mapOverlay->_animationPlayer) o->_mapOverlay->_animationPlayer->Update();
            if (o->_mapOverlay->_animationSelection) o->_mapOverlay->_animationSelection->Update();
        }
        if (dungeon && o->_dungeonOverlay && o->_dungeonOverlay->_animationPlayer) o->_dungeonOverlay->_animationPlayer->Update();
        if (g_selPop < 1.0f) g_selPop = std::min(1.0f, g_selPop + 0.12f);
        la::tick();
    } else if (mode != Mode::Game) {
        g_pausedByUs = false;
        maskHdSelect(false);
    }

    // [menus] Player Select owns the MENU screen's input while its page is up.
    bool psOwns = mode == Mode::Menu && ps::update(pad, padPressed);
    {
        plat::Input& w = const_cast<plat::Input&>(plat::input());
        ps::S.swallow &= w.pad;
        if (psOwns) {
            w.pad = 0;
            w.lx = w.ly = w.rx = w.ry = w.lt = w.rt = 0;
            for (auto& k : w.keys) k = 0;
        } else {
            w.pad &= ~ps::S.swallow;   // a press that left Player Select never reaches the next page
        }
    }
    if (!psOwns) updateTouch(mode == Mode::Game);
}

void drawTop() {
    if (!Game1::SpriteBatch || !Resources::SprWhite) return;
    const bool drawPs = (g_mode == Mode::Menu && ps::S.active);
    const bool drawPause = (g_mode == Mode::Game && la::pauseOpen());
    const bool drawSet = (g_mode == Mode::Game && g_tab == Tab::Settings && !la::pauseOpen());
    if (g_scenario == "photos") {
        // Test-only: prove which atlas GetPhotoSprite resolves to.
        static DrawCtx dbg;
        dbg.sb = Game1::SpriteBatch;
        dbg.white = Resources::SprWhite;
        dbg.hasMat = false;
        dbg.scissor = false;
        dbg.open = false;
        if (GraphicsDevice::instance) GraphicsDevice::instance->SetRenderTarget(nullptr);
        dbg.begin();
        if (auto* sp = Resources::GetPhotoSprite(managed("photo_7"))) dbg.atlas(sp, 16, 16, 1);
        if (auto* sp = Resources::GetPhotoSprite(managed("photo_8"))) dbg.atlas(sp, 184, 16, 1);
    }
    if (!drawPs && !drawPause && !drawSet) return;
    if (GraphicsDevice::instance) GraphicsDevice::instance->SetRenderTarget(nullptr);
    static DrawCtx c;
    c.sb = Game1::SpriteBatch;
    c.white = Resources::SprWhite;
    c.hasMat = false;
    c.scissor = false;
    c.open = false;
    if (drawPs) ps::drawTopCard(c);
    else if (drawPause) la::drawPauseTopCard(c);
    else if (drawSet) sv9::drawTop(c);
    c.end();
}

void draw() {
    SpriteBatch* sb = Game1::SpriteBatch;
    if (!g_scissorRs) {
        g_scissorRs = ::System::gc_alloc<RasterizerState>();
        g_scissorRs->cull = ::Microsoft::Xna::Framework::Graphics::CullMode::None;
        g_scissorRs->scissor = true;
        ::System::gc::pin(static_cast<::System::Object*>(g_scissorRs));
    }

    ++g_statFrames;
    if (!g_scenario.empty() && g_statFrames % 600 == 0) {
        std::fprintf(stderr, "[dual] last 600 frames: %d redraws, %d inventory renders, HD menus closed by safety net: %d\n",
                     g_statDraws, g_statRt, g_hdMenuBlocked);
        g_statDraws = g_statRt = 0;
    }

    // Decide whether anything visible changed since the last redraw.
    bool dirty = g_forceRedraw || g_fade > 0;
    bool periodic = (g_frame - g_lastDrawFrame >= 120);
    if (g_mode == Mode::Game) {
        // [menus] Layout A draws the items itself: the HD inventory render target is not used,
        // its signature only tells when something changed.
        bool usesInv = g_tab != Tab::Settings;
        uint64_t inv = usesInv ? inventorySig() : 0;
        if (inv != g_lastInvSig) { g_lastInvSig = inv; dirty = true; }
        uint64_t scr = screenSig(inv);
        if (scr != g_lastScreenSig) dirty = true;
        g_lastScreenSig = scr;
    } else {
        // Intro / title / file select: continuous artwork, refreshed at 15 Hz.
        if (g_frame % 4 == 0) periodic = true;
        static uint64_t s_psSig = 0;
        uint64_t ps = ps::S.active ? ps::sig() : 0;
        if (ps != s_psSig) dirty = true;
        s_psSig = ps;
    }
    static int s_keepRedraw = 0;
    if (dirty) s_keepRedraw = 2;
    bool redraw = (s_keepRedraw > 0) || periodic;
    if (!redraw) return;   // the bottom target keeps the previous image
    if (s_keepRedraw > 0) --s_keepRedraw;
    g_forceRedraw = false;
    g_lastDrawFrame = g_frame;
    ++g_statDraws;

    plat::setScreen(plat::Screen::Bottom);
    if (GraphicsDevice::instance) GraphicsDevice::instance->SetRenderTarget(nullptr);
    plat::clear(0, 0, 0, 255);
    g_btnsNow.clear();

    DrawCtx& c = g_ctx;
    c.sb = sb;
    c.white = Resources::SprWhite;
    c.hasMat = false;
    c.scissor = false;
    c.open = false;

    if (!sb || !c.white || !c.white->tex) {
        g_btnsLast.swap(g_btnsNow);
        plat::setScreen(plat::Screen::Top);
        return;
    }

    switch (g_mode) {
        case Mode::Boot:
        case Mode::Intro:
            drawIntroMode(c, false);
            break;
        case Mode::Menu:
            drawIntroMode(c, true);
            break;
        case Mode::Game: {
            if (g_tab == Tab::Settings && !la::pauseOpen()) {
                sv9::drawBottom(c);
            } else {
                la::drawPage(c);
            }
            break;
        }
    }
    // Mode transitions: stepped fade (3 levels), whole screen, like the GB palette fades.
    if (g_fade > 0) {
        float q = std::ceil(g_fade * 3.0f) / 3.0f;
        c.fill(0, 0, SCREEN_W, SCREEN_H, premul(kBlack, q));
    }

    c.end();
    g_btnsLast.swap(g_btnsNow);
    plat::setScreen(plat::Screen::Top);
}

} // namespace dual
