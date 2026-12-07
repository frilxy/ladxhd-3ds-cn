// [menus] In-game bottom screen, layout A (docs/menu-spec.md §2-5, mockups v9 items_* / journey /
// map_*), and the pause list (v7 "pause", restyled to v9 rules).
//
// Included by dual_screen.cpp inside its anonymous namespace, after player_select.inc (it reuses
// the ps:: parchment kit) and after the map / tap helpers. Pages: Items -> Journey -> Map.

namespace la {

using ps::PAGE; using ps::ROW; using ps::ROW_HI; using ps::SEL; using ps::SEL_HI; using ps::ORN;
using ps::EDGE; using ps::DEEP; using ps::DARK; using ps::TXT; using ps::TXT2; using ps::INK;
using ps::RED; using ps::RED_FILL; using ps::BG_IN; using ps::KNOB;
using ps::Lit; using ps::Fmt; using ps::str; using ps::fstr; using ps::fset; using ps::fvalid;
using ps::shape; using ps::inset; using ps::say; using ps::seal; using ps::rect; using ps::measure;

const Color SEA_D(36, 52, 104, 255);
const Color EGG  (242, 238, 230, 255);
const Color EGG_S(170, 150, 190, 255);
const Color SHADOW(0, 0, 0, 90);        // premultiplied: silhouette of a missing thing

// Frame and bottom row (inclusive boxes).
constexpr int FR_X0 = 6, FR_Y0 = 16, FR_X1 = 313, FR_Y1 = 192;
constexpr int PB_Y0 = 197, PB_Y1 = 236;
constexpr int PBL_X0 = 4, PBL_X1 = 83, PBR_X0 = 236, PBR_X1 = 315;
constexpr int ST_X0 = 88, ST_X1 = 231;

enum Id : int {
    ID_PAGE_PREV = 270,
    ID_PAGE_NEXT = 271,
    ID_STRIP     = 272,
    ID_PAUSE_ROW = 280,   // + row 0..3
    ID_PAUSE_RESUME = 290,
    ID_PAUSE_FOCUS  = 291,
    ID_JOUR      = 720,   // + thing 0..39
    ID_FLOOR     = 770,   // + floor 0..7
    ID_DUN_MAP   = 780,
};

struct State {
    bool pauseList = false;
    int pauseFocus = 0;
    int quitHold = 0;              // frames the Quit row has been held (touch or A)
    int quitHintFrame = -1000;
    int focusBag = -1, focusHand = -1, focusFrame = -1000;
    int jFocus = 0, jFocusFrame = -1000;
    int selFrame = -1000;          // map region tapped at
    int dunFloor = -1;             // floor shown on the dungeon map (-1: Link's floor)
};
State L;

// ---------------------------------------------------------------------------- data

String* keyStr(const char* k) {
    static std::vector<std::pair<const char*, String*>> cache;
    for (auto& e : cache) if (e.first == k) return e.second;
    String* s = managed(k);
    ::System::gc::pin(static_cast<::System::Object*>(s));
    cache.emplace_back(k, s);
    return s;
}

DictAtlasEntry* spr(const char* k) { return Resources::GetSprite(keyStr(k)); }

int itemCount(const char* k) {
    GameItemCollected* it = getItem(Game1::GameManager, k);
    return it ? it->Count : 0;
}

// Short labels using the HD Chinese pickup names (dialog_chn.lng).
const char* itemName(const std::string& k) {
    static const char* const names[][2] = {
        {"sword1", "剑"}, {"sword2", "可湖霖之剑"}, {"shield", "盾"}, {"mirrorShield", "镜盾"},
        {"feather", "洛克鸟的羽毛"}, {"stonelifter", "力量手镯"}, {"stonelifter2", "强力手镯"},
        {"pegasusBoots", "天马之鞋"}, {"shovel", "铁铲"}, {"magicRod", "魔术杖"}, {"hookshot", "钩索"},
        {"boomerang", "回旋镖"}, {"ocarina", "陶笛"}, {"bow", "弓箭组合"}, {"bomb", "炸弹"}, {"powder", "魔法粉"},
        {"flippers", "灯鱼怪蛙鞋"}, {"potion", "秘密药品"}, {"toadstool", "酣睡菇"},
    };
    for (auto& n : names) if (k == n[0]) return n[1];
    return nullptr;
}

const char* const kInstrument[8] = {"满月小提琴", "海螺号角", "海百合铃铛", "浪涛竖琴",
                                    "暴风马林巴琴", "珊瑚三角铁", "夕静风琴", "远雷鼓"};
const char* const kTrade[14] = {"耀西娃娃", "缎带", "狗粮", "香蕉", "棒子", "蜂巢", "凤梨",
                                "朱槿", "山羊的信", "扫把", "钓钩", "项链", "人鱼鳞片", "透视镜"};

const char* const kTradeKey[14] = {"trade0", "trade1", "trade2", "trade3", "trade4", "trade5", "trade6",
                                   "trade7", "trade8", "trade9", "trade10", "trade11", "trade12", "trade13"};

int tradeIndex() {   // the trade item held now (the last one of the chain the player has)
    GameManager* gm = Game1::GameManager;
    for (int i = 13; i >= 0; --i) if (gm && gm->GetItem(keyStr(kTradeKey[i]))) return i;
    return -1;
}

// hasItem/getItem cache by pointer: always pass these static keys, never a stack buffer.
const char* const kInstKey[8] = {"instrument0", "instrument1", "instrument2", "instrument3",
                                 "instrument4", "instrument5", "instrument6", "instrument7"};
const char* const kDKey[5] = {"dkey1", "dkey2", "dkey3", "dkey4", "dkey5"};

bool songKnown(int k) {
    GameManager* gm = Game1::GameManager;
    return gm && gm->OcarinaSongs && k < gm->OcarinaSongs->get_Length() && gm->OcarinaSongs->at(k) == 1;
}

// ---------------------------------------------------------------------------- drawing helpers

void circle(DrawCtx& d, int cx, int cy, int r, Color c) {
    for (int y = -r; y <= r; ++y) {
        int hw = static_cast<int>(std::floor(std::sqrt(static_cast<float>(r * r - y * y)) + 0.35f));
        d.fill(cx - hw, cy + y, 2 * hw + 1, 1, c);
    }
}

void ellipse(DrawCtx& d, int cx, int cy, int rx, int ry, Color c) {
    for (int y = -ry; y <= ry; ++y) {
        float t = 1.0f - static_cast<float>(y * y) / static_cast<float>(ry * ry);
        int hw = static_cast<int>(std::floor(rx * std::sqrt(std::max(0.0f, t)) + 0.35f));
        d.fill(cx - hw, cy + y, 2 * hw + 1, 1, c);
    }
}

void sprC(DrawCtx& d, DictAtlasEntry* e, int cx, int cy, bool got = true, int scale = 1) {
    if (!e) return;
    ps::atlasC(d, e, cx, cy, got ? Color(255, 255, 255, 255) : SHADOW, scale);
}

// One item (with its count / level) centred in a box.
void itemIn(DrawCtx& d, GameItemCollected* it, int x0, int y0, int x1, int y1, Color c = Color(255, 255, 255, 255)) {
    if (!it) return;
    d.begin();
    ItemDrawHelper::DrawItemWithInfo(d.sb, it, Point(0, 0), Rectangle(x0, y0, x1 - x0 + 1, y1 - y0 + 1), 1, c, false);
}

// 2 px dark focus ring around a cell.
void focusRing(DrawCtx& d, int x0, int y0, int x1, int y1) {
    rect(d, x0 - 2, y0 - 2, x1 + 2, y1 + 2, DARK);
    rect(d, x0 - 1, y0 - 1, x1 + 1, y1 + 1, DARK);
}

// START key cap: a small light box with the word in it.
int startCap(DrawCtx& d, int x, int cy) {
    PS_LIT(t, "START");
    int w = static_cast<int>(measure(str(t), false, kUiSmallPx).X) + 6;
    shape(d, x, cy - 6, x + w, cy + 6, 2, PAGE, DARK);
    say(d, str(t), x + 3, cy, DARK, -1, false, kUiSmallPx);
    return x + w + 4;
}

// Text in the dark strip: one or two lines, centred, never cut.
void stripText(DrawCtx& d, String* s, int key) {
    if (!s) return;
    NameLines& nl = nameLinesFor(s, key + g_langStamp * 65536, ST_X1 - ST_X0 - 10);
    int lines = (nl.l2.s && nl.l2.w > 0) ? 2 : 1;
    int cx = (ST_X0 + ST_X1) / 2;
    int ty = (PB_Y0 + PB_Y1) / 2 - lines * 6 - 1;
    d.textC(nl.l1, static_cast<float>(cx), static_cast<float>(ty), PAGE);
    if (lines == 2) d.textC(nl.l2, static_cast<float>(cx), static_cast<float>(ty + 12), PAGE);
}

// ---------------------------------------------------------------------------- frame

struct PageDef { Tab tab; const char* name; const char* icon; };
const PageDef kPages[3] = {{Tab::Inventory, "道具", "sword1"}, {Tab::Journey, "旅程", "instrument0"}, {Tab::Map, "地图", "dmap"}};

int pageIndex(Tab t) { return t == Tab::Journey ? 1 : t == Tab::Map ? 2 : 0; }

void changePage(int dir) {
    int i = (pageIndex(g_tab) + dir + 3) % 3;
    setTab(kPages[i].tab, false, true);
    g_armedHand = -1;
    sfxClick();
}

void pageButton(DrawCtx& d, int side, const PageDef& p, bool selectHint) {
    int x0 = side == 0 ? PBL_X0 : PBR_X0, x1 = side == 0 ? PBL_X1 : PBR_X1, y0 = PB_Y0, y1 = PB_Y1;
    shape(d, x0, y0, x1, y1, 4, ROW, DARK, &ROW_HI);
    d.fill(x0 + 2, y1 - 3, x1 - x0 - 3, 3, EDGE);
    int ix0 = side == 0 ? x0 + 12 : x0 + 2, ix1 = side == 0 ? x1 - 2 : x1 - 12;
    static Lit names[3] = {{nullptr, "道具", false}, {nullptr, "旅程", false}, {nullptr, "地图", false}};
    String* nm = str(names[pageIndex(p.tab)]);
    DictAtlasEntry* ic = spr(p.icon);
    int iw = ic ? ic->SourceRectangle.Width : 0;
    float w = iw + 4 + measure(nm, false).X;
    int x = static_cast<int>((ix0 + ix1) / 2.0f - w / 2);
    int cy = selectHint ? 210 : 215;
    if (ic) d.atlas(ic, x, cy - ic->SourceRectangle.Height / 2);
    say(d, nm, x + iw + 4, cy, TXT);
    if (selectHint) {
        PS_LIT(sel, "SELECT");
        say(d, str(sel), (ix0 + ix1) / 2.0f, 225, DEEP, 0, false, kUiSmallPx);
    }
    int ay = (y0 + y1) / 2 - 1;
    for (int k = 0; k < 5; ++k) {
        int ax = side == 0 ? x0 + 7 + k : x1 - 7 - k;
        d.fill(ax, ay - k, 1, 2 * k + 1, TXT);
    }
    regBtn(side == 0 ? ID_PAGE_PREV : ID_PAGE_NEXT, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
}

void frame(DrawCtx& d) {
    d.fill(0, 0, SCREEN_W, SCREEN_H, BG_IN);
    ps::parchment(d, FR_X0, FR_Y0, FR_X1, FR_Y1);
    int pi = pageIndex(g_tab);
    static Lit titles[3] = {{nullptr, "道具", false}, {nullptr, "旅程", false}, {nullptr, "地图", false}};
    String* t = str(titles[pi]);
    int w = static_cast<int>(measure(t, true).X) + 30;
    shape(d, 4, 3, 4 + w, 25, 3, ROW, DARK, &ROW_HI);
    if (DictAtlasEntry* ic = spr(kPages[pi].icon)) d.atlas(ic, 9, 14 - ic->SourceRectangle.Height / 2);
    say(d, t, 25, 14, TXT, -1, true);
    pageButton(d, 0, kPages[(pi + 2) % 3], false);
    pageButton(d, 1, kPages[(pi + 1) % 3], true);
    shape(d, ST_X0, PB_Y0, ST_X1, PB_Y1, 3, DEEP, DARK, &EDGE);
}

// Where Link is: dungeon level name, or the overworld room.
String* placeNow(int& key) {
    GameManager* gm = Game1::GameManager;
    Map* map = currentMap();
    key = 0;
    if (map && map->IsDungeon) {
        static const char* const kLoc[] = {"one", "two", "three", "four", "five", "six", "seven", "eight"};
        int lvl = 0;
        if (map->LocationName) { std::string loc = map->LocationName->utf8(); for (int i = 0; i < 8; ++i) if (loc == kLoc[i]) lvl = i + 1; }
        if (lvl) {
            static Fmt f;
            char k[16];
            std::snprintf(k, sizeof k, "map_level_%d", lvl);
            key = 1000 + lvl;
            if (!fvalid(f, key)) fset(f, key, uiCnStr(k));
            return f.s;
        }
    }
    if (gm && gm->PlayerMapPosition.HasValue) {
        Point p = gm->PlayerMapPosition.Value;
        if (p.X >= 0 && p.Y >= 0 && p.X < 16 && p.Y < 16) {
            static Fmt f;
            key = 2000 + p.Y * 16 + p.X;
            if (!fvalid(f, key)) fset(f, key, placeString(p.X, p.Y));
            return f.s;
        }
    }
    return nullptr;
}

// What the strip says; paused pages show START Resume (and the strip resumes when tapped).
void drawStripContent(DrawCtx& d, String* s, int key) {
    if (g_invFocus) {
        PS_LIT(res, "继续游戏");
        float w = measure(str(res), false).X;
        PS_LIT(t, "START");
        float cw = measure(str(t), false, kUiSmallPx).X + 10;
        int x = static_cast<int>((ST_X0 + ST_X1) / 2.0f - (cw + w) / 2);
        int nx = startCap(d, x, 216);
        say(d, str(res), nx, 216, PAGE);
        regBtn(ID_STRIP, ST_X0, PB_Y0, ST_X1 - ST_X0 + 1, PB_Y1 - PB_Y0 + 1);
        return;
    }
    if (!s) s = placeNow(key);
    stripText(d, s, key);
}

// ---------------------------------------------------------------------------- Items

struct Cell { int x, y; };
// Button diamond: A B X Y L R (Equipment slots 0..5), 36 px cells.
const Cell kHand[6] = {{62, 110}, {37, 148}, {37, 72}, {12, 110}, {12, 34}, {62, 34}};
const char kHandGlyph[6] = {'A', 'B', 'X', 'Y', 'L', 'R'};
constexpr int HAND_SZ = 36;
// Bag: 3 x 2 cells of 44 px (the HD has six bag slots).
constexpr int BAG_SZ = 44, BAG_X = 120, BAG_Y = 55, BAG_DX = 62, BAG_DY = 64;
Cell bagCell(int i) { return {BAG_X + (i % 3) * BAG_DX, BAG_Y + (i / 3) * BAG_DY}; }

int dragHover() {   // hand slot under the finger while dragging, else -1
    if (g_dragKind == 0 || !g_dragMoved) return -1;
    return handFromBtn(hitTest(g_btnsLast, g_touchX, g_touchY));
}

void drawItems(DrawCtx& d) {
    GameManager* gm = Game1::GameManager;
    InventoryOverlay* inv = inventory();
    if (!gm || !gm->Equipment) return;
    int hover = dragHover();
    bool recent = g_frame - L.focusFrame < 180;
    for (int h = 0; h < Values::HandItemSlots && h < 6; ++h) {
        Cell c = kHand[h];
        int x1 = c.x + HAND_SZ - 1, y1 = c.y + HAND_SZ - 1;
        bool lit = recent && L.focusHand == h;
        inset(d, c.x, c.y, x1, y1, lit);
        GameItemCollected* it = gm->Equipment->at(h);
        bool source = g_dragKind == 2 && g_dragMoved && g_dragIndex == h;
        itemIn(d, it, c.x + 3, c.y + 7, x1 - 1, y1 - 2, source ? SHADOW : Color(255, 255, 255, 255));
        seal(d, kHandGlyph[h], c.x + 2, c.y + 7);
        if (hover == h) { focusRing(d, c.x, c.y, x1, y1); rect(d, c.x - 4, c.y - 4, x1 + 4, y1 + 4, DEEP); }
        else if (lit) focusRing(d, c.x, c.y, x1, y1);
        regBtn(BTN_INV_HAND + h, c.x, c.y, HAND_SZ, HAND_SZ);
    }
    int n = std::min(6, bagCount(gm));
    int selBag = inv ? inv->_selectedItemSlot : -1;
    for (int i = 0; i < n; ++i) {
        Cell c = bagCell(i);
        int x1 = c.x + BAG_SZ - 1, y1 = c.y + BAG_SZ - 1;
        bool focus = (g_invFocus && g_tab == Tab::Inventory && i == selBag) || (recent && L.focusBag == i);
        inset(d, c.x, c.y, x1, y1, focus);
        GameItemCollected* it = gm->Equipment->at(i + Values::HandItemSlots);
        bool source = g_dragKind == 1 && g_dragMoved && g_dragIndex == i;
        itemIn(d, it, c.x + 2, c.y + 2, x1 - 2, y1 - 2, source ? SHADOW : Color(255, 255, 255, 255));
        if (focus) focusRing(d, c.x, c.y, x1, y1);
        regBtn(BTN_INV_ITEM + i, c.x, c.y, BAG_SZ, BAG_SZ);
    }

    // Strip: drag hint, focused item, or the place.
    if (g_dragKind != 0 && g_dragMoved && !g_invFocus) {
        static Fmt fDrop;
        int slot = g_dragKind == 1 ? g_dragIndex + Values::HandItemSlots : g_dragIndex;
        if (hover >= 0) {
            GameItemCollected* there = gm->Equipment->at(hover);
            const char* tn = (there && there->Name && hover != slot) ? itemName(there->Name->utf8()) : nullptr;
            int key = 5000 + hover * 64 + (tn ? 1 : 0) + slot * 2;
            if (!fvalid(fDrop, key)) {
                char b[96];
                if (tn) std::snprintf(b, sizeof b, "换下%s", tn);
                else std::snprintf(b, sizeof b, "松开装备");
                fset(fDrop, key, managed(b));
            }
            // Seal of the target button, then the sentence.
            float w = measure(fDrop.s, false, kUiSmallPx).X + 14;
            int x = static_cast<int>((ST_X0 + ST_X1) / 2.0f - w / 2);
            seal(d, kHandGlyph[hover], x, 216, ps::WHITE);
            say(d, fDrop.s, x + 14, 216, PAGE, -1, false, kUiSmallPx);
        } else {
            PS_LIT(t, "拖到按键上装备");
            say(d, str(t), (ST_X0 + ST_X1) / 2.0f, 216, PAGE, 0);
        }
        return;
    }
    String* s = nullptr;
    int key = 0;
    if (recent && (L.focusBag >= 0 || L.focusHand >= 0)) {
        GameItemCollected* it = L.focusBag >= 0 ? gm->Equipment->at(L.focusBag + Values::HandItemSlots) : gm->Equipment->at(L.focusHand);
        static Fmt fItem;
        if (it && it->Name) {
            key = 3000 + reinterpret_cast<intptr_t>(it->Name) % 997;
            if (!fvalid(fItem, key)) {
                const char* nm = itemName(it->Name->utf8());
                fset(fItem, key, nm ? managed(nm) : it->Name);
            }
            s = fItem.s;
        } else {
            PS_LIT(empty, "空槽");
            s = str(empty);
            key = 2999;
        }
    }
    drawStripContent(d, s, key);
}

// Item following the finger: 2x, 22 px above it, with a 1 px DEEP shadow.
void drawGhost(DrawCtx& d) {
    GameManager* gm = Game1::GameManager;
    if (g_dragKind == 0 || !g_dragMoved || !gm || !gm->Equipment || !gm->ItemManager) return;
    int slot = g_dragKind == 1 ? g_dragIndex + Values::HandItemSlots : g_dragIndex;
    if (slot < 0 || slot >= gm->Equipment->get_Length()) return;
    GameItemCollected* it = gm->Equipment->at(slot);
    if (!it || !it->Name) return;
    auto* item = gm->ItemManager->get_Item(it->Name);
    if (!item || !item->SourceRectangle.HasValue) return;
    Rectangle sr = item->SourceRectangle.Value;
    int x = g_touchX - sr.Width, y = g_touchY - 22 - sr.Height * 2;
    d.begin();
    ItemDrawHelper::DrawItem(d.sb, item, Vector2(static_cast<float>(x + 1), static_cast<float>(y + 1)), DEEP, 2, false);
    ItemDrawHelper::DrawItem(d.sb, item, Vector2(static_cast<float>(x), static_cast<float>(y)), Color(255, 255, 255, 255), 2, false);
}

// ---------------------------------------------------------------------------- Journey

// Focus order: heart, shell, leaves, songs, 8 instruments (clockwise from the top), keys, 3 key items.
enum JThing { J_HEART = 0, J_SHELL, J_LEAVES, J_SONGS, J_INST0, J_KEYS = J_INST0 + 8, J_MEDICINE, J_TRADE, J_FLIPPERS, J_COUNT };

constexpr int RING_CX = 236, RING_CY = 92, RING_R = 44;

void jName(int k, Fmt& f) {
    GameManager* gm = Game1::GameManager;
    int key = k * 1000;
    char b[96] = "";
    if (k == J_HEART) { int n = itemCount("heartMeter"); key += n; std::snprintf(b, sizeof b, "心之碎片 %d/4", n); }
    else if (k == J_SHELL) { int n = itemCount("shell"); key += n; std::snprintf(b, sizeof b, "秘密贝壳 %d", n); }
    else if (k == J_LEAVES) { int n = itemCount("goldLeaf"); key += n; std::snprintf(b, sizeof b, "黄金叶子 %d/5", n); }
    else if (k == J_SONGS) {
        int n = 0; for (int s = 0; s < 3; ++s) if (songKnown(s)) ++n;
        key += n; std::snprintf(b, sizeof b, "曲目 %d/3", n);
    } else if (k >= J_INST0 && k < J_INST0 + 8) {
        bool got = hasItem(gm, kInstKey[k - J_INST0]);
        key += got;
        std::snprintf(b, sizeof b, "%s", got ? kInstrument[k - J_INST0] : "尚未获得");
    } else if (k == J_KEYS) {
        int n = 0; for (int i = 0; i < 5; ++i) if (hasItem(gm, kDKey[i])) ++n;
        key += n; std::snprintf(b, sizeof b, "迷宫钥匙 %d/5", n);
    } else if (k == J_MEDICINE) { bool g = hasItem(gm, "potion"); key += g; std::snprintf(b, sizeof b, "%s", g ? itemName("potion") : "尚未获得"); }
    else if (k == J_TRADE) {
        int t = tradeIndex();
        bool uncensored = t == 11 && GameSettings::Uncensored;
        key += t + 1 + (uncensored ? 16 : 0);
        std::snprintf(b, sizeof b, "%s", t < 0 ? "尚未获得" : uncensored ? "粉色胸罩" : kTrade[t]);
    }
    else if (k == J_FLIPPERS) { bool g = hasItem(gm, "flippers"); key += g; std::snprintf(b, sizeof b, "%s", g ? itemName("flippers") : "尚未获得"); }
    if (!fvalid(f, key)) fset(f, key, managed(b));
}

void jBox(int k, int& x0, int& y0, int& x1, int& y1) {
    if (k == J_HEART) { x0 = 16; y0 = 32; x1 = 71; y1 = 89; return; }
    if (k == J_SHELL) { x0 = 16; y0 = 94; x1 = 71; y1 = 151; return; }
    if (k == J_LEAVES) { x0 = 76; y0 = 32; x1 = 109; y1 = 151; return; }
    if (k == J_SONGS) { x0 = 114; y0 = 32; x1 = 155; y1 = 151; return; }
    if (k >= J_INST0 && k < J_INST0 + 8) {
        float a = -3.14159265f / 2 + (k - J_INST0) * 3.14159265f / 4;
        int cx = static_cast<int>(std::lround(RING_CX + RING_R * std::cos(a))), cy = static_cast<int>(std::lround(RING_CY + RING_R * std::sin(a)));
        x0 = cx - 16; y0 = cy - 16; x1 = cx + 15; y1 = cy + 15; return;
    }
    if (k == J_KEYS) { x0 = 16; y0 = 157; x1 = 153; y1 = 188; return; }
    int i = k - J_MEDICINE;
    x0 = 160 + i * 49; y0 = 157; x1 = x0 + 44; y1 = 188;
}

void drawJourney(DrawCtx& d) {
    GameManager* gm = Game1::GameManager;
    InventoryOverlay* inv = inventory();
    bool showFocus = g_invFocus || g_frame - L.jFocusFrame < 180;
    auto focused = [&](int k) { return showFocus && L.jFocus == k; };
    int x0, y0, x1, y1;
    static Fmt fHeart, fShell;
    // Heart pieces + shells (tall cells), golden leaves column, songs column.
    jBox(J_HEART, x0, y0, x1, y1);
    inset(d, x0, y0, x1, y1, focused(J_HEART));
    if (inv) {
        Rectangle hr = inv->_heartPiecesRectangle;
        d.begin();
        inv->DrawHeartContainer(d.sb, Point((x0 + x1) / 2 - hr.Width / 2, y0 + 20 - hr.Height / 2));
    }
    int hp = itemCount("heartMeter");
    say(d, fstr(fHeart, hp, "%d/4", hp), (x0 + x1) / 2.0f, y1 - 9, TXT, 0);
    if (focused(J_HEART)) focusRing(d, x0, y0, x1, y1);
    regBtn(ID_JOUR + J_HEART, x0, y0, x1 - x0 + 1, y1 - y0 + 1);

    jBox(J_SHELL, x0, y0, x1, y1);
    inset(d, x0, y0, x1, y1, focused(J_SHELL));
    int sh = itemCount("shell");
    sprC(d, spr("shell"), (x0 + x1) / 2, y0 + 20, sh > 0);
    say(d, fstr(fShell, sh, "%d", sh), (x0 + x1) / 2.0f, y1 - 9, TXT, 0);
    if (focused(J_SHELL)) focusRing(d, x0, y0, x1, y1);
    regBtn(ID_JOUR + J_SHELL, x0, y0, x1 - x0 + 1, y1 - y0 + 1);

    jBox(J_LEAVES, x0, y0, x1, y1);
    inset(d, x0, y0, x1, y1, focused(J_LEAVES));
    int leaves = itemCount("goldLeaf");
    for (int k = 0; k < 5; ++k) sprC(d, spr("goldLeaf"), (x0 + x1) / 2, y0 + 12 + k * 23, k < leaves);
    if (focused(J_LEAVES)) focusRing(d, x0, y0, x1, y1);
    regBtn(ID_JOUR + J_LEAVES, x0, y0, x1 - x0 + 1, y1 - y0 + 1);

    jBox(J_SONGS, x0, y0, x1, y1);
    inset(d, x0, y0, x1, y1, focused(J_SONGS));
    static const char* const songSpr[3] = {"ocarina1", "ocarina2", "ocarina3"};
    for (int k = 0; k < 3; ++k) sprC(d, spr(songSpr[k]), (x0 + x1) / 2, y0 + 20 + k * 39, songKnown(k));
    if (focused(J_SONGS)) focusRing(d, x0, y0, x1, y1);
    regBtn(ID_JOUR + J_SONGS, x0, y0, x1 - x0 + 1, y1 - y0 + 1);

    // Instruments around the Wind Fish's egg.
    circle(d, RING_CX, RING_CY, RING_R + 17, ORN);
    circle(d, RING_CX, RING_CY, RING_R + 16, ROW);
    ellipse(d, RING_CX, RING_CY, 14, 18, DARK);
    ellipse(d, RING_CX, RING_CY, 13, 17, EGG);
    d.fill(RING_CX + 3, RING_CY + 4, 3, 3, EGG_S);
    d.fill(RING_CX - 6, RING_CY - 7, 2, 2, EGG_S);
    d.fill(RING_CX + 6, RING_CY - 2, 2, 2, EGG_S);
    for (int k = 0; k < 8; ++k) {
        jBox(J_INST0 + k, x0, y0, x1, y1);
        int cx = x0 + 16, cy = y0 + 16;
        bool got = hasItem(gm, kInstKey[k]);
        if (focused(J_INST0 + k)) { circle(d, cx, cy, 17, DARK); circle(d, cx, cy, 14, SEL); }
        else { circle(d, cx, cy, 15, got ? EDGE : ORN); circle(d, cx, cy, 14, ROW); }
        sprC(d, spr(kInstKey[k]), cx, cy, got);
        regBtn(ID_JOUR + J_INST0 + k, x0, y0, 32, 32);
    }

    // Key ring: dungeon keys, then medicine / trade item / flippers.
    jBox(J_KEYS, x0, y0, x1, y1);
    inset(d, x0, y0, x1, y1, focused(J_KEYS));
    for (int k = 0; k < 5; ++k) sprC(d, spr(kDKey[k]), x0 + 14 + k * 27, (y0 + y1) / 2, hasItem(gm, kDKey[k]));
    if (focused(J_KEYS)) focusRing(d, x0, y0, x1, y1);
    regBtn(ID_JOUR + J_KEYS, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
    int trade = tradeIndex();
    for (int i = 0; i < 3; ++i) {
        int k = J_MEDICINE + i;
        jBox(k, x0, y0, x1, y1);
        inset(d, x0, y0, x1, y1, focused(k));
        int cx = (x0 + x1) / 2, cy = (y0 + y1) / 2;
        if (i == 0) sprC(d, spr("potion"), cx, cy, hasItem(gm, "potion"));
        else if (i == 1) sprC(d, spr(trade >= 0 ? kTradeKey[trade] : "trade0"), cx, cy, trade >= 0);
        else sprC(d, spr("flippers"), cx, cy, hasItem(gm, "flippers"));
        if (focused(k)) focusRing(d, x0, y0, x1, y1);
        regBtn(ID_JOUR + k, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
    }

    static Fmt fName;
    if (g_frame - L.jFocusFrame < 180 && !g_invFocus) { jName(L.jFocus, fName); drawStripContent(d, fName.s, 9000 + fName.key); }
    else drawStripContent(d, nullptr, 0);
}

void journeyNav(uint32_t dirs) {
    int n = J_COUNT;
    int f = L.jFocus;
    if (dirs & (PAD_RIGHT | STICK_RIGHT | PAD_DOWN | STICK_DOWN)) f = (f + 1) % n;
    if (dirs & (PAD_LEFT | STICK_LEFT | PAD_UP | STICK_UP)) f = (f + n - 1) % n;
    if (f != L.jFocus) { L.jFocus = f; sfxSelect(); }
}

// ---------------------------------------------------------------------------- Map

constexpr int WIN_X0 = 14, WIN_Y0 = 30, WIN_X1 = 305, WIN_Y1 = 186;   // map window (island)
constexpr int ZP = 34;                                                 // zoom plate

int playerFloor() {
    Map* map = currentMap();
    if (!map || !map->LocationFullName) return 0;
    for (int f = 0; f < g_dun.count; ++f) if (String::op_Equality(map->LocationFullName, g_dun.keys[f])) return f;
    return 0;
}

bool floorBounds(int f, int& x0, int& y0, int& x1, int& y1) {
    GameManager* gm = Game1::GameManager;
    GameManager_MiniMap* mm = nullptr;
    if (!gm || f < 0 || f >= g_dun.count || !gm->DungeonMaps->TryGetValue(g_dun.keys[f], mm) || !mm || !mm->Tiles) return false;
    x0 = mm->OffsetX; y0 = mm->OffsetY;
    x1 = x0 + mm->Tiles->GetLength(0) * 8; y1 = y0 + mm->Tiles->GetLength(1) * 8;
    return true;
}

void magnifier(DrawCtx& d, int cx, int cy, bool minus) {
    circle(d, cx - 2, cy - 2, 7, TXT);
    circle(d, cx - 2, cy - 2, 5, SEL);
    d.fill(cx - 5, cy - 3, 7, 2, TXT);
    if (!minus) d.fill(cx - 3, cy - 5, 2, 7, TXT);
    for (int k = 0; k < 5; ++k) d.fill(cx + 3 + k, cy + 3 + k, 3, 2, TXT);
}

void drawIsland(DrawCtx& d, int wx0, int wy0, int wx1, int wy1, bool fromDungeon) {
    shape(d, wx0, wy0, wx1, wy1, 2, SEA_D, DARK);
    MAP_VX = wx0 + 1; MAP_VY = wy0 + 1; MAP_VW = wx1 - wx0 - 1; MAP_VH = wy1 - wy0 - 1;
    g_mapZoom = std::clamp(g_mapZoom, 1, 2);
    int ox, oy, z;
    overworldOrigin(ox, oy, z);
    d.clip(MAP_VX, MAP_VY, MAP_VW, MAP_VH);
    drawOverworldMap(d, ox, oy, z, g_selX >= 0);
    d.unclip();
    regBtn(BTN_MAP_VIEW, MAP_VX, MAP_VY, MAP_VW, MAP_VH);
    int px0 = wx1 - 4 - ZP + 1, py0 = wy1 - 4 - ZP + 1;
    if (fromDungeon) {
        // Back to the dungeon map, where the zoom plate would be.
        int key = 0;
        String* nm = placeNow(key);
        static Fmt fBack;
        if (!fvalid(fBack, key) && nm) {
            // "Level 1--\nTail Cave": keep the dungeon's own name.
            std::string t = normalizeUiBreaks(nm->utf8());
            size_t at = t.find('\n');
            if (at != std::string::npos) t = t.substr(at + 1);
            t = trimSpaces(t);
            std::replace(t.begin(), t.end(), '\n', ' ');
            fset(fBack, key, fitUiLine(managed(t.c_str())->s, 176));
        }
        PS_LIT(dun, "迷宫");
        String* lab = fBack.s ? fBack.s : str(dun);
        int w = std::min(200, static_cast<int>(measure(lab, false).X) + 24);
        int bx0 = wx1 - 4 - w;
        shape(d, bx0, py0, wx1 - 4, wy1 - 4, 3, SEL, DARK, &SEL_HI);
        d.fill(bx0 + 2, wy1 - 6, w - 3, 2, EDGE);
        int cy = (py0 + wy1 - 4) / 2;
        for (int k = 0; k < 4; ++k) d.fill(bx0 + 7 + k, cy - k, 1, 2 * k + 1, TXT);
        say(d, lab, bx0 + 15, cy, TXT);
        regBtn(BTN_MAP_TOGGLE, bx0, py0, w + 1, ZP);
        return;
    }
    // Teleport (HD "Map Teleport" setting) to the tapped region, when the HD allows it there.
    if (g_selX >= 0 && teleportAvailable()) {
        PS_LNG(tele, "overlay_teleport", "传送");
        String* t = str(tele);
        int w = static_cast<int>(measure(t, false).X) + 14 + 12;
        int tx1 = wx1 - 4, tx0 = tx1 - w, ty0 = wy0 + 4, ty1 = ty0 + 31;
        shape(d, tx0, ty0, tx1, ty1, 3, SEL, DARK, &SEL_HI);
        d.fill(tx0 + 2, ty1 - 2, w - 3, 2, EDGE);
        int cy = (ty0 + ty1) / 2 - 1;
        seal(d, 'X', tx0 + 6, cy);
        say(d, t, tx0 + 20, cy, TXT);
        regBtn(BTN_TELEPORT, tx0, ty0, w + 1, 32);
    }
    shape(d, px0, py0, px0 + ZP - 1, py0 + ZP - 1, 3, SEL, DARK, &SEL_HI);
    d.fill(px0 + 2, py0 + ZP - 3, ZP - 3, 2, EDGE);
    magnifier(d, px0 + 16, py0 + 15, g_mapZoom > 1);
    if (g_invFocus) seal(d, 'Y', px0 + ZP - 13, py0 + ZP - 9);
    regBtn(BTN_ZOOM_IN, px0, py0, ZP, ZP);
}

void drawDungeon(DrawCtx& d) {
    GameManager* gm = Game1::GameManager;
    Map* map = currentMap();
    refreshDungeonKeys(map);
    int cur = playerFloor();
    if (L.dunFloor < 0 || L.dunFloor >= g_dun.count) L.dunFloor = cur;
    // Floor column (up to 3 visible; it scrolls with the chosen floor).
    inset(d, 14, 30, 99, 146);
    int n = g_dun.count;
    int first = std::clamp(L.dunFloor - 1, 0, std::max(0, n - 3));
    static Fmt fFloor[8];
    for (int i = 0; i < std::min(3, n); ++i) {
        int f = first + i;
        int y1 = 141 - i * 36, y0 = y1 - 33;
        bool on = f == L.dunFloor;
        shape(d, 40, y0, 73, y1, 3, on ? SEL : ROW, on ? DARK : EDGE, on ? &SEL_HI : &ROW_HI);
        if (on) rect(d, 41, y0 + 1, 72, y1 - 1, DARK);
        say(d, fstr(fFloor[f], f, "%dF", f + 1), 57, (y0 + y1) / 2.0f, TXT, 0, true);
        if (f == cur && MapManager::ObjLink) {
            // Link's head: the HD dungeon marker, indented 4 px from the column edge.
            OverlayManager* o = overlay();
            if (o && o->_dungeonOverlay && o->_dungeonOverlay->_animationPlayer && (g_frame / 20) % 4 != 3) {
                d.begin();
                o->_dungeonOverlay->_animationPlayer->Draw(d.sb, Vector2(22.0f, (y0 + y1) / 2.0f - 3), Color(255, 255, 255, 255));
            }
        }
        regBtn(ID_FLOOR + f, 40, y0, 34, 34);
    }
    // Dungeon items: map (opens the island), compass, stone beak, nightmare key.
    inset(d, 14, 151, 99, 186);
    shape(d, 16, 153, 48, 184, 3, SEL, DARK, &SEL_HI);
    d.fill(18, 182, 29, 2, EDGE);
    sprC(d, spr("dmap"), 32, 168, hasItem(gm, "dmap"));
    regBtn(ID_DUN_MAP, 16, 153, 33, 32);
    sprC(d, spr("compass"), 61, 168, hasItem(gm, "compass"));
    sprC(d, spr("stonebeak"), 76, 168, hasItem(gm, "stonebeak"));
    sprC(d, spr("nightmarekey"), 91, 168, hasItem(gm, "nightmarekey"));
    // Map window: the chosen floor.
    int wx0 = 104, wy0 = 30, wx1 = 305, wy1 = 186;
    shape(d, wx0, wy0, wx1, wy1, 2, SEA_D, DARK);
    int bx0, by0, bx1, by1;
    if (floorBounds(L.dunFloor, bx0, by0, bx1, by1)) {
        int vw = wx1 - wx0 - 3, vh = wy1 - wy0 - 3;
        int z = ((bx1 - bx0) * 2 <= vw && (by1 - by0) * 2 <= vh) ? 2 : 1;
        int ox = wx0 + 2 + (vw - (bx1 - bx0) * z) / 2 - bx0 * z;
        int oy = wy0 + 2 + (vh - (by1 - by0) * z) / 2 - by0 * z;
        d.clip(wx0 + 1, wy0 + 1, wx1 - wx0 - 1, wy1 - wy0 - 1);
        drawDungeonMap(d, ox, oy, z, L.dunFloor);
        d.unclip();
    }
    int keys = itemCount("smallkey");
    if (keys > 0) {
        static Fmt fk;
        sprC(d, spr("smallkey"), wx1 - 30, wy0 + 12);
        say(d, fstr(fk, keys, "x%d", keys), wx1 - 22, wy0 + 12, PAGE);
    }
}

void drawMapPage(DrawCtx& d) {
    Map* map = currentMap();
    bool dungeon = map && map->IsDungeon;
    if (!dungeon) g_mapIsland = false;
    if (dungeon && !g_mapIsland) drawDungeon(d);
    else drawIsland(d, WIN_X0, WIN_Y0, WIN_X1, WIN_Y1, dungeon);
    // Strip: the tapped region for 3 s, else where Link is.
    bool island = !dungeon || g_mapIsland;
    if (island && g_selX >= 0 && roomDiscovered(g_selX, g_selY)) {
        static Fmt f;
        int key = 4000 + g_selY * 16 + g_selX;
        if (!fvalid(f, key)) fset(f, key, placeString(g_selX, g_selY));
        drawStripContent(d, f.s, key);
    } else {
        drawStripContent(d, nullptr, 0);
    }
}

// ---------------------------------------------------------------------------- pause list

constexpr int PL_ROWS = 4;
int rowY(int i) { return 14 + i * 38 + (i == 3 ? 10 : 0); }

void openPause() {
    setPaused(true);
    if (!g_pausedByUs) { sfxBump(); return; }
    L.pauseList = true;
    L.pauseFocus = 0;
    L.quitHold = 0;
    g_invFocus = false;
    playSfx("D360-17-11");
}

void closePause() {
    L.pauseList = false;
    L.quitHold = 0;
    resumeGame();
}

void focusCurrentPage() {
    L.pauseList = false;
    L.quitHold = 0;
    focusPaused(g_tab);
}

void quitIcon(DrawCtx& d, int x, int cy, Color c) {   // door with an arrow
    rect(d, x, cy - 7, x + 8, cy + 7, c);
    d.fill(x + 1, cy - 6, 2, 13, c);
    d.fill(x + 6, cy - 1, 8, 2, c);
    for (int k = 0; k < 3; ++k) d.fill(x + 13 - k, cy - k, 1, 2 * k + 2, c);
}

void saveIcon(DrawCtx& d, int x, int cy, Color c, bool quit) {   // floppy, + door for Save & Quit
    shape(d, x, cy - 6, x + 11, cy + 6, 2, c, c);
    d.fill(x + 3, cy - 6, 6, 4, PAGE);
    d.fill(x + 2, cy + 1, 8, 4, PAGE);
    if (quit) { d.fill(x + 13, cy - 1, 5, 2, c); for (int k = 0; k < 3; ++k) d.fill(x + 19 - k, cy - k, 1, 2 * k + 2, c); }
}

void pauseActivate(int i) {
    switch (i) {
        case 0: doSave(); L.pauseList = false; resumeGame(); break;
        case 1: L.pauseList = false; g_invFocus = true; setTab(Tab::Settings); break;
        case 2: doSave(); L.pauseList = false; doQuitToMenu(); break;
        case 3: sfxBump(); L.quitHintFrame = g_frame; break;   // needs the hold
    }
}

void quitNow() {
    L.pauseList = false;
    L.quitHold = 0;
    doQuitToMenu();
}

int selectCap(DrawCtx& d, int x, int cy) {
    PS_LIT(t, "SELECT");
    int w = static_cast<int>(measure(str(t), false, kUiSmallPx).X) + 6;
    shape(d, x, cy - 6, x + w, cy + 6, 2, INK, INK);
    say(d, str(t), x + 3, cy, ps::WHITE, -1, false, kUiSmallPx);
    return x + w + 5;
}

void drawPause(DrawCtx& d) {
    d.fill(0, 0, SCREEN_W, SCREEN_H, BG_IN);
    ps::parchment(d, 4, 4, SCREEN_W - 5, SCREEN_H - 5);
    ps::ensureSprites();
    PS_LNG(lSave, "game_menu_save_continue", "保存并继续");
    PS_LNG(lSet, "game_menu_settings", "设置");
    PS_LIT(lSaveQuit, "保存并退出");
    PS_LIT(lQuit, "不保存并退出");
    PS_LIT(lHold, "继续按住以退出");
    PS_LIT(lHoldHint, "长按可不保存并退出");
    PS_LIT(lResume, "继续游戏");
    Lit* labels[PL_ROWS] = {&lSave, &lSet, &lSaveQuit, &lQuit};
    for (int i = 0; i < PL_ROWS; ++i) {
        int x0 = 28, x1 = 303, y0 = rowY(i), y1 = y0 + 31, cy = (y0 + y1) / 2;
        bool sel = i == L.pauseFocus;
        if (sel) shape(d, x0, y0, x1, y1, 3, SEL, DARK, &SEL_HI);
        else { shape(d, x0, y0, x1, y1, 3, ROW, ROW, &ROW_HI, &EDGE); d.fill(x0, cy - 2, 2, 5, PAGE); d.fill(x1 - 1, cy - 2, 2, 5, PAGE); }
        Color ic = i == 3 ? RED : DEEP;
        if (i == 3 && L.quitHold > 0) {
            int fx = x0 + 1 + (x1 - x0 - 2) * L.quitHold / 60;
            shape(d, x0, y0, fx, y1, 3, RED_FILL, RED);
        }
        if (i == 0 || i == 2) saveIcon(d, x0 + 17, cy, ic, i == 2);
        else if (i == 1 && Resources::SprIconOptions && Resources::SprIconOptions->tex) {
            Texture2D* gi = Resources::SprIconOptions;
            int gw = HdTexture::LogicalWidth(gi), gh = HdTexture::LogicalHeight(gi), sc = HdTexture::GetScale(gi);
            d.tex(gi, Rectangle(x0 + 24 - gw / 2, cy - gh / 2, gw, gh), Rectangle(0, 0, gw * sc, gh * sc), DEEP);
        } else if (i == 3) quitIcon(d, x0 + 17, cy, ic);
        String* lab = str(*labels[i]);
        if (i == 3 && L.quitHold > 0) lab = str(lHold);
        else if (i == 3 && g_frame - L.quitHintFrame < 120) lab = str(lHoldHint);
        say(d, lab, x0 + 42, cy, i == 3 ? ps::RED_TXT : TXT);
        if (sel) ps::drawFairy(d, 10, cy, false);
        regBtn(ID_PAUSE_ROW + i, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
    }
    ps::plate(d, ID_PAUSE_RESUME, 16, 198, 107, 229, 'B', str(lResume));

    // Right footer plate: SELECT focuses the active bottom-screen page (Items / Journey / Map).
    int pi = pageIndex(g_tab);
    static Lit pageNames[3] = {{nullptr, "道具", false}, {nullptr, "旅程", false}, {nullptr, "地图", false}};
    String* pnm = str(pageNames[pi]);
    DictAtlasEntry* pic = spr(kPages[pi].icon);
    int fx0 = 152, fx1 = 303, fy0 = 198, fy1 = 229, fcy = (fy0 + fy1) / 2 - 1;
    shape(d, fx0, fy0, fx1, fy1, 3, SEL, DARK, &SEL_HI);
    d.fill(fx0 + 2, fy1 - 2, fx1 - fx0 - 3, 2, EDGE);
    PS_LIT(tSel, "SELECT");
    float totalW = measure(str(tSel), false, kUiSmallPx).X + 6 + 5 + (pic ? pic->SourceRectangle.Width + 4 : 0) + measure(pnm, false).X;
    int sx = static_cast<int>((fx0 + fx1) / 2.0f - totalW / 2.0f);
    int nx = selectCap(d, sx, fcy);
    if (pic) { d.atlas(pic, nx, fcy - pic->SourceRectangle.Height / 2); nx += pic->SourceRectangle.Width + 4; }
    say(d, pnm, nx, fcy, TXT);
    regBtn(ID_PAUSE_FOCUS, fx0, fy0, fx1 - fx0 + 1, fy1 - fy0 + 1);
}

bool anyCheatOn() {
    return GameSettings::ChInvincibility || GameSettings::ChInfinRupees || GameSettings::ChInfinPowder ||
           GameSettings::ChInfinBombs || GameSettings::ChInfinArrows || GameSettings::ChNoClipping ||
           GameSettings::ChOneHitKills || GameSettings::ChGiveAllItems;
}

void drawPauseTopCard(DrawCtx& d) {
    GameManager* gm = Game1::GameManager;
    if (!gm) return;
    d.fill(0, 0, ps::TW, ps::TH, Color(0, 0, 0, 140));
    ps::parchment(d, 50, 40, 349, 199);
    PS_LIT(lPaused, "已暂停");
    ps::banner(d, str(lPaused), ps::TW / 2, 48);
    ps::meander(d, 70, 330, 74);

    // Link portrait in current cloak/shield.
    ps::ensureSprites();
    shape(d, 70, 86, 105, 121, 3, ROW, EDGE, &ROW_HI);
    if (ps::S.cardAnim) {
        static const char* names[6] = {"green", "blue", "red", "greens", "blues", "reds"};
        int c = std::clamp(static_cast<int>(gm->CloakType), 0, 2) + (hasItem(gm, "mirrorShield") ? 3 : 0);
        String* cloak = keyStr(names[c]);
        if (cloak != ps::S.cardCloak) { ps::S.cardAnim->Play_s(cloak); ps::S.cardCloak = cloak; }
        if (auto* fr = ps::S.cardAnim->get_CurrentFrame()) {
            int w = fr->SourceRectangle.Width, h = fr->SourceRectangle.Height;
            Vector2 off(static_cast<float>(ps::S.cardAnim->get_CurrentAnimation()->Offset.X + fr->Offset.X),
                        static_cast<float>(ps::S.cardAnim->get_CurrentAnimation()->Offset.Y + fr->Offset.Y));
            d.begin();
            ps::S.cardAnim->DrawBasic(d.sb, Vector2(std::floor(70 + 18 - w) - off.X * 2, 86 + 34 - h * 2 - off.Y * 2),
                                      Color(255, 255, 255, 255), 2.0f);
        }
    }

    // Hearts + counters.
    DictAtlasEntry* hSpr = ItemDrawHelper::SpriteHeart ? ItemDrawHelper::SpriteHeart : spr("ui heart");
    int maxH = static_cast<int>(gm->MaxHearts);
    int curH = static_cast<int>(gm->CurrentHealth);
    ps::hearts(d, hSpr, 116, 92, std::min(7, maxH), std::min(28, curH));
    if (maxH > 7) ps::hearts(d, hSpr, 116, 102, maxH - 7, std::max(0, curH - 28));

    static Fmt fRup, fShl, fInst;
    int rup = itemCount("ruby"), shl = itemCount("shell");
    int inst = 0; for (int k = 0; k < 8; ++k) if (hasItem(gm, kInstKey[k])) ++inst;
    ps::counter(d, ItemDrawHelper::SpriteRubee ? ItemDrawHelper::SpriteRubee : spr("ui ruby"), fstr(fRup, rup, "%d", rup), 204, 94);
    ps::counter(d, spr("shell"), fstr(fShl, shl, "%d", shl), 272, 94);
    if (DictAtlasEntry* ic = spr("instrument0")) d.atlas(ic, 204, 112 - ic->SourceRectangle.Height / 2);
    say(d, fstr(fInst, inst, "%d / 8", inst), 220, 112, TXT);

    ps::meander(d, 70, 330, 134);

    // Current place + optional CHEATS badge.
    int pk = 0;
    String* place = placeNow(pk);
    if (place) {
        std::string pt = normalizeUiBreaks(place->utf8());
        std::replace(pt.begin(), pt.end(), '\n', ' ');
        static Fmt fPlace;
        if (!fvalid(fPlace, pk)) fset(fPlace, pk, managed(trimSpaces(pt).c_str()));
        if (DictAtlasEntry* mp = spr("dmap")) d.atlas(mp, 70, 158 - mp->SourceRectangle.Height / 2);
        say(d, fPlace.s, 88, 158, TXT2);
    }
    if (anyCheatOn()) {
        PS_LIT(lCh, "作弊");
        int tw = static_cast<int>(measure(str(lCh), false).X) + 10;
        shape(d, 330 - tw, 151, 330, 165, 3, RED_FILL, RED);
        say(d, str(lCh), 330 - tw / 2.0f, 158, ps::RED_TXT, 0);
    }
    PS_LIT(lTip, "按 START 继续，或按 SELECT 操作下屏。");
    say(d, str(lTip), ps::TW / 2.0f, 181, TXT2, 0);
}

// Buttons while the pause list is open. Returns nothing; START is handled by the caller.
void pauseNav(uint32_t dirs, uint32_t padPressed, uint32_t pad) {
    if (dirs & (PAD_UP | STICK_UP)) { L.pauseFocus = (L.pauseFocus + PL_ROWS - 1) % PL_ROWS; L.quitHold = 0; sfxSelect(); }
    if (dirs & (PAD_DOWN | STICK_DOWN)) { L.pauseFocus = (L.pauseFocus + 1) % PL_ROWS; L.quitHold = 0; sfxSelect(); }
    if (L.pauseFocus == 3 && (pad & PAD_A) && !g_prevTouch) {
        if (++L.quitHold >= 60) { quitNow(); return; }
    } else if (!g_prevTouch) {
        L.quitHold = 0;
    }
    if (padPressed & PAD_A) { if (L.pauseFocus != 3) pauseActivate(L.pauseFocus); }
    else if (padPressed & PAD_B) closePause();
}

// ---------------------------------------------------------------------------- hooks for dual_screen.cpp

bool pauseOpen() { return L.pauseList; }
void focusBagTap(int bag) { L.focusBag = bag; L.focusHand = -1; L.focusFrame = g_frame; }
void focusHandTap(int hand) { L.focusHand = hand; L.focusBag = -1; L.focusFrame = g_frame; sfxSelect(); }
void journeyTap(int k) { if (k >= 0 && k < J_COUNT) { L.jFocus = k; L.jFocusFrame = g_frame; sfxSelect(); } }
void mapTapped() { L.selFrame = g_frame; }
void floorTap(int f) { if (f != L.dunFloor) { L.dunFloor = f; sfxSelect(); } }
void reopenPause() { L.pauseList = true; L.quitHold = 0; }
// Touch hold on the Quit row: true when the hold completed (the game is quitting).
bool quitHoldTick(bool inside) {
    if (!inside) { L.quitHold = 0; return false; }
    if (++L.quitHold >= 60) { quitNow(); return true; }
    return false;
}
void quitHoldEnd() { if (L.quitHold > 0 && L.quitHold < 60) L.quitHintFrame = g_frame; L.quitHold = 0; }

// ---------------------------------------------------------------------------- entry points

void drawPage(DrawCtx& d) {
    if (L.pauseList) { drawPause(d); return; }
    frame(d);
    switch (g_tab) {
        case Tab::Journey: drawJourney(d); break;
        case Tab::Map: drawMapPage(d); break;
        default: drawItems(d); break;
    }
    drawGhost(d);
}

// Per-frame bookkeeping (map selection timeout).
void tick() {
    if (g_tab == Tab::Map && !g_invFocus && g_selX >= 0 && g_frame - L.selFrame > 180) g_selX = g_selY = -1;
    if (!g_pausedByUs && L.pauseList) L.pauseList = false;   // the pause ended elsewhere
}

uint64_t sig() {
    uint64_t h = 1469598103934665603ull;
    auto add = [&](int64_t v) { h = (h ^ static_cast<uint64_t>(v)) * 1099511628211ull; };
    add(L.pauseList); add(L.pauseFocus); add(L.quitHold); add(g_frame - L.quitHintFrame < 120);
    add(L.focusBag); add(L.focusHand); add(g_frame - L.focusFrame < 180);
    add(L.jFocus); add(g_frame - L.jFocusFrame < 180); add(L.dunFloor);
    add(g_dragKind); add(g_dragMoved); add(g_dragMoved ? g_touchX * 4096 + g_touchY : 0);
    add(g_invFocus); add(static_cast<int>(g_tab));
    if (g_tab == Tab::Map) add((g_frame / 20) % 4 == 3);   // Link's head blink
    return h;
}

} // namespace la
