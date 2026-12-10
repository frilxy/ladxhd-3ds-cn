// [menus] Player Select, beta 0.9 design (docs/menu-spec.md §7, mockups v9 "select*").
//
// Included by dual_screen.cpp inside its anonymous namespace (it uses DrawCtx, Txt, the sfx and
// the test hooks). While the HD MainMenuPage is the current page and no page transition runs:
//   - the bottom screen is the file list (4 slots), Copy / Erase and Title;
//   - the top screen is the focused file's card, drawn over the HD page (dual::drawTop);
//   - the HD sees no buttons (psUpdate clears them), so the page never acts by itself.
// Erasing is a 1 s hold; the delete is deferred so it can be undone until the player leaves.

// ---------------------------------------------------------------------------- palette (v9)

namespace ps {

using ::ProjectZ::InGame::Pages::MainMenuPage;
using ::ProjectZ::InGame::SaveLoad::SaveStateManager;
using ::ProjectZ::InGame::SaveLoad::SaveStateManager_SaveState;

const Color PAGE  (238, 222, 188, 255);
const Color ROW   (222, 196, 158, 255);
const Color ROW_HI(232, 210, 174, 255);
const Color SEL   (248, 238, 214, 255);
const Color SEL_HI(255, 250, 236, 255);
const Color PAGE_HI(252, 244, 222, 255);
const Color ORN   (206, 176, 138, 255);
const Color EDGE  (176, 132, 100, 255);
const Color DEEP  (128, 84, 60, 255);
const Color DARK  (58, 34, 28, 255);
const Color TXT   (84, 44, 32, 255);
const Color TXT2  (108, 68, 46, 255);
const Color INK   (16, 16, 32, 255);
const Color WHITE (248, 248, 248, 255);
const Color BG_IN (40, 34, 32, 255);
const Color FRAME (184, 112, 56, 255);
const Color FRAME_HI(220, 150, 84, 255);
const Color KNOB  (232, 176, 72, 255);
const Color RED   (176, 56, 40, 255);
const Color RED_TXT(140, 36, 28, 255);
const Color RED_FILL(236, 170, 156, 255);
const Color BAND  (244, 230, 206, 255);

constexpr int NSLOTS = 4;
constexpr int HOLD_FRAMES = 60;           // 1 s
constexpr int COL_L = 16, COL_R = 303;

enum Id : int {
    ID_SLOT  = 800,   // + slot
    ID_COPY  = 810,
    ID_ERASE = 811,
    ID_TITLE = 812,   // also Done / Cancel in the sub-modes
    ID_UNDO  = 813,
};

enum class Sub : int { Browse, Erase, Copy };

struct State {
    bool active = false;          // our UI owns the MainMenuPage this frame
    bool wasActive = false;
    int focus = 0;
    Sub sub = Sub::Browse;
    int copyFrom = -1;
    int pending = -1;             // erased, not deleted yet (Undo)
    String* pendingName = nullptr;
    ::System::Object* pendingAnchor = nullptr;
    int holdSlot = -1;            // slot being held (touch or A)
    int holdFrames = 0;
    int holdHintFrame = -1000;
    bool holdByTouch = false;
    bool touchPrev = false;
    int touchId = -1;
    uint32_t swallow = 0;         // buttons kept from the HD until released
    Animator* stripAnim = nullptr;
    Animator* cardAnim = nullptr;
    String* cardCloak = nullptr;
    DictAtlasEntry* fairy = nullptr;
    bool rooted = false;
};
State S;

void root() {
    if (S.rooted) return;
    S.rooted = true;
    ::System::gc::addRoot(&S.pendingAnchor);
}

MainMenuPage* page() {
    auto* pm = Game1::UiPageManager;
    if (!pm) return nullptr;
    return dynamic_cast<MainMenuPage*>(pm->GetCurrentPage());
}

SaveStateManager_SaveState* save(int i) {
    auto* a = SaveStateManager::SaveStates;
    if (!a || i < 0 || i >= a->get_Length()) return nullptr;
    if (i == S.pending) return nullptr;
    return a->at(i);
}

// ---------------------------------------------------------------------------- pixel kit

// Stepped quarter-circle insets, as menu_mockups_v4.corner_mask.
const int* cornerMask(int r) {
    static const int m2[] = {1, 0}, m3[] = {1, 0, 0}, m4[] = {2, 1, 0, 0}, m5[] = {3, 1, 1, 0, 0};
    switch (r) { case 2: return m2; case 3: return m3; case 4: return m4; case 5: return m5; default: return nullptr; }
}

int insetAt(int r, int h, int y) {
    const int* m = cornerMask(r);
    if (!m || y < 0 || y >= h) return 9999;
    if (y < r) return m[y];
    if (y >= h - r) return m[h - 1 - y];
    return 0;
}

// Fill row spans [x0+l, x1-l] merging equal consecutive rows into one rectangle.
template <class F>
void spans(int x0, int y0, int x1, int y1, Color c, F inset, DrawCtx& d) {
    int h = y1 - y0 + 1;
    int runStart = 0, runL = inset(0);
    for (int y = 1; y <= h; ++y) {
        int l = y < h ? inset(y) : -1;
        if (l != runL) {
            if (runL < 9999) d.fill(x0 + runL, y0 + runStart, (x1 - x0 + 1) - 2 * runL, y - runStart, c);
            runStart = y;
            runL = l;
        }
    }
}

// shape(): stepped-corner box (inclusive coords), 1 px outline, optional highlight / shadow rows.
void shape(DrawCtx& d, int x0, int y0, int x1, int y1, int r, Color fill, Color outline,
           const Color* hl = nullptr, const Color* sh = nullptr) {
    int h = y1 - y0 + 1;
    spans(x0, y0, x1, y1, outline, [&](int y) { return insetAt(r, h, y); }, d);
    // 1 px erosion of the mask: a pixel stays if its 4 neighbours are inside.
    spans(x0, y0, x1, y1, fill, [&](int y) {
        if (y == 0 || y == h - 1) return 9999;
        return std::max({insetAt(r, h, y) + 1, insetAt(r, h, y - 1), insetAt(r, h, y + 1)});
    }, d);
    int m = std::max(2, r);
    if (hl) d.fill(x0 + m, y0 + 1, x1 - x0 + 1 - 2 * m, 1, *hl);
    if (sh) d.fill(x0 + m, y1 - 1, x1 - x0 + 1 - 2 * m, 1, *sh);
}

void rect(DrawCtx& d, int x0, int y0, int x1, int y1, Color c) {   // 1 px outline, square corners
    d.fill(x0, y0, x1 - x0 + 1, 1, c);
    d.fill(x0, y1, x1 - x0 + 1, 1, c);
    d.fill(x0, y0 + 1, 1, y1 - y0 - 1, c);
    d.fill(x1, y0 + 1, 1, y1 - y0 - 1, c);
}

void parchment(DrawCtx& d, int x0, int y0, int x1, int y1) {
    shape(d, x0, y0, x1, y1, 5, FRAME, DARK, &FRAME_HI, &DEEP);
    d.fill(x0 + 5, y0 + 2, x1 - x0 - 9, 1, FRAME_HI);
    shape(d, x0 + 3, y0 + 3, x1 - 3, y1 - 3, 3, PAGE, DEEP, &PAGE_HI, &EDGE);
}

void inset(DrawCtx& d, int x0, int y0, int x1, int y1, bool lit = false) {
    shape(d, x0, y0, x1, y1, 2, lit ? SEL : ROW, EDGE);
    Color c = lit ? ORN : EDGE;
    d.fill(x0 + 2, y0 + 1, x1 - x0 - 3, 1, c);
    d.fill(x0 + 1, y0 + 2, 1, y1 - y0 - 3, c);
    d.fill(x0 + 2, y1 - 1, x1 - x0 - 3, 1, PAGE_HI);
}

void diamond(DrawCtx& d, int cx, int cy, int r, Color fill, Color outline) {
    for (int dy = -r; dy <= r; ++dy) {
        int hw = r - std::abs(dy);
        d.fill(cx - hw, cy + dy, 2 * hw + 1, 1, outline);
        if (hw >= 1 && std::abs(dy) < r) d.fill(cx - hw + 1, cy + dy, 2 * hw - 1, 1, fill);
    }
}

void meander(DrawCtx& d, int x0, int x1, int y, Color c = ORN) {
    for (int x = x0; x <= x1 - 8; x += 8) {
        d.fill(x, y, 1, 7, c);
        d.fill(x, y, 7, 1, c);
        d.fill(x + 6, y, 1, 5, c);
        d.fill(x + 2, y + 4, 5, 1, c);
        d.fill(x + 2, y + 2, 1, 3, c);
        d.fill(x + 2, y + 2, 3, 1, c);
        d.fill(x, y + 6, 8, 1, c);
    }
}

// ---------------------------------------------------------------------------- text

Vector2 measure(String* s, bool header, int px = kUiBodyPx) {
    return s ? ::cn::measure(s, header ? kUiHeaderPx : px) : Vector2(0, 0);
}

// Text by its vertical centre; align -1 left, 0 centre, 1 right.
void say(DrawCtx& d, String* s, float x, float cy, Color c, int align = -1, bool header = false, int px = kUiBodyPx) {
    if (!s) return;
    Vector2 m = measure(s, header, px);
    float tx = align < 0 ? x : align == 0 ? x - std::floor(m.X / 2) : x - m.X;
    float ty = std::floor(cy - m.Y / 2);
    d.begin();
    ::cn::draw(d.sb, s, Vector2(std::floor(tx), ty), c, header ? kUiHeaderPx : px);
}

// Literal / .lng strings, rebuilt when the language changes. Each cache keeps a GC root.
struct Lit { const char* key; const char* fb; bool lng; String* s = nullptr; ::System::Object* anchor = nullptr; int stamp = -1; bool rooted = false; };
String* str(Lit& l) {
    if (l.stamp != g_langStamp || !l.s) {
        if (!l.rooted) { ::System::gc::addRoot(&l.anchor); l.rooted = true; }
        l.s = l.lng ? uiCnStr(l.key, l.fb) : managed(l.fb);
        l.anchor = static_cast<::System::Object*>(l.s);
        l.stamp = g_langStamp;
    }
    return l.s;
}
#define PS_LIT(name, text) static Lit name{nullptr, text, false}
#define PS_LNG(name, key, fb) static Lit name{key, fb, true}

// Formatted strings, rebuilt when the key changes.
struct Fmt { String* s = nullptr; ::System::Object* anchor = nullptr; int64_t key = INT64_MIN; int stamp = -1; bool rooted = false; };
String* fset(Fmt& f, int64_t key, String* s) {
    if (!f.rooted) { ::System::gc::addRoot(&f.anchor); f.rooted = true; }
    f.s = s;
    f.anchor = static_cast<::System::Object*>(s);
    f.key = key;
    f.stamp = g_langStamp;
    return s;
}
bool fvalid(const Fmt& f, int64_t key) { return f.key == key && f.stamp == g_langStamp && f.s; }
String* fstr(Fmt& f, int64_t key, const char* format, ...) {
    if (fvalid(f, key)) return f.s;
    char buf[160];
    va_list ap;
    va_start(ap, format);
    std::vsnprintf(buf, sizeof buf, format, ap);
    va_end(ap);
    return fset(f, key, managed(buf));
}

// 11x11 button seal (Ⓐ Ⓑ Ⓧ Ⓨ Ⓛ), drawn by hand so both halves mirror.
void seal(DrawCtx& d, char ch, int x, int cy, Color fill = INK, const Color* ring = nullptr) {
    static const int w[11] = {7, 9, 11, 11, 11, 11, 11, 11, 11, 9, 7};
    int y = cy - 5;
    if (ring) {
        static const int wr[13] = {7, 9, 11, 13, 13, 13, 13, 13, 13, 13, 11, 9, 7};
        for (int j = 0; j < 13; ++j) d.fill(x - 1 + (13 - wr[j]) / 2, y - 1 + j, wr[j], 1, *ring);
    }
    for (int j = 0; j < 11; ++j) d.fill(x + (11 - w[j]) / 2, y + j, w[j], 1, INK);
    for (int j = 1; j < 10; ++j) d.fill(x + (11 - w[j]) / 2 + 1, y + j, w[j] - 2, 1, fill);
    static String* s_ch[26] = {};
    int k = ch - 'A';
    if (k < 0 || k >= 26) return;
    if (!s_ch[k]) { char b[2] = {ch, 0}; s_ch[k] = managed(b); ::System::gc::pin(static_cast<::System::Object*>(s_ch[k])); }
    say(d, s_ch[k], x + 6, cy, fill.R > 128 ? INK : WHITE, 0, false, kUiSmallPx);
}

// Secondary plate: SEL, dark outline, lit top row, 2 px EDGE lip; seal + label centred.
void plate(DrawCtx& d, int id, int x0, int y0, int x1, int y1, char g, String* label, float hold = -1) {
    shape(d, x0, y0, x1, y1, 3, SEL, DARK, &SEL_HI);
    d.fill(x0 + 2, y1 - 2, x1 - x0 - 3, 2, EDGE);
    if (hold >= 0) d.fill(x0 + 2, y1 - 2, static_cast<int>((x1 - x0 - 4) * hold), 2, RED);
    float w = 14 + measure(label, false).X;
    int x = static_cast<int>((x0 + x1) / 2.0f - w / 2);
    int cy = (y0 + y1) / 2 - 1;
    seal(d, g, x, cy);
    say(d, label, x + 14, cy, TXT);
    regBtn(id, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
}

// ---------------------------------------------------------------------------- sprites

String* cloakOf(SaveStateManager_SaveState* s) {
    static String* ids[6] = {};
    static const char* names[6] = {"green", "blue", "red", "greens", "blues", "reds"};
    int c = s ? std::clamp(static_cast<int>(s->CloakType), 0, 2) : 0;
    int k = c + ((s && s->MirrorShield) ? 3 : 0);
    if (!ids[k]) { ids[k] = managed(names[k]); ::System::gc::pin(static_cast<::System::Object*>(ids[k])); }
    return ids[k];
}

Animator* loadAnim() {
    static String* id = nullptr;
    if (!id) { id = managed("menu_link"); ::System::gc::pin(static_cast<::System::Object*>(id)); }
    Animator* a = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(id, false);
    if (a) ::System::gc::pin(static_cast<::System::Object*>(a));
    return a;
}

void ensureSprites() {
    if (!S.stripAnim) S.stripAnim = loadAnim();
    if (!S.cardAnim) S.cardAnim = loadAnim();
    if (!S.fairy) {
        static String* id = nullptr;
        if (!id) { id = managed("fairy"); ::System::gc::pin(static_cast<::System::Object*>(id)); }
        S.fairy = Resources::GetSprite(id);
    }
}

// Link in the file's cloak, feet on `bottom`, centred on cx.
void drawLink(DrawCtx& d, Animator* a, String* cloak, int cx, int bottom, int scale, Color tint) {
    if (!a || !cloak) return;
    a->Play_s(cloak);
    auto* fr = a->get_CurrentFrame();
    if (!fr) return;
    int w = fr->SourceRectangle.Width, h = fr->SourceRectangle.Height;
    // DrawBasic adds the animation/frame offsets; cancel them so the box is what we place.
    Vector2 off(static_cast<float>(a->get_CurrentAnimation()->Offset.X + fr->Offset.X),
                static_cast<float>(a->get_CurrentAnimation()->Offset.Y + fr->Offset.Y));
    Vector2 pos(std::floor(cx - w * scale / 2.0f) - off.X * scale, static_cast<float>(bottom - h * scale) - off.Y * scale);
    d.begin();
    a->DrawBasic(d.sb, pos, tint, static_cast<float>(scale));
}

void atlasC(DrawCtx& d, DictAtlasEntry* e, int cx, int cy, Color c = Color(255, 255, 255, 255), int scale = 1) {
    if (!e) return;
    d.atlas(e, cx - e->SourceRectangle.Width * scale / 2, cy - e->SourceRectangle.Height * scale / 2, scale, c);
}

void drawFairy(DrawCtx& d, int x, int cy, bool red) {
    if (!S.fairy) return;
    d.atlas(S.fairy, x, cy - S.fairy->SourceRectangle.Height / 2, 1, red ? Color(255, 120, 100, 255) : Color(255, 255, 255, 255));
}

// ---------------------------------------------------------------------------- bottom screen

void stripBox(int i, int& x0, int& y0, int& x1, int& y1) {
    x0 = 32; x1 = COL_R;
    y0 = 10 + i * 38; y1 = y0 + 33;
}

void drawStrip(DrawCtx& d, int i) {
    int x0, y0, x1, y1;
    stripBox(i, x0, y0, x1, y1);
    SaveStateManager_SaveState* sv = save(i);
    bool sel = i == S.focus;
    bool erase = S.sub == Sub::Erase;
    bool copy = S.sub == Sub::Copy;
    bool off = (erase && !sv) || (copy && i == S.copyFrom);
    int cy = (y0 + y1) / 2;
    if (off) shape(d, x0, y0, x1, y1, 3, ROW, EDGE);
    else if (sel) shape(d, x0, y0, x1, y1, 3, SEL, DARK, &SEL_HI);
    else {
        shape(d, x0, y0, x1, y1, 3, ROW, ROW, &ROW_HI, &EDGE);
        d.fill(x0, cy - 2, 2, 5, PAGE);   // notches
        d.fill(x1 - 1, cy - 2, 2, 5, PAGE);
    }
    // Hold progress (erase, or copy over a file): the strip fills red from the left.
    bool redRim = (erase && sv) || (copy && sv && i != S.copyFrom);
    if (S.holdSlot == i && S.holdFrames > 0) {
        int fx = x0 + 1 + (x1 - x0 - 2) * S.holdFrames / HOLD_FRAMES;
        shape(d, x0, y0, fx, y1, 3, RED_FILL, RED);
        d.fill(fx + 1, y0 + 2, 1, y1 - y0 - 3, RED);
    }
    if (redRim && erase) rect(d, x0 + 2, y0 + 2, x1 - 2, y1 - 2, RED);
    if (!off) regBtn(ID_SLOT + i, x0, y0, x1 - x0 + 1, y1 - y0 + 1);

    static Fmt nums[NSLOTS];
    bool on = sel && !off;
    diamond(d, 52, cy, 8, on ? KNOB : ORN, on ? DARK : EDGE);
    say(d, fstr(nums[i], i, "%d", i + 1), 53, cy, on ? DARK : TXT, 0);

    ensureSprites();
    if (sv) drawLink(d, S.stripAnim, cloakOf(sv), 75, cy + 8, 1, Color(255, 255, 255, 255));
    // Empty slot: a flat shadow of Link (premultiplied black over the strip).
    else drawLink(d, S.stripAnim, cloakOf(nullptr), 75, cy + 8, 1, Color(0, 0, 0, off ? 40 : 100));
    if (sv) {
        PS_LNG(thief, "savename_thief", "小偷");
        say(d, sv->Thief ? str(thief) : sv->Name, 92, cy, TXT, -1, true);
    } else {
        PS_LNG(newGame, "main_menu_new_game", "新游戏");
        PS_LIT(empty, "空存档");
        say(d, (erase || copy) ? str(empty) : str(newGame), 92, cy, off ? EDGE : TXT2);
    }
    if (copy && i == S.copyFrom) {
        PS_LIT(from, "来源");
        Vector2 m = measure(str(from), false);
        int tw = static_cast<int>(m.X) + 10;
        shape(d, x1 - 8 - tw, cy - 6, x1 - 8, cy + 6, 3, DEEP, DARK);
        say(d, str(from), x1 - 8 - tw / 2.0f, cy, PAGE, 0);
    }
    if (sel) drawFairy(d, 14, cy, erase);
}

void drawBottom(DrawCtx& d) {
    d.fill(0, 0, SCREEN_W, SCREEN_H, BG_IN);
    parchment(d, 4, 4, SCREEN_W - 5, SCREEN_H - 5);
    for (int i = 0; i < NSLOTS; ++i) drawStrip(d, i);

    PS_LNG(lCopy, "main_menu_copy", "复制");
    PS_LNG(lErase, "main_menu_erase", "删除");
    PS_LIT(lTitle, "标题画面");
    PS_LIT(lDone, "完成");
    PS_LIT(lCancel, "取消");
    PS_LIT(lUndo, "撤销");
    PS_LIT(lHint, "或点选存档");
    static Fmt fErased;

    const int titleX0 = COL_L, titleX1 = COL_L + 79, barY0 = 198, barY1 = 229;
    bool hintFlash = g_frame - S.holdHintFrame < 120;
    if (S.sub == Sub::Erase) {
        PS_LIT(p1, "长按");
        PS_LIT(p2, "或长按存档删除。");
        float w1 = measure(str(p1), false).X, w2 = measure(str(p2), false).X;
        int x = static_cast<int>(SCREEN_W / 2.0f - (w1 + 3 + 11 + 3 + w2) / 2);
        Color tc = hintFlash ? RED_TXT : TXT;
        say(d, str(p1), x, 174, tc);
        seal(d, 'A', x + static_cast<int>(w1) + 3, 173);
        say(d, str(p2), x + w1 + 17, 174, tc);
        plate(d, ID_TITLE, titleX0, barY0, titleX1, barY1, 'B', str(lDone));
        return;
    }
    if (S.sub == Sub::Copy) {
        if (save(S.focus)) {
            PS_LIT(p1, "长按");
            PS_LIT(p2, "或长按存档覆盖。");
            float w1 = measure(str(p1), false).X, w2 = measure(str(p2), false).X;
            int x = static_cast<int>(SCREEN_W / 2.0f - (w1 + 3 + 11 + 3 + w2) / 2);
            Color tc = hintFlash ? RED_TXT : TXT;
            say(d, str(p1), x, 174, tc);
            seal(d, 'A', x + static_cast<int>(w1) + 3, 173);
            say(d, str(p2), x + w1 + 17, 174, tc);
        } else {
            PS_LIT(p2, "或点选复制目标。");
            float w2 = measure(str(p2), false).X;
            int x = static_cast<int>(SCREEN_W / 2.0f - (14 + w2) / 2);
            seal(d, 'A', x, 173);
            say(d, str(p2), x + 14, 174, TXT);
        }
        plate(d, ID_TITLE, titleX0, barY0, titleX1, barY1, 'B', str(lCancel));
        return;
    }
    plate(d, ID_COPY, 72, 162, 155, 193, 'X', str(lCopy));
    plate(d, ID_ERASE, 164, 162, 247, 193, 'Y', str(lErase));
    plate(d, ID_TITLE, titleX0, barY0, titleX1, barY1, 'B', str(lTitle));
    if (S.pending >= 0) {
        shape(d, 102, barY0, COL_R, barY1, 3, BAND, EDGE);
        say(d, fstr(fErased, S.pending, "已删除存档 %d。", S.pending + 1), 110, 214, TXT);
        plate(d, ID_UNDO, COL_R - 78, barY0, COL_R, barY1, 'L', str(lUndo));
    } else {
        float w = measure(str(lHint), false).X;
        int x = static_cast<int>(COL_R - w - 3 - 11);
        seal(d, 'A', x, 213);
        say(d, str(lHint), x + 14, 213, TXT2);
    }
}

// ---------------------------------------------------------------------------- top screen

constexpr int TW = 400, TH = 240;

void banner(DrawCtx& d, String* t, int cx, int y) {
    float w = measure(t, true).X;
    int x0 = static_cast<int>(cx - w / 2 - 12), x1 = static_cast<int>(cx + w / 2 + 11), h = 19;
    for (int side = -1; side <= 1; side += 2) {
        int tx = side < 0 ? x0 - 14 : x1 + 1;
        // Ribbon tail: a 14 px band with a notch on its outer end.
        for (int j = 0; j <= h - 4; ++j) {
            int notch = 5 - std::abs(j - (h - 4) / 2) * 5 / ((h - 4) / 2 + 1);
            int nx = notch;
            if (side < 0) {
                d.fill(tx + nx, y + 4 + j, 14 - nx, 1, (j == 0 || j == h - 4) ? DARK : EDGE);
                d.fill(tx + nx, y + 4 + j, 1, 1, DARK);
            } else {
                d.fill(tx, y + 4 + j, 14 - nx, 1, (j == 0 || j == h - 4) ? DARK : EDGE);
                d.fill(tx + 13 - nx, y + 4 + j, 1, 1, DARK);
            }
        }
    }
    shape(d, x0, y, x1, y + h, 2, ROW, DARK, &ROW_HI, &EDGE);
    rect(d, x0 + 3, y + 3, x1 - 3, y + h - 3, ORN);
    say(d, t, static_cast<float>(cx), y + h / 2.0f + 1, TXT, 0, true);
}

void portrait(DrawCtx& d, int x, int y, SaveStateManager_SaveState* sv) {
    shape(d, x, y, x + 35, y + 35, 3, ROW, EDGE, &ROW_HI);
    ensureSprites();
    if (!S.cardAnim) return;
    String* cloak = cloakOf(sv);
    if (cloak != S.cardCloak) { S.cardAnim->Play_s(cloak); S.cardCloak = cloak; }
    auto* fr = S.cardAnim->get_CurrentFrame();
    if (!fr) return;
    int w = fr->SourceRectangle.Width, h = fr->SourceRectangle.Height;
    Vector2 off(static_cast<float>(S.cardAnim->get_CurrentAnimation()->Offset.X + fr->Offset.X),
                static_cast<float>(S.cardAnim->get_CurrentAnimation()->Offset.Y + fr->Offset.Y));
    d.begin();
    S.cardAnim->DrawBasic(d.sb, Vector2(std::floor(x + 18 - w) - off.X * 2, y + 34 - h * 2 - off.Y * 2),
                          sv ? Color(255, 255, 255, 255) : Color(0, 0, 0, 60), 2.0f);
}

void hearts(DrawCtx& d, DictAtlasEntry* e, int x, int y, int count, int hp) {
    if (!e) return;
    if (DictAtlasEntry* re = recolorHeartCached(e)) e = re;
    for (int j = 0; j < count; ++j) {
        int state = 4 - std::clamp(hp - j * 4, 0, 4);
        Rectangle src = e->ScaledRectangle;
        src.X += (src.Width + e->TextureScale) * state;
        int w = e->SourceRectangle.Width, h = e->SourceRectangle.Height;
        d.tex(e->Texture, Rectangle(x + j * (w + 1), y, w, h), src);
    }
}

void counter(DrawCtx& d, DictAtlasEntry* ic, String* val, int x, int cy) {
    if (ic) d.atlas(ic, x, cy - ic->SourceRectangle.Height / 2);
    say(d, val, x + 13, cy, TXT);
}

void itemCell(DrawCtx& d, const char* key, int x, int y, bool got = true) {
    inset(d, x, y, x + 19, y + 19, got);
    GameManager* gm = Game1::GameManager;
    if (!gm || !gm->ItemManager) return;
    static std::vector<std::pair<const char*, String*>> keys;
    String* k = nullptr;
    for (auto& e : keys) if (e.first == key) k = e.second;
    if (!k) { k = managed(key); ::System::gc::pin(static_cast<::System::Object*>(k)); keys.emplace_back(key, k); }
    auto* item = gm->ItemManager->get_Item(k);
    if (!item) return;
    int ox = 2, oy = 2;
    if (item->SourceRectangle.HasValue) {
        Rectangle sr = item->SourceRectangle.Value;
        ox = (20 - sr.Width) / 2;
        oy = (20 - sr.Height) / 2;
    }
    d.begin();
    ItemDrawHelper::DrawItem(d.sb, item, Vector2(static_cast<float>(x + ox), static_cast<float>(y + oy)), got ? Color(255, 255, 255, 255) : DEEP, 1, false);
}

void drawCardFor(DrawCtx& d, MainMenuPage* p, int i) {
    SaveStateManager_SaveState* sv = save(i);
    static Fmt fFile, fTime, fDeaths, fRupees, fShells, fInst, fUndo1;
    if (!sv) {
        banner(d, fstr(fFile, i, "存档 %d", i + 1), TW / 2, 16);
        meander(d, 40, 360, 42);
        portrait(d, 40, 60, nullptr);
        if (i == S.pending) {
            PS_LIT(a, "此存档已清空。");
            PS_LIT(c, "离开此画面后将无法撤销。");
            say(d, str(a), 84, 68, TXT);
            const auto undoKey = reinterpret_cast<intptr_t>(S.pendingName) ^ i;
            if (!fvalid(fUndo1, undoKey)) {
                String* msg = S.pendingName && !S.pendingName->s.empty()
                    ? String::Concat(String::Concat(managed("撤销可恢复“"), S.pendingName), managed("”的存档。"))
                    : managed("撤销可恢复此存档。");
                fset(fUndo1, undoKey, msg);
            }
            say(d, fUndo1.s, 84, 86, TXT2);
            say(d, str(c), 84, 100, TXT2);
        } else {
            PS_LIT(a, "这是一个空存档。");
            PS_LIT(b, "新的冒险从这里开始。");
            say(d, str(a), 84, 68, TXT);
            say(d, str(b), 84, 86, TXT2);
        }
        return;
    }
    static Fmt fName;
    if (!fvalid(fName, reinterpret_cast<intptr_t>(sv) ^ (sv->Thief ? 1 : 0)))
        fset(fName, reinterpret_cast<intptr_t>(sv) ^ (sv->Thief ? 1 : 0), sv->Thief ? uiCnStr("savename_thief", "小偷") : sv->Name->ToUpper());
    banner(d, fName.s, TW / 2, 16);
    meander(d, 40, 360, 42);
    // Portrait, hearts (two rows of 7), counters.
    portrait(d, 40, 56, sv);
    hearts(d, p->_heartSprite, 84, 62, std::min(7, static_cast<int>(sv->MaxHearts)), std::min(28, static_cast<int>(sv->CurrentHealth)));
    if (sv->MaxHearts > 7) hearts(d, p->_heartSprite, 84, 72, static_cast<int>(sv->MaxHearts) - 7, std::max(0, static_cast<int>(sv->CurrentHealth) - 28));
    int mins = static_cast<int>(sv->TotalPlaytime);
    counter(d, p->_clockSprite, fstr(fTime, mins, "%02d:%02d", mins / 60, mins % 60), 248, 64);
    counter(d, p->_deathSprite, fstr(fDeaths, sv->Deaths, "%d", sv->Deaths), 306, 64);
    counter(d, p->_rupeeSprite, fstr(fRupees, sv->CurrentRupees, "%d", sv->CurrentRupees), 248, 84);
    counter(d, p->_shellSprite, fstr(fShells, sv->CurrentShells, "%d", sv->CurrentShells), 306, 84);
    // Gear the save summary knows about.
    PS_LIT(lEquip, "装备");
    say(d, str(lEquip), 40, 104, TXT2);
    itemCell(d, sv->SwordLevel2 ? "sword2" : "sword1", 40, 112);
    itemCell(d, sv->MirrorShield ? "mirrorShield" : "shield", 64, 112);
    // Instruments.
    PS_LIT(lInst, "瑟莲的乐器");
    say(d, str(lInst), 168, 104, TXT2);
    int n = 0;
    for (int k = 0; k < 8; ++k) if (sv->Instruments && k < sv->Instruments->get_Length() && sv->Instruments->at(k)) ++n;
    {
        String* t = fstr(fInst, n, "%d / 8", n);
        int tw = static_cast<int>(measure(t, false).X) + 10;
        shape(d, 360 - tw, 98, 360, 110, 3, n == 8 ? KNOB : DEEP, DARK);
        say(d, t, 360 - tw / 2.0f, 104, n == 8 ? DARK : PAGE, 0);
    }
    for (int k = 0; k < 8; ++k) {
        bool got = sv->Instruments && k < sv->Instruments->get_Length() && sv->Instruments->at(k);
        int cx = 168 + k * 24;
        inset(d, cx, 114, cx + 19, 133, got);
        if (p->_instrumentSprites && k < p->_instrumentSprites->get_Length())
            atlasC(d, p->_instrumentSprites->at(k), cx + 10, 124, got ? Color(255, 255, 255, 255) : DEEP);
    }
    meander(d, 40, 360, 146);
}

void drawTopCard(DrawCtx& d) {
    MainMenuPage* p = page();
    if (!p) return;
    d.fill(0, 0, TW, TH, BG_IN);
    parchment(d, 12, 8, TW - 13, TH - 7);
    drawCardFor(d, p, S.focus);
    bool erase = S.sub == Sub::Erase && save(S.focus);
    bool copyOver = S.sub == Sub::Copy && save(S.focus) && S.focus != S.copyFrom;
    if (erase || (copyOver && S.holdSlot == S.focus)) {
        for (int k = 0; k < 2; ++k) rect(d, 14 + k, 10 + k, TW - 15 - k, TH - 9 - k, RED);
        PS_LIT(keep, "继续按住以删除此存档。");
        PS_LIT(keepCopy, "继续按住以覆盖此存档。");
        PS_LIT(hold1, "长按");
        PS_LIT(hold2, "或长按此存档进行删除。");
        PS_LIT(subBusy, "持续按住 1 秒，松开即停止。");
        PS_LIT(subIdle, "长按 1 秒，松开即取消。");
        if (copyOver || S.holdSlot == S.focus) {
            say(d, copyOver ? str(keepCopy) : str(keep), TW / 2.0f, 196, RED_TXT, 0);
        } else {
            float w1 = measure(str(hold1), false).X, w2 = measure(str(hold2), false).X;
            int x = static_cast<int>(TW / 2.0f - (w1 + 3 + 11 + 3 + w2) / 2);
            say(d, str(hold1), x, 196, RED_TXT);
            seal(d, 'A', x + static_cast<int>(w1) + 3, 195);
            say(d, str(hold2), x + w1 + 17, 196, RED_TXT);
        }
        say(d, S.holdSlot == S.focus ? str(subBusy) : str(subIdle), TW / 2.0f, 214, TXT2, 0);
    } else if (S.sub == Sub::Copy) {
        PS_LIT(p1, "按");
        PS_LIT(p2, "或点选空存档进行复制，");
        PS_LIT(pick2, "或长按已有存档进行覆盖。");
        float w1 = measure(str(p1), false).X, w2 = measure(str(p2), false).X;
        int x = static_cast<int>(TW / 2.0f - (w1 + 3 + 11 + 3 + w2) / 2);
        say(d, str(p1), x, 196, TXT2);
        seal(d, 'A', x + static_cast<int>(w1) + 3, 195);
        say(d, str(p2), x + w1 + 17, 196, TXT2);
        say(d, str(pick2), TW / 2.0f, 212, TXT2, 0);
    }
}

// ---------------------------------------------------------------------------- actions

void log(const char* what, int a = -1, int b = -1) {
    if (!g_scenario.empty()) std::fprintf(stderr, "[ps] menu frame %d (frame %d): %s %d %d\n", g_menuFrames, g_frame, what, a, b);
}

void finalizeErase(MainMenuPage* p) {
    if (S.pending < 0) return;
    int i = S.pending;
    S.pending = -1;
    S.pendingName = nullptr;
    S.pendingAnchor = nullptr;
    log("delete", i);
    SaveGameSaveLoad::DeleteSaveFile_i(i);
    if (p) p->ReloadSaves();
    else SaveStateManager::LoadSaveData();
}

void eraseNow(MainMenuPage* p, int i) {
    finalizeErase(p);                 // one pending erase at a time
    auto* a = SaveStateManager::SaveStates;
    if (!a || !a->at(i)) return;
    log("erase (pending)", i);
    S.pending = i;
    S.pendingName = a->at(i)->Name;
    S.pendingAnchor = S.pendingName ? static_cast<::System::Object*>(S.pendingName) : nullptr;
    S.sub = Sub::Browse;
    sfxEquip();
}

void copyNow(MainMenuPage* p, int from, int to) {
    finalizeErase(p);
    log("copy", from, to);
    SaveGameSaveLoad::CopySaveFile_i_i(from, to);
    p->ReloadSaves();
    S.sub = Sub::Browse;
    S.copyFrom = -1;
    S.focus = to;
    sfxEquip();
}

void play(MainMenuPage* p, int i, uint32_t pad) {
    finalizeErase(p);                 // leaving (or New Game on the slot just erased) makes it final
    S.swallow = pad;
    sfxClick();
    log("play", i);
    p->_selectedSaveIndex = i;
    p->LoadSave(i);
}

void toTitle(MainMenuPage* p, uint32_t pad) {
    finalizeErase(p);
    S.swallow = pad;
    log("title");
    p->_selectedSaveIndex = S.focus;
    p->_selectStoredSave = false;
    p->HideInstruments();
    Game1::ScreenManager->ChangeScreen(screenStr("INTRO"));
    Game1::UiPageManager->PopPage(nullptr, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom,
                                  ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom, true);
    sfxClick();
}

void undo(MainMenuPage* p) {
    if (S.pending < 0) { sfxBump(); return; }
    log("undo", S.pending);
    S.focus = S.pending;
    S.pending = -1;
    S.pendingName = nullptr;
    S.pendingAnchor = nullptr;
    (void)p;
    sfxEquip();
}

// A tap or Ⓐ on slot i.
void activate(MainMenuPage* p, int i, uint32_t pad) {
    S.focus = i;
    switch (S.sub) {
        case Sub::Browse: play(p, i, pad); break;
        case Sub::Erase: sfxBump(); break;   // erase needs the hold
        case Sub::Copy:
            if (i == S.copyFrom) { sfxBump(); break; }
            if (save(i)) { sfxBump(); break; }   // over a file needs the hold
            copyNow(p, S.copyFrom, i);
            break;
    }
}

bool holdable(int i) {
    if (S.sub == Sub::Erase) return save(i) != nullptr;
    if (S.sub == Sub::Copy) return i != S.copyFrom && save(i) != nullptr;
    return false;
}

void holdDone(MainMenuPage* p, int i) {
    S.holdSlot = -1;
    S.holdFrames = 0;
    if (S.sub == Sub::Erase) eraseNow(p, i);
    else if (S.sub == Sub::Copy) copyNow(p, S.copyFrom, i);
}

void setFocus(int i) {
    if (i == S.focus) return;
    log("focus", i);
    S.focus = i;
    sfxSelect();
}

int findNextOccupied(int start, int dir) {
    for (int k = 0; k < NSLOTS; ++k) {
        int i = (start + k * dir + NSLOTS * 4) % NSLOTS;
        if (save(i)) return i;
    }
    return -1;
}

int stepSlot(int start, int dir) {
    for (int k = 1; k <= NSLOTS; ++k) {
        int i = (start + k * dir + NSLOTS * 4) % NSLOTS;
        if (S.sub == Sub::Erase && !save(i)) continue;
        if (S.sub == Sub::Copy && i == S.copyFrom) continue;
        return i;
    }
    return start;
}

void enterErase() {
    int target = save(S.focus) ? S.focus : findNextOccupied(S.focus, 1);
    if (target < 0) { sfxBump(); return; }
    S.focus = target;
    S.sub = Sub::Erase;
    S.holdHintFrame = -1000;
    sfxClick();
}

void enterCopy() {
    if (!save(S.focus)) { sfxBump(); return; }
    S.copyFrom = S.focus;
    S.sub = Sub::Copy;
    S.focus = (S.copyFrom + 1) % NSLOTS;
    S.holdHintFrame = -1000;
    sfxClick();
}

// ---------------------------------------------------------------------------- update

bool inStrip(int i, int x, int y) {
    int x0, y0, x1, y1;
    stripBox(i, x0, y0, x1, y1);
    return x >= x0 && x <= x1 && y >= y0 && y <= y1;
}

void updateTouchPs(MainMenuPage* p, uint32_t pad) {
    plat::Input in = plat::input();
    if (!g_scenario.empty()) {
        TestTouch t = testTouch(g_menuFrames, true);
        if (t.down) { in.touchDown = true; in.touchX = t.x; in.touchY = t.y; }
    }
    bool down = in.touchDown, justDown = down && !S.touchPrev, justUp = !down && S.touchPrev;
    S.touchPrev = down;
    if (down) { g_touchX = in.touchX; g_touchY = in.touchY; }
    if (justDown) {
        S.touchId = hitTest(g_btnsLast, in.touchX, in.touchY);
        int slot = S.touchId - ID_SLOT;
        if (slot >= 0 && slot < NSLOTS) {
            setFocus(slot);
            if (holdable(slot)) { S.holdSlot = slot; S.holdFrames = 0; S.holdByTouch = true; }
        }
        return;
    }
    if (down && S.holdByTouch && S.holdSlot >= 0) {
        if (!inStrip(S.holdSlot, in.touchX, in.touchY)) {   // finger left the strip: cancel
            S.holdSlot = -1; S.holdFrames = 0; S.holdByTouch = false; S.touchId = -1;
            sfxBump();
            return;
        }
        if (++S.holdFrames >= HOLD_FRAMES) { S.holdByTouch = false; S.touchId = -1; holdDone(p, S.holdSlot); }
        return;
    }
    if (justUp) {
        int id = S.touchId;
        S.touchId = -1;
        if (S.holdByTouch) { S.holdByTouch = false; S.holdSlot = -1; S.holdFrames = 0; return; }   // let go early
        if (id < 0 || hitTest(g_btnsLast, g_touchX, g_touchY) != id) return;
        int slot = id - ID_SLOT;
        if (slot >= 0 && slot < NSLOTS) { activate(p, slot, pad); return; }
        switch (id) {
            case ID_COPY: enterCopy(); break;
            case ID_ERASE: enterErase(); break;
            case ID_TITLE:
                if (S.sub != Sub::Browse) { S.sub = Sub::Browse; S.copyFrom = -1; sfxClick(); }
                else toTitle(p, pad);
                break;
            case ID_UNDO: undo(p); break;
        }
    }
}

// Called from dual::update in Menu mode. Returns true while Player Select owns the input.
bool update(uint32_t pad, uint32_t padPressed) {
    root();
    MainMenuPage* p = page();
    auto* pm = Game1::UiPageManager;
    bool active = p && pm && !pm->_isTransitioning && Game1::get_FinishedLoading() && !Game1::AutoLoadSave;
    if (!active) {
        if (S.wasActive && !p) finalizeErase(nullptr);   // left the page some other way
        S.wasActive = S.active = false;
        S.holdSlot = -1; S.holdFrames = 0; S.touchPrev = false;
        return false;
    }
    if (!S.wasActive) {
        S.focus = GameSettings::StoreSavePos ? std::clamp(static_cast<int>(GameSettings::LastSavePos), 0, NSLOTS - 1) : 0;
        S.sub = Sub::Browse;
        S.copyFrom = -1;
        S.holdSlot = -1;
        S.holdFrames = 0;
        S.swallow = pad;               // the press that opened the page is not ours
        log("active");
    }
    S.wasActive = S.active = true;
    S.swallow &= pad;
    padPressed &= ~S.swallow;

    // Buttons.
    uint32_t dirs = navDirections(pad & ~S.swallow);
    if (S.holdSlot < 0 || S.holdByTouch) {
        if (dirs & (PAD_UP | STICK_UP)) setFocus(stepSlot(S.focus, -1));
        if (dirs & (PAD_DOWN | STICK_DOWN)) setFocus(stepSlot(S.focus, 1));
    }
    if (!S.holdByTouch) {
        if ((pad & PAD_A) && !(S.swallow & PAD_A) && S.sub != Sub::Browse && holdable(S.focus)) {
            if (S.holdSlot != S.focus) { S.holdSlot = S.focus; S.holdFrames = 0; }
            if (++S.holdFrames >= HOLD_FRAMES) { holdDone(p, S.focus); S.swallow |= PAD_A; }
        } else if (S.holdSlot >= 0) {
            if (S.holdFrames < HOLD_FRAMES) { S.holdHintFrame = g_frame; sfxBump(); }
            S.holdSlot = -1; S.holdFrames = 0;
        }
    }
    if (padPressed & PAD_A) {
        if (S.sub == Sub::Browse || !holdable(S.focus)) activate(p, S.focus, pad);
    } else if (padPressed & PAD_B) {
        if (S.sub != Sub::Browse) { S.sub = Sub::Browse; S.copyFrom = -1; S.holdSlot = -1; S.holdFrames = 0; sfxClick(); }
        else toTitle(p, pad);
    } else if (padPressed & PAD_X) {
        if (S.sub == Sub::Browse) enterCopy();
        else sfxBump();
    } else if (padPressed & PAD_Y) {
        if (S.sub == Sub::Browse) enterErase();
        else sfxBump();
    } else if (padPressed & PAD_L) {
        if (S.sub == Sub::Browse) undo(p);
    }
    if (!page()) return true;   // an action left the page this frame
    updateTouchPs(p, pad);
    return true;
}

uint64_t sig() {
    uint64_t h = 1469598103934665603ull;
    auto add = [&](int64_t v) { h = (h ^ static_cast<uint64_t>(v)) * 1099511628211ull; };
    add(S.focus); add(static_cast<int>(S.sub)); add(S.copyFrom); add(S.pending); add(S.holdSlot); add(S.holdFrames);
    add(g_frame - S.holdHintFrame < 120);
    return h;
}

} // namespace ps
