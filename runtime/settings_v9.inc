// [menus] Settings v9 parchment UI (docs/menu-spec.md §6, mockups v9 set_*).
//
// Included by dual_screen.cpp inside its anonymous namespace after layout_a.inc.
// Reuses ps:: parchment kit, la:: frame/cap helpers, and the existing settings getters/setters.

namespace sv9 {

using ps::PAGE; using ps::ROW; using ps::ROW_HI; using ps::SEL; using ps::SEL_HI; using ps::ORN;
using ps::EDGE; using ps::DEEP; using ps::DARK; using ps::TXT; using ps::TXT2; using ps::INK;
using ps::RED; using ps::RED_TXT; using ps::RED_FILL; using ps::BG_IN; using ps::KNOB; using ps::WHITE;
using ps::Lit; using ps::Fmt; using ps::str; using ps::fstr; using ps::fset; using ps::fvalid;
using ps::shape; using ps::inset; using ps::say; using ps::seal; using ps::rect; using ps::measure;

constexpr int ROWS_Y0 = 32, ROW_H = 32, ROW_GAP = 4, VIS_ROWS = 4;
constexpr int LIST_X0 = 14, LIST_R_SB = 285, LIST_R_FULL = 303;
constexpr int SB_X0 = 292, SB_X1 = 297, SB_Y0 = 32, SB_Y1 = 172;
constexpr int TW = ps::TW, TH = ps::TH;

enum class Kind : int { Toggle, Cycle, Slider10, Seg3, Seg2, Sub, Info };

enum Id : int {
    ID_PAGE_PREV   = 900,
    ID_PAGE_NEXT   = 901,
    ID_DONE        = 902,
    ID_SCROLL_ZONE = 903,
    ID_CONFIRM_YES = 904,
    ID_CONFIRM_NO  = 905,
    ID_ROW         = 920,   // + row (0..15)
    ID_PREV        = 940,   // + row
    ID_NEXT        = 960,   // + row
    ID_SEG0        = 980,   // + row
    ID_SEG1        = 1000,  // + row
    ID_SEG2        = 1020,  // + row
    ID_SLIDER      = 1040,  // + row
};

struct VRow {
    const char* label;          // Stable .lng key or port control ID
    const char* labelFb;        // Compact Simplified Chinese fallback
    const char* desc;           // top-screen card line 1
    const char* desc2;          // top-screen card line 2 (optional)
    Kind kind;
    int (*get)();
    void (*set)(int);
    int min, max, step;
    const char* const* opts;    // optional .lng keys or labels for Cycle / Seg
    bool optsLng;
    int indent;
    bool (*enabled)();
    const char* disabledTag;
    const char* disabledDesc;
    Lit lLab;
    Lit lDesc;
    Lit lDesc2;
    Lit lDisTag;
    Lit lDisDesc;
    Fmt fLab;
    Fmt fVal;
};

struct VPage {
    const char* title;          // plate text
    const char* name;           // button name
    const char* icon;           // sprite key
    VRow* rows;
    int count;
};

struct State {
    int page = 0;
    int focus = 0;
    int scroll = 0;             // first visible row index
    bool inCamCustom = false;
    int customFocus = 0;
    int customScroll = 0;
    bool inAllItemsConfirm = false;
    int sliderRow = -1;         // row index while dragging a pip slider
    bool sbDragging = false;
    int sbDragStartY = 0;
    int sbDragStartScroll = 0;
};
State V;

// ---------------------------------------------------------------------------- getters / setters (Camera Custom & Cheats)

bool isClassicOrCustom() { return GameSettings::CameraMode != 0; }
bool isCustomCam() { return GameSettings::CameraMode == 2; }
bool isModernOrCustom() { return GameSettings::CameraMode != 1; }

int g_classicBorder() { return static_cast<int>(GameSettings::ClassicBorder); }
void s_classicBorder(int v) {
    GameSettings::ClassicBorder = std::clamp(v, 0, 2);
    Game1::ScaleChanged = true;
    Camera::SnapCameraTimer = 20.0f;
}

int g_borderAlpha() { return static_cast<int>(std::lround(GameSettings::ClassicAlpha * 100.0f)); }
void s_borderAlpha(int v) { GameSettings::ClassicAlpha = static_cast<float>(std::clamp(v, 0, 100)) * 0.01f; }

int g_borderBias() { return static_cast<int>(GameSettings::ClassicBias); }
void s_borderBias(int v) { GameSettings::ClassicBias = std::clamp(v, 0, 2); }

int g_classicScroll() { return GameSettings::ClassicScrolling ? 1 : 0; }
void s_classicScroll(int v) {
    GameSettings::ClassicScrolling = v != 0;
    Game1::ScaleChanged = true;
    Camera::SnapCameraTimer = 20.0f;
}

int g_classicScale() { return GameSettings::ClassicScaling ? 1 : 0; }
void s_classicScale(int v) {
    GameSettings::ClassicScaling = v != 0;
    Game1::ScaleChanged = true;
    Camera::SnapCameraTimer = 20.0f;
}

#define CAM_AREA(fn, field) \
    int g_##fn() { return GameSettings::field ? 1 : 0; } \
    void s_##fn(int v) { GameSettings::field = v != 0; Game1::ScaleChanged = true; Camera::SnapCameraTimer = 20.0f; }
CAM_AREA(camOv, ClassicOverworld)
CAM_AREA(camHouse, ClassicHouses)
CAM_AREA(camCave, ClassicCaves)
CAM_AREA(camDun, ClassicDungeons)
CAM_AREA(camCastle, ClassicCastle)
CAM_AREA(camEgg, ClassicEgg)
CAM_AREA(cam2d, Classic2DMaps)
CAM_AREA(camBoss, ClassicBosses)
#undef CAM_AREA

int g_chInv() { return GameSettings::ChInvincibility ? 1 : 0; }
void s_chInv(int v) { GameSettings::ChInvincibility = v != 0; }
int g_chRup() { return GameSettings::ChInfinRupees ? 1 : 0; }
void s_chRup(int v) { GameSettings::ChInfinRupees = v != 0; }
int g_chPow() { return GameSettings::ChInfinPowder ? 1 : 0; }
void s_chPow(int v) { GameSettings::ChInfinPowder = v != 0; }
int g_chBom() { return GameSettings::ChInfinBombs ? 1 : 0; }
void s_chBom(int v) { GameSettings::ChInfinBombs = v != 0; }
int g_chArr() { return GameSettings::ChInfinArrows ? 1 : 0; }
void s_chArr(int v) { GameSettings::ChInfinArrows = v != 0; }
int g_chClip() { return GameSettings::ChNoClipping ? 1 : 0; }
void s_chClip(int v) {
    GameSettings::ChNoClipping = v != 0;
    if (Game1::InProgress) ::ProjectZ::InGame::GameSystems::CheatSystem::ToggleNoClipping();
}
int g_chOhk() { return GameSettings::ChOneHitKills ? 1 : 0; }
void s_chOhk(int v) { GameSettings::ChOneHitKills = v != 0; }
int g_chAll() { return GameSettings::ChGiveAllItems ? 1 : 0; }
void s_chAll(int v) {
    bool on = v != 0;
    GameSettings::ChGiveAllItems = on;
    if (Game1::InProgress) {
        if (on) ::ProjectZ::InGame::GameSystems::CheatSystem::EnableGiveAllItems();
        else ::ProjectZ::InGame::GameSystems::CheatSystem::DisableGiveAllItems();
    }
}

int g_infoZero() { return 0; }
void s_infoNoop(int) {}

// ---------------------------------------------------------------------------- row tables

const char* const kBorderOpts[3]  = {"tooltip_camera_camborderA", "tooltip_camera_camborderB", "tooltip_camera_camborderC"};
const char* const kBiasOpts[3]    = {"tooltip_camera_biasA", "tooltip_camera_biasB", "tooltip_camera_biasC"};

VRow kGameVRows[] = {
    { "settings_game_classicsword", "经典挥剑", "按住剑键挥剑并保持姿势。", "重现 Game Boy 原版的操作。", Kind::Toggle, g_classicSword, s_classicSword, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_game_autosave", "自动保存", "进入或离开迷宫与建筑时", "自动保存进度。", Kind::Toggle, g_autosave, s_autosave, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_game_hide_achievement", "隐藏成就", "游玩时隐藏成就弹窗。", nullptr, Kind::Toggle, g_hideAch, s_hideAch, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kReduxVRows[] = {
    { "settings_redux_dungeonteleport", "地图传送", "在地图上前往已发现的迷宫房间，", "或传送至曼波的池塘。", Kind::Cycle, g_teleport, s_teleport, 0, 3, 1, kTeleVals, true, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_vwfont", "比例字宽字体", "西文对话采用较窄的比例字宽。", "此选项不改变中文界面字号。", Kind::Toggle, g_vwf, s_vwf, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_nohelptext", "关闭重复提示", "不再重复显示道具提示，", "如拾取守护橡果的说明。", Kind::Toggle, g_noHelp, s_noHelp, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_dialogskip", "允许跳过对话", "按住 START 快速略过对话。", nullptr, Kind::Toggle, g_dialogSkip, s_dialogSkip, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_uncensor", "还原日版内容", "还原日版图像与对话。", nullptr, Kind::Toggle, g_uncensor, s_uncensor, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_unmissables", "永久保留收集机会", "避免照片、贝壳等隐藏收集品", "因错过时机而无法获得。", Kind::Toggle, g_unmissables, s_unmissables, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_photoscolor", "彩色照片", "相册改用彩色照片，", "而非 Game Boy 黑白照片。", Kind::Toggle, g_photos, s_photos, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_noanimaldmg", "禁止伤害动物", "阻止林克伤到咕咕鸡", "等友善动物。", Kind::Toggle, g_noAnimalDmg, s_noAnimalDmg, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kCameraVRows[] = {
    { "settings_camera_cameratype", "镜头类型", "现代平滑跟随，经典逐屏切换；", "也可按区域自定义。", Kind::Seg3, g_camType, s_camType, 0, 2, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_custommenu", "自定义镜头", "为各区域分别选用现代或经典镜头。", "镜头类型须设为自定义。", Kind::Sub, g_infoZero, s_infoNoop, 0, 0, 0, nullptr, false, 16, isCustomCam, "仅自定义", "请先将镜头类型设为自定义。", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_fogdiscovery", "地图探索迷雾", "让迷宫中邻近的未探索房间变暗。", nullptr, Kind::Toggle, g_fog, s_fog, 0, 1, 1, nullptr, false, 0, isModernOrCustom, "现代／自定义", "经典镜头下不可用。", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_camborder", "经典边框", "经典镜头下为 160×128 画面加边框。", nullptr, Kind::Cycle, g_classicBorder, s_classicBorder, 0, 2, 1, kBorderOpts, true, 0, isClassicOrCustom, "经典／自定义", "仅适用于经典和自定义镜头。", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_blackpercent", "经典边框不透明度", "调整经典边框的不透明度，", "适用于经典和自定义镜头。", Kind::Slider10, g_borderAlpha, s_borderAlpha, 0, 100, 10, nullptr, false, 16, isClassicOrCustom, "经典／自定义", "仅适用于经典和自定义镜头。", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_bias", "经典画面纵向位置", "调整经典画面缩放后的纵向位置。", nullptr, Kind::Cycle, g_borderBias, s_borderBias, 0, 2, 1, kBiasOpts, true, 16, isClassicOrCustom, "经典／自定义", "仅适用于经典和自定义镜头。", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_classicscrolling", "经典切屏", "切换房间时，采用 Game Boy 原版", "的切屏速度。", Kind::Toggle, g_classicScroll, s_classicScroll, 0, 1, 1, nullptr, false, 0, isClassicOrCustom, "经典／自定义", "仅适用于经典和自定义镜头。", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_classicscaling", "锁定经典缩放", "锁定缩放，使游戏画面适合", "160×128 经典框。", Kind::Toggle, g_classicScale, s_classicScale, 0, 1, 1, nullptr, false, 0, isClassicOrCustom, "经典／自定义", "仅适用于经典和自定义镜头。", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_smoothcamera", "平滑镜头", "镜头平滑移向林克。", nullptr, Kind::Toggle, g_smoothCam, s_smoothCam, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_cameralock", "锁定镜头", "在指定场景中固定镜头。", nullptr, Kind::Toggle, g_camLock, s_camLock, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_persistentitems", "保留掉落物", "离开再进入场景时保留", "掉落的卢比与心心。", Kind::Toggle, g_itemDrops, s_itemDrops, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kCamCustomVRows[] = {
    { "settings_camcustom_overworld", "大地图", "现代：镜头平滑跟随林克。", "经典：逐屏切换，如 Game Boy。", Kind::Seg2, g_camOv, s_camOv, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_houses", "房屋", "现代：镜头平滑跟随林克。", "经典：逐屏切换，如 Game Boy。", Kind::Seg2, g_camHouse, s_camHouse, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_caves", "洞穴", "现代：镜头平滑跟随林克。", "经典：逐屏切换，如 Game Boy。", Kind::Seg2, g_camCave, s_camCave, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_dungeons", "迷宫", "现代：镜头平滑跟随林克。", "经典：逐屏切换，如 Game Boy。", Kind::Seg2, g_camDun, s_camDun, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_castle", "城堡", "卡那列城和南方神殿的镜头。", "经典：逐屏切换，如 Game Boy。", Kind::Seg2, g_camCastle, s_camCastle, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_egg", "风鱼之蛋内部", "风鱼之蛋内部房间的镜头。", "经典：逐屏切换，如 Game Boy。", Kind::Seg2, g_camEgg, s_camEgg, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_2dMaps", "横版地图", "横向卷轴地下通道的镜头。", "优先于其他区域规则。", Kind::Seg2, g_cam2d, s_cam2d, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_bosses", "首领战", "首领战期间使用的镜头。", "优先于其他区域规则。", Kind::Seg2, g_camBoss, s_camBoss, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kVideoVRows[] = {
    { "settings_video_game_scale", "画面缩放", "调整上屏画面缩放；", "游玩时也可按 ZL / ZR 切换。", Kind::Cycle, g_scale, s_scale, 0, 6, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { nullptr, "心心大小", "调整上屏心心大小，", "可选 1x、2x 或 3x。", Kind::Cycle, g_heartSize, s_heartSize, 1, 3, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { nullptr, "对话字号", "调整上屏中文对话字号：", "标准 12 px，大字 16 px。", Kind::Cycle, g_textSize, s_textSize, 1, 2, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { nullptr, "状态栏底色", "在上屏心心、卢比和钥匙下", "显示羊皮纸底板。", Kind::Toggle, g_hudPanelGet, s_hudPanel, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { nullptr, "现代卢比", "使用绿、蓝、红、银色的卢比，", "状态栏图标也改为绿色。", Kind::Toggle, g_modernRupeesGet, s_modernRupees, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_video_pixelsnap", "像素对齐", "镜头与图像对齐整数像素，", "减少画面抖动。", Kind::Toggle, g_pixelSnap, s_pixelSnap, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_video_epilepsysafe", "减少闪烁", "减少快速全屏闪烁。", nullptr, Kind::Toggle, g_epilepsy, s_epilepsy, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_graphics_fogeffects", "雾效", "部分区域会绘制环境雾效。", nullptr, Kind::Toggle, g_fogFx, s_fogFx, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_graphics_globallights", "全局光照", "为迷宫与洞穴应用环境色调。", nullptr, Kind::Toggle, g_globalLights, s_globalLights, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_graphics_screenshake", "画面震动", "爆炸、首领及强力撞击时", "镜头会震动。", Kind::Toggle, g_shake, s_shake, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_graphics_exscreenshake", "额外震动", "受到轻度撞击或剑刃交锋时", "增加轻微震动。", Kind::Toggle, g_exShake, s_exShake, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_graphics_classicsprites", "经典图像", "卢比等拾取道具使用经典图像。", nullptr, Kind::Toggle, g_classicSprites, s_classicSprites, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kAudioVRows[] = {
    { "settings_audio_music_volume", "音乐音量", "调整背景音乐音量，即时生效。", nullptr, Kind::Slider10, g_music, s_music, 0, 100, 10, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_audio_effect_volume", "音效音量", "调整音效音量，即时生效。", nullptr, Kind::Slider10, g_effects, s_effects, 0, 100, 10, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_audio_classic_music", "经典音乐切换", "在大地图上切换区域时，", "使用经典版的音乐过渡。", Kind::Toggle, g_classicMusic, s_classicMusic, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_audio_heartbeep", "低血量警报", "血量极低时播放提示音。", nullptr, Kind::Toggle, g_heartBeep, s_heartBeep, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_audio_mute_powerups", "关闭强化道具音乐", "拾取力量碎片或守护橡果后", "继续播放当前区域的音乐。", Kind::Toggle, g_mutePowerups, s_mutePowerups, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_audio_mute_achievement", "关闭成就音效", "解锁成就时不播放提示音。", nullptr, Kind::Toggle, g_muteAch, s_muteAch, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kControlVRows[] = {
    { "settings_controls_swapbuttons", "交换 A / B", "交换菜单和对话中的确认键与取消键。", nullptr, Kind::Toggle, g_swap, s_swap, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_controls_classicmove", "经典移动", "采用经典的八方向移动方式。", nullptr, Kind::Toggle, g_oldMove, s_oldMove, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_controls_digitalanalog", "摇杆八方向", "将摇杆输入限制为八方向。", nullptr, Kind::Toggle, g_digitalAnalog, s_digitalAnalog, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "port_pause_menu", "暂停菜单", "暂停菜单有保存、设置和退出。", "按 SELECT 可操作下屏页面。", Kind::Info, g_infoZero, s_infoNoop, 0, 0, 0, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "port_cycle_bottom_page", "切换下屏页", "切换下屏的道具、旅程和地图。", nullptr, Kind::Info, g_infoZero, s_infoNoop, 0, 0, 0, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "port_top_screen_zoom", "上屏缩放", "切换上屏镜头缩放。", "可选 1x、2x、3x 或自动。", Kind::Info, g_infoZero, s_infoNoop, 0, 0, 0, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "port_equip_items", "装备道具", "游玩时把道具拖到 A/B/X/Y/L/R，", "或在暂停的道具页按相应按键。", Kind::Info, g_infoZero, s_infoNoop, 0, 0, 0, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kCheatsVRows[] = {
    { "settings_cheats_invincibility", "无敌", "林克不会受到伤害或被击退。", nullptr, Kind::Toggle, g_chInv, s_chInv, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_infiniterupees", "无限卢比", "卢比恒为 999，消费时不会扣除。", nullptr, Kind::Toggle, g_chRup, s_chRup, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_infinitepowder", "无限魔法粉", "魔法粉保持最大数量，用不完。", nullptr, Kind::Toggle, g_chPow, s_chPow, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_infinitebombs", "无限炸弹", "炸弹保持最大数量，用不完。", nullptr, Kind::Toggle, g_chBom, s_chBom, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_infinitearrows", "无限箭矢", "箭矢保持最大数量，用不完。", nullptr, Kind::Toggle, g_chArr, s_chArr, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_disableclipping", "关闭碰撞", "可以穿过多数实墙，", "但仍无法穿过洞、水和岩浆。", Kind::Toggle, g_chClip, s_chClip, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_onehitkills", "一击必杀", "一次攻击即可击败可受伤的敌人。", nullptr, Kind::Toggle, g_chOhk, s_chOhk, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_giveallitems", "获得全部道具", "获得所有可装备道具及其最高等级。", "关闭后只保留自己找到的道具。", Kind::Toggle, g_chAll, s_chAll, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

constexpr int kPageCount = 7;
VPage kPages[kPageCount] = {
    { "游戏",     "游戏",     "sword1",       kGameVRows,    static_cast<int>(sizeof(kGameVRows) / sizeof(VRow)) },
    { "增强",    "增强",    "feather",      kReduxVRows,   static_cast<int>(sizeof(kReduxVRows) / sizeof(VRow)) },
    { "镜头",   "镜头",   "dmap",         kCameraVRows,  static_cast<int>(sizeof(kCameraVRows) / sizeof(VRow)) },
    { "画面",    "画面",    "mirrorShield", kVideoVRows,   static_cast<int>(sizeof(kVideoVRows) / sizeof(VRow)) },
    { "音频",    "音频",    "ocarina",      kAudioVRows,   static_cast<int>(sizeof(kAudioVRows) / sizeof(VRow)) },
    { "操作", "操作", "pegasusBoots", kControlVRows, static_cast<int>(sizeof(kControlVRows) / sizeof(VRow)) },
    { "作弊",   "作弊",   "nightmarekey", kCheatsVRows,  static_cast<int>(sizeof(kCheatsVRows) / sizeof(VRow)) },
};
constexpr int kCamCustomCount = static_cast<int>(sizeof(kCamCustomVRows) / sizeof(VRow));

// ---------------------------------------------------------------------------- helpers

String* rowLabel(VRow& r) {
    if (!fvalid(r.fLab, 0)) {
        r.lLab.key = r.label;
        r.lLab.fb = r.labelFb;
        r.lLab.lng = r.label != nullptr;
        auto* label = str(r.lLab);
        std::u16string text = label->s;
        if (!text.empty() && (text.back() == u':' || text.back() == u'：')) text.pop_back();
        label = text.size() == label->s.size() ? label : String::New(std::move(text));
        // Leave a lane for adjacent sliders, segmented controls and values.
        if (measure(label, false).X > 95) label = managed(r.labelFb);
        fset(r.fLab, 0, label);
    }
    return r.fLab.s;
}

String* rowDesc1(VRow& r) {
    r.lDesc.key = nullptr; r.lDesc.fb = r.desc; r.lDesc.lng = false;
    return str(r.lDesc);
}
String* rowDesc2(VRow& r) {
    if (!r.desc2) return nullptr;
    r.lDesc2.key = nullptr; r.lDesc2.fb = r.desc2; r.lDesc2.lng = false;
    return str(r.lDesc2);
}

bool rowEnabled(const VRow& r) { return !r.enabled || r.enabled(); }

void activeList(VRow*& outRows, int& outCount, int*& outFocus, int*& outScroll) {
    if (V.inCamCustom) {
        outRows = kCamCustomVRows; outCount = kCamCustomCount;
        outFocus = &V.customFocus; outScroll = &V.customScroll;
    } else {
        outRows = kPages[V.page].rows; outCount = kPages[V.page].count;
        outFocus = &V.focus; outScroll = &V.scroll;
    }
}

void clampScroll(int count, int focus, int& scroll) {
    int maxS = std::max(0, count - VIS_ROWS);
    scroll = std::clamp(scroll, 0, maxS);
    if (focus < scroll) scroll = focus;
    if (focus >= scroll + VIS_ROWS) scroll = focus - VIS_ROWS + 1;
    scroll = std::clamp(scroll, 0, maxS);
}

void chevron(DrawCtx& d, int x, int cy, Color c) {
    for (int k = 0; k < 3; ++k) {
        d.fill(x + k, cy - 2 + k, 1, 1, c);
        d.fill(x + k, cy + 2 - k, 1, 1, c);
    }
}

void pageArrow(DrawCtx& d, int x, int cy, int dir, Color c) {
    for (int k = 0; k < 5; ++k) {
        int ax = dir < 0 ? x + k : x - k;
        d.fill(ax, cy - k, 1, 2 * k + 1, c);
    }
}

String* cycleText(VRow& r) {
    int v = r.get ? r.get() : 0;
    if (r.label && std::strcmp(r.label, "settings_video_game_scale") == 0) {
        if (v <= 0) {
            if (!fvalid(r.fVal, -100 - g_langStamp)) fset(r.fVal, -100 - g_langStamp, uiCnStr("settings_video_autodetect", "自动"));
            return r.fVal.s;
        }
        int z = static_cast<int>(zoomForStep(v));
        return fstr(r.fVal, z, "%dx", z);
    }
    if (r.get == g_textSize && Game1::LanguageManager && Game1::LanguageManager->CurrentLanguageCode &&
        Game1::LanguageManager->CurrentLanguageCode->s == u"chn") {
        PS_LIT(normal, "标准（12 px）");
        PS_LIT(large, "大字（16 px）");
        return v > 1 ? str(large) : str(normal);
    }
    if (r.get == g_heartSize || r.get == g_textSize)
        return fstr(r.fVal, v, "%dx", v);
    if (r.opts) {
        int idx = std::clamp(v, r.min, r.max);
        int k = idx * 1000 + g_langStamp;
        if (!fvalid(r.fVal, k)) {
            const char* fallback = nullptr;
            if (r.opts == kTeleVals) {
                static const char* const names[] = {"关", "仅地图", "仅曼波", "地图 + 曼波"};
                fallback = names[idx];
            } else if (r.opts == kBorderOpts) {
                static const char* const names[] = {"无", "黑色", "超级 Game Boy"};
                fallback = names[idx];
            } else if (r.opts == kBiasOpts) {
                static const char* const names[] = {"居中", "顶部", "底部"};
                fallback = names[idx];
            }
            fset(r.fVal, k, r.optsLng ? uiCnStr(r.opts[idx], fallback) : managed(r.opts[idx]));
        }
        return r.fVal.s;
    }
    return fstr(r.fVal, v, "%d", v);
}

String* controlTagText(VRow& r) {
    if (!r.label) return nullptr;
    if (std::strcmp(r.label, "port_pause_menu") == 0) { PS_LIT(s, "START"); return str(s); }
    if (std::strcmp(r.label, "port_cycle_bottom_page") == 0) { PS_LIT(s, "SELECT"); return str(s); }
    if (std::strcmp(r.label, "port_top_screen_zoom") == 0) { PS_LIT(s, "ZL / ZR"); return str(s); }
    if (std::strcmp(r.label, "port_equip_items") == 0) { PS_LIT(s, "拖动 / A B X Y"); return str(s); }
    return nullptr;
}

// ---------------------------------------------------------------------------- drawing: controls

void drawSegmented(DrawCtx& d, int row, int x1, int y0, int y1, Lit* labels, int n, int w, int active, bool en) {
    int x0 = x1 - w;
    int sw = w / n;
    shape(d, x0, y0 + 4, x1, y1 - 4, 3, ROW, en ? EDGE : ORN);
    for (int k = 0; k < n; ++k) {
        int sx0 = x0 + k * sw;
        int sx1 = (k == n - 1) ? x1 : (x0 + (k + 1) * sw - 1);
        bool on = (k == active);
        if (on) {
            shape(d, sx0, y0 + 4, sx1, y1 - 4, 2, ps::SEL_HI, DARK);
            rect(d, sx0 + 1, y0 + 5, sx1 - 1, y1 - 5, DARK);
        }
        String* s = str(labels[k]);
        say(d, s, (sx0 + sx1) / 2.0f, (y0 + y1) / 2.0f, on ? DARK : (en ? TXT2 : EDGE), 0);
        if (en) regBtn((k == 0 ? ID_SEG0 : k == 1 ? ID_SEG1 : ID_SEG2) + row, sx0, y0 + 4, sx1 - sx0 + 1, y1 - y0 - 7);
    }
}

void drawSlider10(DrawCtx& d, int row, int x1, int y0, int y1, VRow& r, bool en) {
    int v = r.get ? std::clamp(r.get(), r.min, r.max) : 0;
    int pips = (v - r.min + (r.step / 2)) / std::max(1, r.step);
    int cy = (y0 + y1) / 2;
    String* pct = fstr(r.fVal, v, "%d%%", v);
    say(d, pct, static_cast<float>(x1), static_cast<float>(cy), en ? TXT : EDGE, 1);
    int trackR = x1 - 32;
    int pipW = 8, pipGap = 2, count = 10;
    int trackX0 = trackR - (count * pipW + (count - 1) * pipGap);
    for (int i = 0; i < count; ++i) {
        int px0 = trackX0 + i * (pipW + pipGap);
        bool lit = i < pips;
        rect(d, px0, cy - 6, px0 + pipW - 1, cy + 6, lit ? DARK : EDGE);
        d.fill(px0 + 1, cy - 5, pipW - 2, 11, lit ? (en ? KNOB : EDGE) : ROW);
    }
    if (en) regBtn(ID_SLIDER + row, trackX0 - 4, y0 + 2, (trackR - trackX0) + 8, y1 - y0 - 3);
}

void drawCycle(DrawCtx& d, int row, int x1, int y0, int y1, VRow& r, bool en) {
    int w = 116;
    int x0 = x1 - w;
    int cy = (y0 + y1) / 2;
    shape(d, x0, y0 + 4, x1, y1 - 4, 2, en ? SEL : ROW, en ? DARK : EDGE);
    for (int k = 0; k < 3; ++k) { d.fill(x0 + 8 - k, cy - 2 + k, 1, 1, en ? TXT : EDGE); d.fill(x0 + 8 - k, cy + 2 - k, 1, 1, en ? TXT : EDGE); }
    chevron(d, x1 - 8, cy, en ? TXT : EDGE);
    String* val = cycleText(r);
    say(d, val, (x0 + x1) / 2.0f, static_cast<float>(cy), en ? TXT : EDGE, 0, false, kUiSmallPx);
    if (en) {
        regBtn(ID_PREV + row, x0, y0 + 3, w / 2, y1 - y0 - 5);
        regBtn(ID_NEXT + row, x0 + w / 2, y0 + 3, w - w / 2, y1 - y0 - 5);
    }
}

void drawRow(DrawCtx& d, int visIdx, int rowIdx, VRow& r, bool focused, int listR) {
    int y0 = ROWS_Y0 + visIdx * (ROW_H + ROW_GAP);
    int y1 = y0 + ROW_H - 1;
    int x0 = LIST_X0 + r.indent;
    int x1 = listR;
    int cy = (y0 + y1) / 2;
    bool en = rowEnabled(r);

    if (r.indent > 0) {
        int cx = LIST_X0 + r.indent / 2;
        d.fill(cx, y0 - ROW_GAP, 1, ROW_GAP + ROW_H / 2 + 1, EDGE);
        d.fill(cx, cy, r.indent / 2 - 1, 1, EDGE);
    }

    if (!en) {
        shape(d, x0, y0, x1, y1, 3, ROW, EDGE);
        if (focused) rect(d, x0 + 1, y0 + 1, x1 - 1, y1 - 1, DARK);
    } else if (focused) {
        shape(d, x0, y0, x1, y1, 3, SEL, DARK, &SEL_HI);
    } else {
        shape(d, x0, y0, x1, y1, 3, ROW, ROW, &ROW_HI, &EDGE);
        d.fill(x0, cy - 2, 2, 5, PAGE);
        d.fill(x1 - 1, cy - 2, 2, 5, PAGE);
    }

    if (focused) {
        if (DictAtlasEntry* f = la::spr("feather")) d.atlas(f, x0 + 4, cy - f->SourceRectangle.Height / 2);
    }

    int vr = x1 - 8;
    String* label = rowLabel(r);
    int labelRight = vr;
    if (!en && r.disabledTag) {
        r.lDisTag.key = nullptr; r.lDisTag.fb = r.disabledTag; r.lDisTag.lng = false;
        labelRight -= static_cast<int>(measure(str(r.lDisTag), false).X) + 8;
    } else {
        switch (r.kind) {
            case Kind::Toggle: labelRight -= 100; break;
            case Kind::Seg2: case Kind::Cycle: labelRight -= 124; break;
            case Kind::Seg3: labelRight -= 164; break;
            case Kind::Slider10: labelRight -= 138; break;
            case Kind::Sub: labelRight -= 62; break;
            case Kind::Info:
                if (String* tag = controlTagText(r)) labelRight -= static_cast<int>(measure(tag, false).X) + 8;
                break;
        }
    }
    int labelPx = measure(label, false).X > labelRight - (x0 + 20) ? kUiSmallPx : kUiBodyPx;
    say(d, label, static_cast<float>(x0 + 20), static_cast<float>(cy), en ? TXT : EDGE, -1, false, labelPx);
    regBtn(ID_ROW + rowIdx, x0, y0, x1 - x0 + 1, ROW_H);

    if (!en && r.disabledTag) {
        say(d, str(r.lDisTag), static_cast<float>(vr), static_cast<float>(cy), EDGE, 1);
        return;
    }

    static Lit kOffOn[2] = {{nullptr, "关", false}, {nullptr, "开", false}};
    static Lit kModCls[2] = {{nullptr, "现代", false}, {nullptr, "经典", false}};
    static Lit kModClsCus[3] = {{nullptr, "现代", false}, {nullptr, "经典", false}, {nullptr, "自定义", false}};
    switch (r.kind) {
        case Kind::Toggle:   drawSegmented(d, rowIdx, vr, y0, y1, kOffOn, 2, 92, r.get() ? 1 : 0, en); break;
        case Kind::Seg2:     drawSegmented(d, rowIdx, vr, y0, y1, kModCls, 2, 116, r.get() ? 1 : 0, en); break;
        case Kind::Seg3:     drawSegmented(d, rowIdx, vr, y0, y1, kModClsCus, 3, 156, std::clamp(r.get(), 0, 2), en); break;
        case Kind::Cycle:    drawCycle(d, rowIdx, vr, y0, y1, r, en); break;
        case Kind::Slider10: drawSlider10(d, rowIdx, vr, y0, y1, r, en); break;
        case Kind::Sub: {
            PS_LIT(areas, "8 个区域");
            say(d, str(areas), static_cast<float>(vr - 10), static_cast<float>(cy), TXT2, 1);
            chevron(d, vr - 4, cy, TXT);
            break;
        }
        case Kind::Info:
            if (String* tag = controlTagText(r)) say(d, tag, static_cast<float>(vr), static_cast<float>(cy), TXT2, 1);
            break;
    }
}

void drawPrimaryDone(DrawCtx& d, int id, bool isStart, String* label) {
    int x0 = 88, x1 = 231, y0 = 197, y1 = 236, cy = (y0 + y1) / 2;
    rect(d, x0 - 1, y0 - 1, x1 + 1, y1 + 1, EDGE);
    shape(d, x0, y0, x1, y1, 3, ORN, DARK, &PAGE);
    rect(d, x0 + 1, y0 + 1, x1 - 1, y1 - 1, DARK);
    if (isStart) {
        PS_LIT(t, "START");
        float cw = measure(str(t), false, kUiSmallPx).X + 10;
        float lw = measure(label, true).X;
        int sx = static_cast<int>((x0 + x1) / 2.0f - (cw + lw) / 2.0f);
        int nx = la::startCap(d, sx, cy);
        say(d, label, static_cast<float>(nx), static_cast<float>(cy), DARK, -1, true);
    } else {
        float lw = measure(label, true).X;
        int sx = static_cast<int>((x0 + x1) / 2.0f - (14 + lw) / 2.0f);
        seal(d, 'A', sx, cy);
        say(d, label, static_cast<float>(sx + 15), static_cast<float>(cy), DARK, -1, true);
    }
    regBtn(id, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
}

void drawFooterPageBtn(DrawCtx& d, int id, int side, const char* icon, String* name, char glyph) {
    int x0 = side == 0 ? 4 : 236, x1 = side == 0 ? 83 : 315, y0 = 197, y1 = 236;
    shape(d, x0, y0, x1, y1, 4, ROW, DARK, &ROW_HI);
    d.fill(x0 + 2, y1 - 3, x1 - x0 - 3, 3, EDGE);
    int ix0 = side == 0 ? x0 + 12 : x0 + 2, ix1 = side == 0 ? x1 - 2 : x1 - 12;
    DictAtlasEntry* ic = icon ? la::spr(icon) : nullptr;
    int iw = ic ? ic->SourceRectangle.Width : 0;
    float w = (iw ? iw + 4 : 0) + measure(name, false).X;
    int x = static_cast<int>((ix0 + ix1) / 2.0f - w / 2.0f);
    int cy = 210;
    if (ic) d.atlas(ic, x, cy - ic->SourceRectangle.Height / 2);
    say(d, name, static_cast<float>(x + (iw ? iw + 4 : 0)), static_cast<float>(cy), TXT);
    seal(d, glyph, (ix0 + ix1) / 2 - 5, 226);
    pageArrow(d, side == 0 ? x0 + 6 : x1 - 6, (y0 + y1) / 2 - 1, side == 0 ? -1 : 1, TXT);
    regBtn(id, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
}

void drawPlateTitle(DrawCtx& d, const char* icon, const char* title, const char* sub) {
    static Fmt fTitle, fSub;
    uint32_t tk = 0; for (const char* p = title; *p; ++p) tk = tk * 131u + static_cast<unsigned char>(*p);
    if (!fvalid(fTitle, tk)) fset(fTitle, tk, managed(title));
    String* t = fTitle.s;
    String* s = nullptr;
    if (sub) {
        uint32_t sk = 0; for (const char* p = sub; *p; ++p) sk = sk * 131u + static_cast<unsigned char>(*p);
        if (!fvalid(fSub, sk)) fset(fSub, sk, managed(sub));
        s = fSub.s;
    }
    int w = static_cast<int>(measure(t, true).X) + 30 + (s ? static_cast<int>(measure(s, false).X) + 18 : 0);
    shape(d, 4, 3, 4 + w, 25, 3, ROW, DARK, &ROW_HI);
    if (DictAtlasEntry* ic = la::spr(icon)) d.atlas(ic, 9, 14 - ic->SourceRectangle.Height / 2);
    say(d, t, 25, 14, TXT, -1, true);
    if (s) {
        int x = 25 + static_cast<int>(measure(t, true).X) + 5;
        chevron(d, x, 14, TXT2);
        say(d, s, static_cast<float>(x + 8), 15, TXT2);
    }
}

// ---------------------------------------------------------------------------- bottom screen

void drawBottom(DrawCtx& d) {
    d.fill(0, 0, SCREEN_W, SCREEN_H, BG_IN);
    ps::parchment(d, la::FR_X0, la::FR_Y0, la::FR_X1, la::FR_Y1);

    if (V.inAllItemsConfirm) {
        drawPlateTitle(d, "nightmarekey", "作弊", "获得全部道具");
        PS_LIT(q, "要开启吗？");
        say(d, str(q), SCREEN_W / 2.0f, 104, TXT, 0, true);
        PS_LIT(lLeave, "保持关闭");
        PS_LIT(lTurn, "开启");
        drawFooterPageBtn(d, ID_CONFIRM_NO, 0, nullptr, str(lLeave), 'B');
        drawPrimaryDone(d, ID_CONFIRM_YES, false, str(lTurn));
        return;
    }

    VPage& pg = kPages[V.page];
    drawPlateTitle(d, pg.icon, pg.title, V.inCamCustom ? "自定义" : nullptr);

    VRow* rows = nullptr;
    int count = 0, *focus = nullptr, *scroll = nullptr;
    activeList(rows, count, focus, scroll);
    clampScroll(count, *focus, *scroll);

    bool hasSb = count > VIS_ROWS;
    int listR = hasSb ? LIST_R_SB : LIST_R_FULL;
    for (int i = 0; i < VIS_ROWS && *scroll + i < count; ++i) {
        int rIdx = *scroll + i;
        drawRow(d, i, rIdx, rows[rIdx], rIdx == *focus, listR);
    }

    if (hasSb) {
        rect(d, SB_X0, SB_Y0, SB_X1, SB_Y1, EDGE);
        d.fill(SB_X0 + 1, SB_Y0 + 1, SB_X1 - SB_X0 - 1, SB_Y1 - SB_Y0 - 1, ROW);
        int h = SB_Y1 - SB_Y0 - 2;
        int th = std::max(14, h * VIS_ROWS / count);
        int maxS = std::max(1, count - VIS_ROWS);
        int ty = SB_Y0 + 1 + (h - th) * (*scroll) / maxS;
        rect(d, SB_X0 + 1, ty, SB_X1 - 1, ty + th, DARK);
        d.fill(SB_X0 + 2, ty + 1, SB_X1 - SB_X0 - 3, th - 1, KNOB);
        regBtn(ID_SCROLL_ZONE, 282, SB_Y0, 31, SB_Y1 - SB_Y0 + 1);
    }

    PS_LIT(lDone, "完成");
    if (V.inCamCustom) {
        PS_LIT(lCam, "镜头");
        drawFooterPageBtn(d, ID_PAGE_PREV, 0, "dmap", str(lCam), 'B');
        drawPrimaryDone(d, ID_DONE, true, str(lDone));
    } else {
        int pl = (V.page + kPageCount - 1) % kPageCount;
        int pr = (V.page + 1) % kPageCount;
        static Lit lNames[kPageCount];
        lNames[pl].key = nullptr; lNames[pl].fb = kPages[pl].name; lNames[pl].lng = false;
        lNames[pr].key = nullptr; lNames[pr].fb = kPages[pr].name; lNames[pr].lng = false;
        drawFooterPageBtn(d, ID_PAGE_PREV, 0, kPages[pl].icon, str(lNames[pl]), 'L');
        drawPrimaryDone(d, ID_DONE, true, str(lDone));
        drawFooterPageBtn(d, ID_PAGE_NEXT, 1, kPages[pr].icon, str(lNames[pr]), 'R');
    }
}

// ---------------------------------------------------------------------------- top screen

void drawTop(DrawCtx& d) {
    if (V.inAllItemsConfirm) {
        d.fill(0, 0, TW, TH, Color(0, 0, 0, 150));
        ps::parchment(d, 40, 24, TW - 41, TH - 12);
        PS_LIT(lTitle, "获得全部道具");
        ps::banner(d, str(lTitle), TW / 2, 32);
        ps::meander(d, 56, 344, 58);
        PS_LIT(lBag, "背包将立即获得：");
        say(d, str(lBag), 56, 74, TXT2);
        static const char* const kItems[13] = {"sword2", "mirrorShield", "stonelifter2", "hookshot", "magicRod", "pegasusBoots", "ocarina", "feather", "shovel", "boomerang", "bow", "bomb", "powder"};
        for (int k = 0; k < 13; ++k) {
            int x = 56 + k * 22;
            ps::itemCell(d, kItems[k], x, 84, true);
        }
        PS_LIT(l1a, "剑、盾、手镯");   PS_LIT(l1b, "Lv.1 至 Lv.2");
        PS_LIT(l2a, "炸弹、魔法粉、箭矢");     PS_LIT(l2b, "30, 20, 30");
        PS_LIT(l3a, "已装备道具");         PS_LIT(l3b, "保留");
        say(d, str(l1a), 56, 120, TXT2); say(d, str(l1b), 344, 120, TXT, 1);
        say(d, str(l2a), 56, 134, TXT2); say(d, str(l2b), 344, 134, TXT, 1);
        say(d, str(l3a), 56, 148, TXT2); say(d, str(l3b), 344, 148, TXT, 1);
        ps::meander(d, 56, 344, 166);
        PS_LIT(lOff1, "关闭后只保留");
        PS_LIT(lOff2, "你自己找到的道具。");
        say(d, str(lOff1), TW / 2.0f, 184, TXT, 0);
        say(d, str(lOff2), TW / 2.0f, 198, TXT, 0);
        return;
    }

    VRow* rows = nullptr;
    int count = 0, *focus = nullptr, *scroll = nullptr;
    activeList(rows, count, focus, scroll);
    VRow& r = rows[std::clamp(*focus, 0, count - 1)];
    bool en = rowEnabled(r);

    // Camera root page keeps the live game visible at 100%, with a compact 2-line bottom card.
    if (V.page == 2 && !V.inCamCustom) {
        ps::parchment(d, 20, 190, TW - 21, 234);
        String* nm = rowLabel(r);
        String* d1 = en ? rowDesc1(r) : nullptr;
        String* d2 = en ? rowDesc2(r) : nullptr;
        if (!en && r.disabledDesc) {
            r.lDisDesc.key = nullptr; r.lDisDesc.fb = r.disabledDesc; r.lDisDesc.lng = false;
            d1 = str(r.lDisDesc);
        }
        static Fmt fLine1;
        if (nm && d1) {
            if (en) {
                int k = (*focus) * 32 + g_langStamp * 1024;
                if (!fvalid(fLine1, k)) fset(fLine1, k, String::Concat(String::Concat(nm, managed("：")), d1));
                say(d, fLine1.s, 34, 204, TXT);
            } else {
                say(d, nm, 34, 204, TXT);
                say(d, d1, 34, 219, TXT2);
                return;
            }
        }
        if (r.kind == Kind::Seg3) {
            bool classicNow = Camera::get_ClassicMode();
            PS_LIT(lRoomC, "当前房间：经典镜头（逐屏切换）。");
            PS_LIT(lRoomM, "当前房间：现代镜头（跟随林克）。");
            say(d, classicNow ? str(lRoomC) : str(lRoomM), 34, 219, TXT2);
        } else if (d2) {
            say(d, d2, 34, 219, TXT2);
        }
        return;
    }

    d.fill(0, 0, TW, TH, Color(0, 0, 0, 150));
    ps::parchment(d, 40, 32, TW - 41, 224);
    String* nm = rowLabel(r);
    static Fmt fBanner;
    int bk = (V.page * 64 + *focus + (V.inCamCustom ? 1000 : 0)) * 256 + g_langStamp;
    if (!fvalid(fBanner, bk) && nm) fset(fBanner, bk, nm->ToUpper());
    ps::banner(d, fBanner.s ? fBanner.s : nm, TW / 2, 40);
    ps::meander(d, 56, 344, 66);

    const char* cardIcon = V.inCamCustom ? "dkey1" : kPages[V.page].icon;
    inset(d, 56, 78, 75, 97, true);
    if (DictAtlasEntry* ic = la::spr(cardIcon)) ps::atlasC(d, ic, 66, 88);

    if (!en && r.disabledDesc) {
        r.lDisDesc.key = nullptr; r.lDisDesc.fb = r.disabledDesc; r.lDisDesc.lng = false;
        say(d, str(r.lDisDesc), 84, 84, TXT);
    } else {
        say(d, rowDesc1(r), 84, 84, TXT);
        if (String* d2 = rowDesc2(r)) say(d, d2, 84, 98, TXT2);
    }

    int my = 114;
    if (V.page == 6) {   // Cheats: fixed red seal warning band
        PS_LIT(lWarn, "使用作弊功能会给此存档加上作弊标记。");
        shape(d, 56, 112, 344, 133, 3, RED_FILL, RED);
        say(d, str(lWarn), TW / 2.0f, 122, RED_TXT, 0);
        my = 142;
    }
    ps::meander(d, 56, 344, my);

    int vy = my + 18;
    PS_LIT(lCur, "当前");
    say(d, str(lCur), 56, vy, TXT2);
    if (r.kind == Kind::Toggle || r.kind == Kind::Seg2) {
        bool on = r.get && r.get() != 0;
        if (r.kind == Kind::Seg2) {
            PS_LIT(m, "现代"); PS_LIT(c, "经典");
            say(d, on ? str(c) : str(m), 344, vy, TXT, 1);
        } else {
            PS_LIT(sOn, "开"); PS_LIT(sOff, "关");
            say(d, on ? str(sOn) : str(sOff), 344, vy, TXT, 1);
        }
    } else if (r.kind == Kind::Slider10) {
        say(d, fstr(r.fVal, r.get(), "%d%%", r.get()), 344, vy, TXT, 1);
    } else if (r.kind == Kind::Cycle) {
        say(d, cycleText(r), 344, vy, TXT, 1);
    } else if (r.kind == Kind::Info) {
        if (String* tag = controlTagText(r)) say(d, tag, 344, vy, TXT, 1);
    }

    if (V.inCamCustom) {
        int cls = 0;
        for (int i = 0; i < kCamCustomCount; ++i) if (kCamCustomVRows[i].get()) ++cls;
        static Fmt fCls;
        PS_LIT(lAreas, "经典镜头区域");
        say(d, str(lAreas), 56, vy + 16, TXT2);
        say(d, fstr(fCls, cls, "%d / 8", cls), 344, vy + 16, TXT, 1);
    } else if (V.page == 6) {
        int chOn = 0;
        for (int i = 0; i < kPages[6].count; ++i) if (kCheatsVRows[i].get()) ++chOn;
        static Fmt fCh;
        PS_LIT(lChOn, "已开启作弊项");
        say(d, str(lChOn), 56, vy + 16, TXT2);
        say(d, fstr(fCh, chOn, "%d / 8", chOn), 344, vy + 16, TXT, 1);
    } else if (r.kind == Kind::Seg3) {
        int idx = std::clamp(r.get(), 0, 2);
        PS_LIT(m0, "现代"); PS_LIT(m1, "经典"); PS_LIT(m2, "自定义");
        say(d, idx == 0 ? str(m0) : idx == 1 ? str(m1) : str(m2), 344, vy, TXT, 1);
    }
}

// ---------------------------------------------------------------------------- actions & input

void onOpen() {
    V.scroll = 0;
    V.focus = 0;
    V.inCamCustom = false;
    V.customFocus = 0;
    V.customScroll = 0;
    V.inAllItemsConfirm = false;
    V.sliderRow = -1;
    V.sbDragging = false;
}

void setPage(int p) {
    V.page = std::clamp(p, 0, kPageCount - 1);
    V.focus = 0;
    V.scroll = 0;
    V.inCamCustom = false;
    V.inAllItemsConfirm = false;
}

void changePage(int dir) {
    V.page = (V.page + dir + kPageCount) % kPageCount;
    V.focus = 0;
    V.scroll = 0;
    sfxClick();
}

void applyRow(int rowIdx, int dir, int directVal = -999) {
    VRow* rows = nullptr;
    int count = 0, *focus = nullptr, *scroll = nullptr;
    activeList(rows, count, focus, scroll);
    if (rowIdx < 0 || rowIdx >= count) return;
    VRow& r = rows[rowIdx];
    *focus = rowIdx;
    if (!rowEnabled(r)) { sfxBump(); return; }

    if (r.kind == Kind::Sub) {
        V.inCamCustom = true;
        V.customFocus = 0;
        V.customScroll = 0;
        sfxClick();
        return;
    }
    if (r.kind == Kind::Info) { sfxSelect(); return; }

    // Have All Items confirmation when turning On.
    if (&r == &kCheatsVRows[7]) {
        int cur = r.get();
        int want = (directVal != -999) ? directVal : (cur ? 0 : 1);
        if (want && !cur) { V.inAllItemsConfirm = true; sfxClick(); return; }
        if (!want && cur) { r.set(0); markDirty(); sfxClick(); return; }
        sfxBump();
        return;
    }

    if (r.kind == Kind::Toggle || r.kind == Kind::Seg2) {
        int cur = r.get() ? 1 : 0;
        int want = (directVal != -999) ? (directVal ? 1 : 0) : (cur ^ 1);
        if (want == cur && directVal != -999) return;
        r.set(want);
        markDirty();
        sfxClick();
        return;
    }
    if (r.kind == Kind::Seg3) {
        int cur = std::clamp(r.get(), 0, 2);
        int want = (directVal != -999) ? std::clamp(directVal, 0, 2) : ((cur + dir + 3) % 3);
        if (want == cur && directVal != -999) return;
        r.set(want);
        markDirty();
        sfxClick();
        return;
    }
    if (r.kind == Kind::Slider10) {
        int cur = r.get();
        int v = (directVal != -999) ? std::clamp(directVal, r.min, r.max) : std::clamp(cur + dir * r.step, r.min, r.max);
        if (v == cur) { if (directVal == -999) sfxBump(); return; }
        r.set(v);
        markDirty();
        sfxSelect();
        return;
    }
    if (r.kind == Kind::Cycle) {
        int v = r.get() + dir * r.step;
        if (v > r.max) v = r.min;
        else if (v < r.min) v = r.max;
        if (r.label && std::strcmp(r.label, "settings_video_game_scale") == 0) {
            int maxScale = Game1::MaxGameScale + 1;
            if (v >= maxScale) v = 0;
            if (v < 0) v = maxScale - 1;
        }
        r.set(v);
        markDirty();
        sfxClick();
    }
}

void onStart() {
    if (V.inAllItemsConfirm) { V.inAllItemsConfirm = false; sfxClick(); return; }   // START leaves off
    if (V.inCamCustom) { V.inCamCustom = false; sfxClick(); return; }               // START goes back to Camera
    resumeFromSettings();
}

void nav(uint32_t dirs, uint32_t pressedPad) {
    if (V.inAllItemsConfirm) {
        if (pressedPad & PAD_A) {
            V.inAllItemsConfirm = false;
            kCheatsVRows[7].set(1);
            markDirty();
            sfxEquip();
        } else if (pressedPad & PAD_B) {
            V.inAllItemsConfirm = false;
            sfxClick();
        }
        return;
    }
    if (V.inCamCustom) {
        if (pressedPad & PAD_B) { V.inCamCustom = false; sfxClick(); return; }
    } else {
        if (pressedPad & PAD_L) { changePage(-1); return; }
        if (pressedPad & PAD_R) { changePage(1); return; }
        if (pressedPad & PAD_B) { resumeFromSettings(); return; }
    }

    VRow* rows = nullptr;
    int count = 0, *focus = nullptr, *scroll = nullptr;
    activeList(rows, count, focus, scroll);

    if (dirs & PAD_DOWN) { *focus = (*focus + 1) % count; sfxSelect(); }
    if (dirs & PAD_UP)   { *focus = (*focus + count - 1) % count; sfxSelect(); }
    clampScroll(count, *focus, *scroll);

    int dir = (dirs & PAD_LEFT) ? -1 : (dirs & PAD_RIGHT) ? 1 : 0;
    if (dir != 0) {
        VRow& r = rows[*focus];
        if (!rowEnabled(r)) { sfxBump(); return; }
        if (r.kind == Kind::Toggle || r.kind == Kind::Seg2) applyRow(*focus, dir, dir > 0 ? 1 : 0);
        else if (r.kind == Kind::Seg3) applyRow(*focus, dir, std::clamp(r.get() + dir, 0, 2));
        else if (r.kind == Kind::Sub) { if (dir > 0) applyRow(*focus, 1); }
        else applyRow(*focus, dir);
    }
    if (pressedPad & PAD_A) applyRow(*focus, 1);
}

int sliderValueFromX(int rowIdx, int tx, int listR) {
    int vr = listR - 8;
    int trackR = vr - 32;
    int trackX0 = trackR - 98;
    int rel = std::clamp(tx - trackX0, 0, 98);
    int pips = (rel * 10 + 49) / 98;
    return std::clamp(pips, 0, 10) * 10;
}

bool handleTap(int id) {
    if (id == ID_DONE) { onStart(); return true; }
    if (id == ID_CONFIRM_YES) {
        V.inAllItemsConfirm = false;
        kCheatsVRows[7].set(1);
        markDirty();
        sfxEquip();
        return true;
    }
    if (id == ID_CONFIRM_NO) { V.inAllItemsConfirm = false; sfxClick(); return true; }
    if (id == ID_PAGE_PREV) {
        if (V.inCamCustom) { V.inCamCustom = false; sfxClick(); }
        else changePage(-1);
        return true;
    }
    if (id == ID_PAGE_NEXT && !V.inCamCustom) { changePage(1); return true; }
    if (id >= ID_PREV && id < ID_PREV + 20) { applyRow(id - ID_PREV, -1); return true; }
    if (id >= ID_NEXT && id < ID_NEXT + 20) { applyRow(id - ID_NEXT, 1); return true; }
    if (id >= ID_SEG0 && id < ID_SEG0 + 20) { applyRow(id - ID_SEG0, 0, 0); return true; }
    if (id >= ID_SEG1 && id < ID_SEG1 + 20) { applyRow(id - ID_SEG1, 0, 1); return true; }
    if (id >= ID_SEG2 && id < ID_SEG2 + 20) { applyRow(id - ID_SEG2, 0, 2); return true; }
    if (id >= ID_ROW && id < ID_ROW + 20) {
        int rIdx = id - ID_ROW;
        VRow* rows = nullptr; int count = 0, *focus = nullptr, *scroll = nullptr;
        activeList(rows, count, focus, scroll);
        if (rIdx >= 0 && rIdx < count) {
            *focus = rIdx;
            if (!rowEnabled(rows[rIdx])) { sfxBump(); return true; }
            if (rows[rIdx].kind == Kind::Sub || rows[rIdx].kind == Kind::Toggle || rows[rIdx].kind == Kind::Seg2)
                applyRow(rIdx, 1);
            else
                sfxSelect();
        }
        return true;
    }
    return false;
}

bool handleTouchHold(int id, int tx, int ty, bool justDown) {
    VRow* rows = nullptr; int count = 0, *focus = nullptr, *scroll = nullptr;
    activeList(rows, count, focus, scroll);
    bool hasSb = count > VIS_ROWS;
    int listR = hasSb ? LIST_R_SB : LIST_R_FULL;

    if (justDown && id == ID_SCROLL_ZONE && hasSb) {
        V.sbDragging = true;
        V.sbDragStartY = ty;
        V.sbDragStartScroll = *scroll;
        return true;
    }
    if (justDown && id >= ID_SLIDER && id < ID_SLIDER + 20) {
        int rIdx = id - ID_SLIDER;
        V.sliderRow = rIdx;
        *focus = rIdx;
        applyRow(rIdx, 0, sliderValueFromX(rIdx, tx, listR));
        return true;
    }
    if (V.sbDragging && hasSb) {
        int maxS = std::max(1, count - VIS_ROWS);
        int dy = ty - V.sbDragStartY;
        int dRows = static_cast<int>(std::lround(static_cast<float>(dy) * maxS / static_cast<float>(SB_Y1 - SB_Y0 - 16)));
        *scroll = std::clamp(V.sbDragStartScroll + dRows, 0, maxS);
        *focus = std::clamp(*focus, *scroll, std::min(count - 1, *scroll + VIS_ROWS - 1));
        return true;
    }
    if (V.sliderRow >= 0) {
        applyRow(V.sliderRow, 0, sliderValueFromX(V.sliderRow, tx, listR));
        return true;
    }
    return false;
}

bool endTouchHold() {
    bool was = V.sbDragging || V.sliderRow >= 0;
    V.sbDragging = false;
    V.sliderRow = -1;
    return was;
}

uint64_t sig() {
    uint64_t h = 1469598103934665603ull;
    auto add = [&](int64_t v) { h = (h ^ static_cast<uint64_t>(v)) * 1099511628211ull; };
    add(V.page); add(V.focus); add(V.scroll);
    add(V.inCamCustom); add(V.customFocus); add(V.customScroll);
    add(V.inAllItemsConfirm);
    add(g_langStamp);
    VRow* rows = nullptr; int count = 0, *focus = nullptr, *scroll = nullptr;
    activeList(rows, count, focus, scroll);
    for (int i = 0; i < count; ++i) if (rows[i].get) add(rows[i].get());
    return h;
}

} // namespace sv9
