// Microsoft.Xna.Framework (MonoGame 3.8) runtime implementation on top of plat.h.
#include "xna.h"
#include "dual_screen.h"
#include "sfxpack.h"
#include "texpack.h"
namespace mappack { bool read(const std::string& resolved, std::vector<uint8_t>& out); }   // runtime/mappack.cpp [xnbpack]

#ifdef __3DS__
#include <3ds.h>
namespace System::gc { void memLogLine(const char*); }
namespace plat { extern unsigned g_statDrawCalls, g_statIndices; extern u64 g_statSyncTicks, g_statAudioTicks, g_statMusicTicks, g_statMusicThreadTicks; extern unsigned g_statAudioVoices, g_statAudioBlocks, g_statUnderruns, g_statStarves, g_statStreamRate; extern u64 g_statStreamFrames; extern int g_mixThreadCore; }
#endif
#include <png.h>
#include <sys/stat.h>
#include <algorithm>
#include <cmath>
#include <csetjmp>
#include <cstdio>
#include <cstring>
#include <string>
#include <strings.h>
#include <unordered_map>
#include <vector>

#ifndef __3DS__
void perfMapSeqTick();   // runtime/perf_mapseq.cpp (host test hook)
#endif
namespace Microsoft::Xna::Framework {

using ::System::Array;
using ::System::Object;
using ::System::String;
using ::System::ToStr;

// ================================================================ math ToString & Matrix
String* Point::ToString() const {
    return String::Concat({String::New(u"{X:"), ToStr(X), String::New(u" Y:"), ToStr(Y), String::New(u"}")});
}

String* Vector2::ToString() const {
    return String::Concat({String::New(u"{X:"), ToStr(X), String::New(u" Y:"), ToStr(Y), String::New(u"}")});
}

String* Vector3::ToString() const {
    return String::Concat({String::New(u"{X:"), ToStr(X), String::New(u" Y:"), ToStr(Y), String::New(u" Z:"), ToStr(Z), String::New(u"}")});
}

String* Vector4::ToString() const {
    return String::Concat({String::New(u"{X:"), ToStr(X), String::New(u" Y:"), ToStr(Y), String::New(u" Z:"), ToStr(Z), String::New(u" W:"), ToStr(W), String::New(u"}")});
}

String* Rectangle::ToString() const {
    return String::Concat({
        String::New(u"{X:"), ToStr(X),
        String::New(u" Y:"), ToStr(Y),
        String::New(u" Width:"), ToStr(Width),
        String::New(u" Height:"), ToStr(Height),
        String::New(u"}")
    });
}

String* Color::ToString() const {
    return String::Concat({
        String::New(u"{R:"), ToStr((int32_t)R),
        String::New(u" G:"), ToStr((int32_t)G),
        String::New(u" B:"), ToStr((int32_t)B),
        String::New(u" A:"), ToStr((int32_t)A),
        String::New(u"}")
    });
}

Matrix Matrix::operator*(const Matrix& o) const {
    Matrix r;
    r.M11 = M11 * o.M11 + M12 * o.M21 + M13 * o.M31 + M14 * o.M41;
    r.M12 = M11 * o.M12 + M12 * o.M22 + M13 * o.M32 + M14 * o.M42;
    r.M13 = M11 * o.M13 + M12 * o.M23 + M13 * o.M33 + M14 * o.M43;
    r.M14 = M11 * o.M14 + M12 * o.M24 + M13 * o.M34 + M14 * o.M44;

    r.M21 = M21 * o.M11 + M22 * o.M21 + M23 * o.M31 + M24 * o.M41;
    r.M22 = M21 * o.M12 + M22 * o.M22 + M23 * o.M32 + M24 * o.M42;
    r.M23 = M21 * o.M13 + M22 * o.M23 + M23 * o.M33 + M24 * o.M43;
    r.M24 = M21 * o.M14 + M22 * o.M24 + M23 * o.M34 + M24 * o.M44;

    r.M31 = M31 * o.M11 + M32 * o.M21 + M33 * o.M31 + M34 * o.M41;
    r.M32 = M31 * o.M12 + M32 * o.M22 + M33 * o.M32 + M34 * o.M42;
    r.M33 = M31 * o.M13 + M32 * o.M23 + M33 * o.M33 + M34 * o.M43;
    r.M34 = M31 * o.M14 + M32 * o.M24 + M33 * o.M34 + M34 * o.M44;

    r.M41 = M41 * o.M11 + M42 * o.M21 + M43 * o.M31 + M44 * o.M41;
    r.M42 = M41 * o.M12 + M42 * o.M22 + M43 * o.M32 + M44 * o.M42;
    r.M43 = M41 * o.M13 + M42 * o.M23 + M43 * o.M33 + M44 * o.M43;
    r.M44 = M41 * o.M14 + M42 * o.M24 + M43 * o.M34 + M44 * o.M44;
    return r;
}

float MathHelper::WrapAngle(float a) {
    if (a > -Pi && a <= Pi) return a;
    a = std::fmod(a, TwoPi);
    if (a <= -Pi) return a + TwoPi;
    if (a > Pi) return a - TwoPi;
    return a;
}

// ================================================================ input
namespace Input {

Array<Keys>* KeyboardState::GetPressedKeys() const {
    std::vector<Keys> out;
    for (int i = 0; i < 4; i++) {
        uint64_t w = bits[i];
        while (w) {
            int bit = __builtin_ctzll(w);
            out.push_back((Keys)(i * 64 + bit));
            w &= w - 1;
        }
    }
    return Array<Keys>::From(std::move(out));
}

KeyboardState Keyboard::GetState() {
    const plat::Input& in = plat::input();
    KeyboardState ks;
    std::memcpy(ks.bits, in.keys, sizeof(ks.bits));
    return ks;
}

MouseState Mouse::GetState() {
    const plat::Input& in = plat::input();
    MouseState ms;
    ms.x = in.mouseX;
    ms.y = in.mouseY;
    ms.wheel = in.wheel;
    ms.l = in.mouseL ? ButtonState::Pressed : ButtonState::Released;
    ms.m = in.mouseM ? ButtonState::Pressed : ButtonState::Released;
    ms.r = in.mouseR ? ButtonState::Pressed : ButtonState::Released;
    return ms;
}

void GamePadState::computeMask() {
    if (!connected) { allMask = 0; return; }
    uint32_t mask = (uint32_t)buttons.b;
    if (dpad.u == ButtonState::Pressed) mask |= (uint32_t)Buttons::DPadUp;
    if (dpad.d == ButtonState::Pressed) mask |= (uint32_t)Buttons::DPadDown;
    if (dpad.l == ButtonState::Pressed) mask |= (uint32_t)Buttons::DPadLeft;
    if (dpad.r == ButtonState::Pressed) mask |= (uint32_t)Buttons::DPadRight;
    if (triggers.left > 0.5f) mask |= (uint32_t)Buttons::LeftTrigger;
    if (triggers.right > 0.5f) mask |= (uint32_t)Buttons::RightTrigger;
    if (sticks.left.X < -0.5f) mask |= (uint32_t)Buttons::LeftThumbstickLeft;
    if (sticks.left.X > 0.5f) mask |= (uint32_t)Buttons::LeftThumbstickRight;
    if (sticks.left.Y > 0.5f) mask |= (uint32_t)Buttons::LeftThumbstickUp;
    if (sticks.left.Y < -0.5f) mask |= (uint32_t)Buttons::LeftThumbstickDown;
    if (sticks.right.X < -0.5f) mask |= (uint32_t)Buttons::RightThumbstickLeft;
    if (sticks.right.X > 0.5f) mask |= (uint32_t)Buttons::RightThumbstickRight;
    if (sticks.right.Y > 0.5f) mask |= (uint32_t)Buttons::RightThumbstickUp;
    if (sticks.right.Y < -0.5f) mask |= (uint32_t)Buttons::RightThumbstickDown;
    allMask = mask;
}

GamePadState GamePad::GetState(int32_t index) {
    if (index != 0) return {};
    const plat::Input& in = plat::input();
    if (!in.padConnected) return {};
    GamePadState s;
    s.connected = true;
    s.sticks = GamePadThumbSticks({in.lx, in.ly}, {in.rx, in.ry});
    s.triggers = GamePadTriggers(in.lt, in.rt);
    s.buttons = GamePadButtons((Buttons)in.pad);
    s.dpad = GamePadDPad(
        (in.pad & (uint32_t)Buttons::DPadUp) ? ButtonState::Pressed : ButtonState::Released,
        (in.pad & (uint32_t)Buttons::DPadDown) ? ButtonState::Pressed : ButtonState::Released,
        (in.pad & (uint32_t)Buttons::DPadLeft) ? ButtonState::Pressed : ButtonState::Released,
        (in.pad & (uint32_t)Buttons::DPadRight) ? ButtonState::Pressed : ButtonState::Released
    );
    s.computeMask();
    return s;
}

} // namespace Input

// ================================================================ graphics
namespace Graphics {

// Static state presets (plain static storage so they are never null and never swept by GC)
static BlendState s_alphaBlend(Blend::One, Blend::InverseSourceAlpha);
static BlendState s_nonPremul(Blend::SourceAlpha, Blend::InverseSourceAlpha);
static BlendState s_opaque(Blend::One, Blend::Zero);
static BlendState s_additive(Blend::SourceAlpha, Blend::One);

BlendState* BlendState::AlphaBlend = &s_alphaBlend;
BlendState* BlendState::NonPremultiplied = &s_nonPremul;
BlendState* BlendState::Opaque = &s_opaque;
BlendState* BlendState::Additive = &s_additive;

static SamplerState s_pointClamp(TextureFilter::Point, TextureAddressMode::Clamp);
static SamplerState s_pointWrap(TextureFilter::Point, TextureAddressMode::Wrap);
static SamplerState s_linearClamp(TextureFilter::Linear, TextureAddressMode::Clamp);
static SamplerState s_linearWrap(TextureFilter::Linear, TextureAddressMode::Wrap);
static SamplerState s_anisoClamp(TextureFilter::Anisotropic, TextureAddressMode::Clamp);
static SamplerState s_anisoWrap(TextureFilter::Anisotropic, TextureAddressMode::Wrap);

SamplerState* SamplerState::PointClamp = &s_pointClamp;
SamplerState* SamplerState::PointWrap = &s_pointWrap;
SamplerState* SamplerState::LinearClamp = &s_linearClamp;
SamplerState* SamplerState::LinearWrap = &s_linearWrap;
SamplerState* SamplerState::AnisotropicClamp = &s_anisoClamp;
SamplerState* SamplerState::AnisotropicWrap = &s_anisoWrap;

static DepthStencilState s_dsDefault;
static DepthStencilState s_dsNone;
static DepthStencilState s_dsRead;

DepthStencilState* DepthStencilState::Default = &s_dsDefault;
DepthStencilState* DepthStencilState::None = &s_dsNone;
DepthStencilState* DepthStencilState::DepthRead = &s_dsRead;

static RasterizerState makeRaster(CullMode c) {
    RasterizerState r;
    r.cull = c;
    return r;
}
static RasterizerState s_cullNone = makeRaster(CullMode::None);
static RasterizerState s_cullCCW = makeRaster(CullMode::CullCounterClockwiseFace);
static RasterizerState s_cullCW = makeRaster(CullMode::CullClockwiseFace);

RasterizerState* RasterizerState::CullNone = &s_cullNone;
RasterizerState* RasterizerState::CullCounterClockwise = &s_cullCCW;
RasterizerState* RasterizerState::CullClockwise = &s_cullCW;

static plat::Factor mapFactor(Blend b) {
    switch (b) {
    case Blend::Zero: return plat::Factor::Zero;
    case Blend::One: return plat::Factor::One;
    case Blend::SourceColor: return plat::Factor::SrcColor;
    case Blend::InverseSourceColor: return plat::Factor::InvSrcColor;
    case Blend::SourceAlpha: return plat::Factor::SrcAlpha;
    case Blend::InverseSourceAlpha: return plat::Factor::InvSrcAlpha;
    case Blend::DestinationColor: return plat::Factor::DstColor;
    case Blend::InverseDestinationColor: return plat::Factor::InvDstColor;
    case Blend::DestinationAlpha: return plat::Factor::DstAlpha;
    case Blend::InverseDestinationAlpha: return plat::Factor::InvDstAlpha;
    case Blend::SourceAlphaSaturation: return plat::Factor::SrcAlpha;
    default: return plat::Factor::One;
    }
}

static plat::Op mapOp(BlendFunction f) {
    switch (f) {
    case BlendFunction::Add: return plat::Op::Add;
    case BlendFunction::Subtract: return plat::Op::Sub;
    case BlendFunction::ReverseSubtract: return plat::Op::RevSub;
    case BlendFunction::Min: return plat::Op::Min;
    case BlendFunction::Max: return plat::Op::Max;
    default: return plat::Op::Add;
    }
}

plat::Blend BlendState::toPlat() const {
    return {
        mapFactor(ColorSourceBlend),
        mapFactor(ColorDestinationBlend),
        mapFactor(AlphaSourceBlend),
        mapFactor(AlphaDestinationBlend),
        mapOp(ColorBlendFunction),
        mapOp(AlphaBlendFunction)
    };
}

// Default color processors (static Delegates, pinned via plain static storage)
static ::System::Delegate<void(Array<uint8_t>*)> makeZeroTransparent() {
    ::System::Delegate<void(Array<uint8_t>*)> d;
    d.fn = [](Array<uint8_t>* data) {
        if (!data) return;
        size_t n = data->data.size();
        uint8_t* p = data->data.data();
        for (size_t i = 0; i + 3 < n; i += 4) {
            if (p[i + 3] == 0) {
                p[i] = p[i + 1] = p[i + 2] = 0;
            }
        }
    };
    return d;
}

static ::System::Delegate<void(Array<uint8_t>*)> makePremultiplyAlpha() {
    ::System::Delegate<void(Array<uint8_t>*)> d;
    d.fn = [](Array<uint8_t>* data) {
        if (!data) return;
        size_t n = data->data.size();
        uint8_t* p = data->data.data();
        for (size_t i = 0; i + 3 < n; i += 4) {
            uint32_t a = p[i + 3];
            if (a == 0) {
                p[i] = p[i + 1] = p[i + 2] = 0;
            } else if (a < 255) {
                p[i + 0] = (uint8_t)((p[i + 0] * a + 127) / 255);
                p[i + 1] = (uint8_t)((p[i + 1] * a + 127) / 255);
                p[i + 2] = (uint8_t)((p[i + 2] * a + 127) / 255);
            }
        }
    };
    return d;
}

static ::System::Delegate<void(Array<uint8_t>*)> s_zeroTransparent = makeZeroTransparent();
static ::System::Delegate<void(Array<uint8_t>*)> s_premultiplyAlpha = makePremultiplyAlpha();

::System::Delegate<void(Array<uint8_t>*)>* DefaultColorProcessors::ZeroTransparentPixels = &s_zeroTransparent;
::System::Delegate<void(Array<uint8_t>*)>* DefaultColorProcessors::PremultiplyAlpha = &s_premultiplyAlpha;

// GraphicsDevice & Adapter
GraphicsDevice* GraphicsDevice::instance = nullptr;

static GraphicsDevice* ensureGraphicsDevice() {
    if (!GraphicsDevice::instance) {
        GraphicsDevice::instance = ::System::gc_new<GraphicsDevice>();
        ::System::gc::pin(static_cast<::System::Object*>(GraphicsDevice::instance));
    }
    return GraphicsDevice::instance;
}

GraphicsDevice* GraphicsResource::get_GraphicsDevice() {
    return GraphicsDevice::instance;
}

static GraphicsAdapter s_defaultAdapter;
static DisplayMode s_displayMode(400, 240);

GraphicsAdapter* GraphicsAdapter::get_DefaultAdapter() {
    return &s_defaultAdapter;
}

DisplayMode* GraphicsAdapter::get_CurrentDisplayMode() {
    int w = 0, h = 0;
    plat::screenSize(plat::Screen::Top, w, h);
    if (w > 0 && h > 0) {
        s_displayMode.w = w;
        s_displayMode.h = h;
    }
    return &s_displayMode;
}

// Texture2D & RenderTarget2D
Texture2D::Texture2D(GraphicsDevice*, int32_t w, int32_t h, bool, SurfaceFormat)
    : w(w), h(h) {
    if (w > 0 && h > 0) {
        tex = plat::texCreate(w, h, false);
    }
}

Texture2D::~Texture2D() {
    if (tex) {
        plat::texDestroy(tex);
        tex = nullptr;
    }
}

void Texture2D::Dispose() {
    if (tex) {
        plat::texDestroy(tex);
        tex = nullptr;
    }
    disposed = true;
}

void Texture2D::setPixels(const Rectangle& r, const uint8_t* rgba) {
    if (!tex || !rgba || r.Width <= 0 || r.Height <= 0) return;
    // A full upload replaces the whole image, so the storage can take the
    // native format that suits the new pixels (same rule as loaded textures).
    if (r.X == 0 && r.Y == 0 && r.Width == w && r.Height == h && plat::texFormat(tex) != plat::RawFormat::None) {
        auto fmt = (plat::RawFormat)texpack::chooseFormat(w, h, rgba);
        if (fmt != plat::texFormat(tex)) plat::texSetFormat(tex, fmt);
    }
    plat::texUpload(tex, r.X, r.Y, r.Width, r.Height, rgba);
}

void Texture2D::getPixels(const Rectangle& r, uint8_t* rgba) {
    if (!tex || !rgba || r.Width <= 0 || r.Height <= 0) return;
    plat::texDownload(tex, r.X, r.Y, r.Width, r.Height, rgba);
}

Texture2D* Texture2D::withFormat(int32_t w, int32_t h, uint8_t rawFormat) {
    auto* t = ::System::gc_new<Texture2D>();
    t->w = w;
    t->h = h;
    if (w > 0 && h > 0) t->tex = plat::texCreateFmt(w, h, (plat::RawFormat)rawFormat);
    return t;
}

Texture2D* Texture2D::fromPixels(int32_t w, int32_t h, const uint8_t* rgba, bool lowPriority) {
    if (!rgba || w <= 0 || h <= 0) return withFormat(w, h, 0);
    auto* t = withFormat(w, h, (uint8_t)texpack::chooseFormat(w, h, rgba, lowPriority));
    if (t->tex) plat::texUpload(t->tex, 0, 0, w, h, rgba);
    return t;
}

Texture2D* Texture2D::fromRGBA(int32_t w, int32_t h, std::vector<uint8_t>& rgba) {
    return fromPixels(w, h, rgba.size() >= (size_t)w * h * 4 ? rgba.data() : nullptr, false);
}

namespace {
struct PngMemReader {
    const uint8_t* data;
    size_t size;
    size_t pos;
};

void pngReadCallback(png_structp png_ptr, png_bytep out, png_size_t count) {
    auto* r = (PngMemReader*)png_get_io_ptr(png_ptr);
    if (!r || r->pos + count > r->size) {
        png_error(png_ptr, "unexpected end of PNG stream");
        return;
    }
    std::memcpy(out, r->data + r->pos, count);
    r->pos += count;
}

bool decodePngRGBA(const std::vector<uint8_t>& bytes, int32_t& outW, int32_t& outH, std::vector<uint8_t>& outRGBA) {
    if (bytes.size() < 8 || png_sig_cmp(bytes.data(), 0, 8) != 0) {
        return false;
    }
    png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    if (!png) return false;
    png_infop info = png_create_info_struct(png);
    if (!info) {
        png_destroy_read_struct(&png, nullptr, nullptr);
        return false;
    }
    if (setjmp(png_jmpbuf(png))) {
        png_destroy_read_struct(&png, &info, nullptr);
        return false;
    }

    PngMemReader reader{bytes.data(), bytes.size(), 0};
    png_set_read_fn(png, &reader, pngReadCallback);
#ifdef __3DS__
    // Assets are trusted and already in memory: skip the per-chunk CRC-32 and
    // zlib Adler-32 checks (pure CPU cost on the ARM11; output is unchanged).
    png_set_crc_action(png, PNG_CRC_QUIET_USE, PNG_CRC_QUIET_USE);
#if defined(PNG_SET_OPTION_SUPPORTED) && defined(PNG_IGNORE_ADLER32)
    png_set_option(png, PNG_IGNORE_ADLER32, PNG_OPTION_ON);
#endif
#endif
    png_read_info(png, info);

    png_uint_32 width = png_get_image_width(png, info);
    png_uint_32 height = png_get_image_height(png, info);
    png_byte colorType = png_get_color_type(png, info);
    png_byte bitDepth = png_get_bit_depth(png, info);

    if (bitDepth == 16) png_set_strip_16(png);
    if (colorType == PNG_COLOR_TYPE_PALETTE) png_set_palette_to_rgb(png);
    if (colorType == PNG_COLOR_TYPE_GRAY && bitDepth < 8) png_set_expand_gray_1_2_4_to_8(png);
    if (png_get_valid(png, info, PNG_INFO_tRNS)) png_set_tRNS_to_alpha(png);
    if (colorType == PNG_COLOR_TYPE_RGB || colorType == PNG_COLOR_TYPE_GRAY || colorType == PNG_COLOR_TYPE_PALETTE) {
        png_set_filler(png, 0xFF, PNG_FILLER_AFTER);
    }
    if (colorType == PNG_COLOR_TYPE_GRAY || colorType == PNG_COLOR_TYPE_GRAY_ALPHA) {
        png_set_gray_to_rgb(png);
    }
    png_read_update_info(png, info);

    outW = (int32_t)width;
    outH = (int32_t)height;
    png_size_t rowBytes = png_get_rowbytes(png, info);
    outRGBA.resize((size_t)height * rowBytes);
    std::vector<png_bytep> rows(height);
    for (png_uint_32 y = 0; y < height; y++) {
        rows[y] = outRGBA.data() + (size_t)y * rowBytes;
    }
    png_read_image(png, rows.data());
    png_read_end(png, nullptr);
    png_destroy_read_struct(&png, &info, nullptr);
    return true;
}
} // namespace

Texture2D* Texture2D::FromStream(GraphicsDevice* gd, ::System::IO::Stream* s) {
    return FromStream(gd, s, nullptr);
}

Texture2D* Texture2D::FromStream(GraphicsDevice* gd, ::System::IO::Stream* s, ::System::Delegate<void(Array<uint8_t>*)>* processor) {
    if (!s) throw ::System::gc_new<::System::ArgumentNullException>(String::New(u"stream"));
    std::vector<uint8_t> raw = s->readAll();
    int32_t w = 0, h = 0;
    std::vector<uint8_t> rgba;
    if (!decodePngRGBA(raw, w, h, rgba)) {
        throw ::System::gc_new<::System::InvalidOperationException>(String::New(u"Failed to decode PNG stream"));
    }
    if (processor) {
        Array<uint8_t>* arr = Array<uint8_t>::From(std::move(rgba));
        processor->Invoke(arr);
        return fromPixels(w, h, arr->data.size() >= (size_t)w * h * 4 ? arr->data.data() : nullptr, false);
    }
    return fromRGBA(w, h, rgba);
}

namespace {
// FromStream for a PNG whose asset path is known (format priority by path).
Texture2D* decodePngStream(::System::IO::Stream* s, const std::string& assetPath) {
    std::vector<uint8_t> raw = s->readAll();
    int32_t w = 0, h = 0;
    std::vector<uint8_t> rgba;
    if (!decodePngRGBA(raw, w, h, rgba)) {
        throw ::System::gc_new<::System::InvalidOperationException>(String::New(u"Failed to decode PNG stream"));
    }
    std::string key = texpack::normalizeKey(assetPath, plat::dataRoot() ? plat::dataRoot() : "");
    return Texture2D::fromPixels(w, h, rgba.data(), texpack::lowPriorityAsset(key));
}
} // namespace

Texture2D* Texture2D::FromStreamCached(GraphicsDevice* gd, ::System::IO::Stream* s, String* assetPath) {
    texpack::ScopedTimer timer(texpack::kTimePng);
    if (!s || !assetPath) return FromStream(gd, s, nullptr);
    const std::string path = assetPath->utf8();
    const texpack::Entry* e = texpack::find(path);
    if (!e || e->kind != texpack::kPng) {
        texpack::noteMiss();
        return decodePngStream(s, path);
    }
    // The pack is only a cache of this PNG, so it is used only while the file
    // still has the size it was built from. fstat instead of get_Length():
    // seeking a buffered stdio stream to its end makes newlib refill the
    // buffer, i.e. it reads from the SD card.
    int64_t len = -1;
    if (auto* fs = dynamic_cast<::System::IO::FileStream*>(s)) {
        struct stat st{};
        if (fs->f && ::fstat(fileno(fs->f), &st) == 0) len = (int64_t)st.st_size;
        // [lazyopen] not opened yet: trust the pack (install_3ds.sh builds it from
        // the same files), so a pack hit never opens the PNG (~95 ms each on the
        // console). The verify mode still opens and compares.
        else if (fs->lazy && !texpack::verifyEnabled()) len = (int64_t)e->srcSize;
    } else {
        len = s->get_Length();
    }
    if (len != (int64_t)e->srcSize) {
        texpack::noteStale();
        return decodePngStream(s, path);
    }
    if (texpack::verifyEnabled()) {
        // Test mode: decode the PNG as well and compare it with the pack entry.
        std::vector<uint8_t> raw = s->readAll();
        s->set_Position(0);
        int32_t pw = 0, ph = 0;
        std::vector<uint8_t> rgba;
        if (decodePngRGBA(raw, pw, ph, rgba)) {
            texpack::verifyAgainst(*e, pw, ph, rgba.data(), texpack::crc32(raw.data(), raw.size()));
        }
    }
    auto* t = withFormat(e->w, e->h, e->format);
    if (!t->tex) return t; // out of texture memory: same result as the PNG path
    if (texpack::fill(*e, t->tex)) return t;
    t->Dispose();
    return decodePngStream(s, path);
}

void Texture2D::LogTexturePackStats(const char* tag) {
    texpack::logStats(tag);
}

RenderTarget2D::RenderTarget2D(GraphicsDevice*, int32_t w, int32_t h) {
    this->w = w;
    this->h = h;
    if (w > 0 && h > 0) {
        tex = plat::texCreate(w, h, true);
        if (!tex) {
            std::fprintf(stderr, "[xna] RenderTarget2D(%dx%d) failed to allocate texture\n", w, h);
        }
    }
}

// EffectParameterCollection
EffectParameter* EffectParameterCollection::get_Item(String* name) {
    if (!params) {
        params = ::System::gc_new<::System::Collections::Generic::Dictionary<String*, EffectParameter*>>();
    }
    if (!name) name = String::get_Empty();
    EffectParameter* p = nullptr;
    if (!params->TryGetValue(name, p)) {
        p = ::System::gc_new<EffectParameter>();
        p->name = name;
        params->set_Item(name, p);
    }
    return p;
}

// GraphicsDevice
void GraphicsDevice::Clear(Color c) {
    plat::clear(c.R, c.G, c.B, c.A);
}

void GraphicsDevice::SetRenderTarget(RenderTarget2D* rt) {
    target = rt;
    plat::setTarget(rt ? rt->tex : nullptr);
    int vw = 0, vh = 0;
    if (rt) {
        vw = rt->w;
        vh = rt->h;
    } else if (pp && pp->bbw > 0 && pp->bbh > 0) {
        vw = pp->bbw;
        vh = pp->bbh;
    } else {
        plat::screenSize(vw, vh);
    }
    viewport = Viewport(0, 0, vw, vh);
    scissor = Rectangle(0, 0, vw, vh);
}

void GraphicsDevice::drawUserIndexed(PrimitiveType pt, const uint8_t* verts, size_t stride, int32_t nVerts, const int16_t* idx, int32_t nPrims) {
    if (!verts || !idx || nVerts <= 0 || nPrims <= 0) return;
    if (pt != PrimitiveType::TriangleList && pt != PrimitiveType::TriangleStrip) return;

    Texture2D* tex2d = textures ? dynamic_cast<Texture2D*>(textures->get_Item(0)) : nullptr;
    plat::Tex* ptTex = tex2d ? tex2d->tex : nullptr;
    float uvScaleX = tex2d ? (float)tex2d->w : 1.0f;
    float uvScaleY = tex2d ? (float)tex2d->h : 1.0f;

    std::vector<plat::Vtx> vtx((size_t)nVerts);
    for (int32_t i = 0; i < nVerts; i++) {
        const uint8_t* p = verts + (size_t)i * stride;
        plat::Vtx v{};
        std::memcpy(&v.x, p + 0, 4);
        std::memcpy(&v.y, p + 4, 4);
        if (stride == 36) {
            // DrawHelper_VertexPositionPositionColorTexture: Pos(8) + UV(8) + UpperLeft(8) + SrcSize(8) + Color(4)
            float u = 0, vv = 0;
            std::memcpy(&u, p + 8, 4);
            std::memcpy(&vv, p + 12, 4);
            v.u = u * uvScaleX;
            v.v = vv * uvScaleY;
            v.r = p[32]; v.g = p[33]; v.b = p[34]; v.a = p[35];
        } else if (stride == 24) {
            // VertexPositionColorTexture: Vector3 Pos(12) + Color(4) + Vector2 UV(8)
            float u = 0, vv = 0;
            v.r = p[12]; v.g = p[13]; v.b = p[14]; v.a = p[15];
            std::memcpy(&u, p + 16, 4);
            std::memcpy(&vv, p + 20, 4);
            v.u = u * uvScaleX;
            v.v = vv * uvScaleY;
        } else if (stride == 20) {
            // VertexPositionTexture: Vector3 Pos(12) + Vector2 UV(8)
            float u = 0, vv = 0;
            std::memcpy(&u, p + 12, 4);
            std::memcpy(&vv, p + 16, 4);
            v.u = u * uvScaleX;
            v.v = vv * uvScaleY;
            v.r = v.g = v.b = v.a = 255;
        } else if (stride == 16) {
            // VertexPositionColor: Vector3 Pos(12) + Color(4)
            v.r = p[12]; v.g = p[13]; v.b = p[14]; v.a = p[15];
        } else {
            v.r = v.g = v.b = v.a = 255;
        }
        vtx[(size_t)i] = v;
    }

    std::vector<uint16_t> indices;
    if (pt == PrimitiveType::TriangleList) {
        int32_t ni = nPrims * 3;
        indices.resize((size_t)ni);
        for (int32_t i = 0; i < ni; i++) indices[(size_t)i] = (uint16_t)idx[i];
    } else {
        indices.reserve((size_t)nPrims * 3);
        for (int32_t i = 0; i < nPrims; i++) {
            uint16_t a = (uint16_t)idx[i];
            uint16_t b = (uint16_t)idx[i + 1];
            uint16_t c = (uint16_t)idx[i + 2];
            if (i & 1) std::swap(b, c);
            indices.push_back(a);
            indices.push_back(b);
            indices.push_back(c);
        }
    }

    plat::setBlend(blend ? blend->toPlat() : BlendState::AlphaBlend->toPlat());
    SamplerState* ss = samplers ? samplers->get_Item(0) : nullptr;
    bool wrap = ss && (ss->AddressU == TextureAddressMode::Wrap || ss->AddressV == TextureAddressMode::Wrap);
    plat::setSampler(!ss || ss->Filter != TextureFilter::Point, wrap);
    bool scissorOn = raster && raster->scissor;
    plat::setScissor(scissorOn, scissor.X, scissor.Y, scissor.Width, scissor.Height);
    plat::drawTris(ptTex, vtx.data(), nVerts, indices.data(), (int)indices.size());
}

void GraphicsDevice::__trace() {
    ::System::gc_mark(blend);
    ::System::gc_mark(depth);
    ::System::gc_mark(raster);
    ::System::gc_mark(samplers);
    ::System::gc_mark(textures);
    ::System::gc_mark(pp);
    ::System::gc_mark(target);
    ::System::gc_mark(DeviceReset);
}

// SpriteFont
const SpriteFont::Glyph* SpriteFont::find(char16_t c) {
    if (!glyphs) return nullptr;
    int32_t i = glyphs->__find(c);
    if (i >= 0) {
        return &glyphs->slots[i].val;
    }
    if (defaultChar.HasValue) {
        int32_t d = glyphs->__find(defaultChar.Value);
        if (d >= 0) {
            return &glyphs->slots[d].val;
        }
    }
    return nullptr;
}

Vector2 SpriteFont::MeasureString(String* s) {
    if (!s || s->s.empty()) return {0.0f, 0.0f};
    float maxWidth = 0.0f;
    float offsetX = 0.0f;
    float offsetY = 0.0f;
    float finalLineHeight = (float)lineSpacing;
    bool firstOnLine = true;

    for (char16_t c : s->s) {
        if (c == u'\r') continue;
        if (c == u'\n') {
            offsetX = 0.0f;
            offsetY += (float)lineSpacing;
            finalLineHeight = (float)lineSpacing;
            firstOnLine = true;
            continue;
        }
        const Glyph* g = find(c);
        if (!g) continue;

        if (firstOnLine) {
            offsetX = std::max(g->LeftSideBearing, 0.0f);
            firstOnLine = false;
        } else {
            offsetX += spacing + g->LeftSideBearing;
        }
        offsetX += g->Width;
        float proposedWidth = offsetX + std::max(g->RightSideBearing, 0.0f);
        if (proposedWidth > maxWidth) maxWidth = proposedWidth;
        offsetX += g->RightSideBearing;
        if ((float)g->Cropping.Height > finalLineHeight) {
            finalLineHeight = (float)g->Cropping.Height;
        }
    }
    return {maxWidth, offsetY + finalLineHeight};
}

// SpriteBatch
//
// Deferred batches (the common case: sprites are drawn in submission order) append their
// four vertices straight to one array plus a list of texture runs, and each run becomes
// one plat::drawQuads call at End. Only the sorted modes keep per-sprite items.
namespace {
struct BatchItem {
    Texture2D* tex;
    float depth;
    plat::Vtx v[4];
};

struct BatchRun { Texture2D* tex; uint32_t quads; };

struct BatchBuffer {
    std::vector<plat::Vtx> verts;     // deferred: 4 per sprite; storage only grows
    size_t nverts = 0;
    std::vector<BatchRun> runs;       // deferred: consecutive sprites of one texture
    std::vector<BatchItem> items;     // sorted modes
    float currentDepth = 0.0f;
};

static std::unordered_map<SpriteBatch*, BatchBuffer> s_batches;

// The game draws thousands of sprites through very few SpriteBatch objects: keep the
// last lookup (unordered_map nodes are stable) instead of hashing per sprite.
static inline BatchBuffer& batchFor(SpriteBatch* sb) {
    static SpriteBatch* s_lastSb = nullptr;
    static BatchBuffer* s_lastBuf = nullptr;
    if (sb != s_lastSb) {
        s_lastBuf = &s_batches[sb];
        s_lastSb = sb;
    }
    return *s_lastBuf;
}

static void applySpriteBatchState(SpriteBatch* sb) {
    plat::setBlend(sb->blend ? sb->blend->toPlat() : BlendState::AlphaBlend->toPlat());
    bool linear = sb->sampler ? (sb->sampler->Filter != TextureFilter::Point) : true;
    bool wrap = sb->sampler && (sb->sampler->AddressU == TextureAddressMode::Wrap || sb->sampler->AddressV == TextureAddressMode::Wrap);
    plat::setSampler(linear, wrap);
    bool scissorOn = sb->raster ? sb->raster->scissor : false;
    if (sb->gd) {
        plat::setScissor(scissorOn, sb->gd->scissor.X, sb->gd->scissor.Y, sb->gd->scissor.Width, sb->gd->scissor.Height);
    } else {
        plat::setScissor(false, 0, 0, 0, 0);
    }
    int cm = 0;
    if (sb->effect && sb->effect->name) {
        const std::u16string& en = sb->effect->name->s;
        if (en == u"Shader/DamageShader") cm = 1;
        else if (en == u"Shader/ShockEffect") cm = 2;
    }
    plat::setColorMode(cm);
}

static void flushDeferred(BatchBuffer& buf) {
    const plat::Vtx* v = buf.verts.data();
    for (const BatchRun& r : buf.runs) {
        plat::drawQuads(r.tex->tex, v, (int)r.quads);
        v += (size_t)r.quads * 4;
    }
    buf.runs.clear();
    buf.nverts = 0;
}

static void flushBatchItems(std::vector<BatchItem>& items, SpriteSortMode sort) {
    if (items.empty()) return;

    if (sort == SpriteSortMode::Texture) {
        std::stable_sort(items.begin(), items.end(), [](const BatchItem& a, const BatchItem& b) {
            return a.tex < b.tex;
        });
    } else if (sort == SpriteSortMode::BackToFront) {
        std::stable_sort(items.begin(), items.end(), [](const BatchItem& a, const BatchItem& b) {
            return a.depth > b.depth;
        });
    } else if (sort == SpriteSortMode::FrontToBack) {
        std::stable_sort(items.begin(), items.end(), [](const BatchItem& a, const BatchItem& b) {
            return a.depth < b.depth;
        });
    }

    static std::vector<plat::Vtx> verts;

    size_t i = 0;
    while (i < items.size()) {
        Texture2D* tex = items[i].tex;
        size_t j = i + 1;
        while (j < items.size() && items[j].tex == tex && (j - i) < 8192) {
            j++;
        }
        size_t count = j - i;
        verts.resize(count * 4);
        for (size_t k = 0; k < count; k++) {
            std::memcpy(&verts[k * 4], items[i + k].v, sizeof(items[i + k].v));
        }
        plat::drawQuads(tex ? tex->tex : nullptr, verts.data(), (int)count);
        i = j;
    }
    items.clear();
}
} // namespace

void SpriteBatch::Begin(SpriteSortMode s, BlendState* b, SamplerState* ss, DepthStencilState*,
                        RasterizerState* r, Effect* e, Nullable<Matrix> m) {
    begun = true;
    sort = s;
    blend = b ? b : BlendState::AlphaBlend;
    sampler = ss ? ss : SamplerState::LinearClamp;
    raster = r ? r : RasterizerState::CullCounterClockwise;
    effect = e;
    hasTransform = m.HasValue;
    if (hasTransform) transform = m.Value;

    BatchBuffer& buf = batchFor(this);
    buf.items.clear();
    buf.runs.clear();
    buf.nverts = 0;
    buf.currentDepth = 0.0f;

    if (sort == SpriteSortMode::Immediate) {
        applySpriteBatchState(this);
    }
}

void SpriteBatch::End() {
    if (!begun) return;
    begun = false;
    BatchBuffer& buf = batchFor(this);
    if (sort == SpriteSortMode::Deferred) {
        if (!buf.runs.empty()) {
            applySpriteBatchState(this);
            flushDeferred(buf);
        }
    } else if (sort != SpriteSortMode::Immediate && !buf.items.empty()) {
        applySpriteBatchState(this);
        flushBatchItems(buf.items, sort);
    }
    buf.items.clear();
    plat::setColorMode(0);
}

void SpriteBatch::quad(Texture2D* t, float sx, float sy, float sw, float sh,
                       float x, float y, float w, float h, float ox, float oy, float rot, Color c, int fx) {
    if (!t || !t->tex) return;

    float uvScaleX = (t->texelW > 0.0f) ? (t->texelW * (float)t->w) : 1.0f;
    float uvScaleY = (t->texelH > 0.0f) ? (t->texelH * (float)t->h) : 1.0f;

    float u0 = sx * uvScaleX;
    float u1 = (sx + sw) * uvScaleX;
    float v0 = sy * uvScaleY;
    float v1 = (sy + sh) * uvScaleY;
    if (fx & (int)SpriteEffects::FlipHorizontally) std::swap(u0, u1);
    if (fx & (int)SpriteEffects::FlipVertically) std::swap(v0, v1);

    float dx0 = -ox;
    float dy0 = -oy;
    float dx1 = w - ox;
    float dy1 = h - oy;

    float x0, y0, x1, y1, x2, y2, x3, y3;
    if (rot == 0.0f) {
        x0 = x + dx0; y0 = y + dy0;
        x1 = x + dx1; y1 = y + dy0;
        x2 = x + dx0; y2 = y + dy1;
        x3 = x + dx1; y3 = y + dy1;
    } else {
        float cs = std::cos(rot);
        float sn = std::sin(rot);
        x0 = x + dx0 * cs - dy0 * sn; y0 = y + dx0 * sn + dy0 * cs;
        x1 = x + dx1 * cs - dy0 * sn; y1 = y + dx1 * sn + dy0 * cs;
        x2 = x + dx0 * cs - dy1 * sn; y2 = y + dx0 * sn + dy1 * cs;
        x3 = x + dx1 * cs - dy1 * sn; y3 = y + dx1 * sn + dy1 * cs;
    }

    if (hasTransform) {
        const float m11 = transform.M11, m12 = transform.M12, m21 = transform.M21, m22 = transform.M22;
        const float m41 = transform.M41, m42 = transform.M42;
        auto tr = [&](float& px, float& py) {
            float nx = px * m11 + py * m21 + m41;
            float ny = px * m12 + py * m22 + m42;
            px = nx; py = ny;
        };
        tr(x0, y0); tr(x1, y1); tr(x2, y2); tr(x3, y3);
    }

    // Cull sprites that are entirely outside of the current target (the game culls by map
    // cell only, so whole rows of sprites end up off screen). NaN coordinates never cull.
    if (gd) {
        float tw = 0.0f, th = 0.0f;
        if (gd->target) { tw = (float)gd->target->w; th = (float)gd->target->h; }
        else if (gd->pp) { tw = (float)gd->pp->bbw; th = (float)gd->pp->bbh; }
        if (tw > 0.0f && th > 0.0f) {
            float minX = std::min(std::min(x0, x1), std::min(x2, x3));
            float maxX = std::max(std::max(x0, x1), std::max(x2, x3));
            float minY = std::min(std::min(y0, y1), std::min(y2, y3));
            float maxY = std::max(std::max(y0, y1), std::max(y2, y3));
            if (maxX < 0.0f || minX > tw || maxY < 0.0f || minY > th) return;
        }
    }

    uint32_t rgba;
    {
        uint8_t cb[4] = {c.R, c.G, c.B, c.A};
        std::memcpy(&rgba, cb, 4);
    }
    auto put = [rgba](plat::Vtx& d, float px, float py, float u, float v) {
        d.x = px; d.y = py; d.u = u; d.v = v;
        std::memcpy(&d.r, &rgba, 4);
    };

    if (sort == SpriteSortMode::Deferred) {
        BatchBuffer& buf = batchFor(this);
        if (buf.nverts + 4 > buf.verts.size()) {
            buf.verts.resize(std::max<size_t>(256, buf.verts.size() * 2));
        }
        plat::Vtx* d = buf.verts.data() + buf.nverts;
        put(d[0], x0, y0, u0, v0);
        put(d[1], x1, y1, u1, v0);
        put(d[2], x2, y2, u0, v1);
        put(d[3], x3, y3, u1, v1);
        buf.nverts += 4;
        if (!buf.runs.empty() && buf.runs.back().tex == t) {
            buf.runs.back().quads++;
        } else {
            buf.runs.push_back({t, 1});
        }
        return;
    }

    BatchItem item;
    item.tex = t;
    put(item.v[0], x0, y0, u0, v0);
    put(item.v[1], x1, y1, u1, v0);
    put(item.v[2], x2, y2, u0, v1);
    put(item.v[3], x3, y3, u1, v1);

    if (sort == SpriteSortMode::Immediate) {
        plat::drawQuads(t->tex, item.v, 1);
        return;
    }

    BatchBuffer& buf = batchFor(this);
    item.depth = buf.currentDepth;
    buf.items.push_back(item);
}

static void srcRect(Texture2D* t, const Nullable<Rectangle>& src, float& sx, float& sy, float& sw, float& sh) {
    if (src.HasValue) {
        sx = (float)src.Value.X;
        sy = (float)src.Value.Y;
        sw = (float)src.Value.Width;
        sh = (float)src.Value.Height;
    } else {
        sx = 0.0f;
        sy = 0.0f;
        sw = (t->texelW > 0.0f) ? (1.0f / t->texelW) : (float)t->w;
        sh = (t->texelH > 0.0f) ? (1.0f / t->texelH) : (float)t->h;
    }
}

void SpriteBatch::Draw(Texture2D* t, Rectangle dst, Color c) {
    Draw(t, dst, Nullable<Rectangle>(), c, 0.0f, Vector2::get_Zero(), SpriteEffects::None, 0.0f);
}

void SpriteBatch::Draw(Texture2D* t, Rectangle dst, Nullable<Rectangle> src, Color c) {
    Draw(t, dst, src, c, 0.0f, Vector2::get_Zero(), SpriteEffects::None, 0.0f);
}

void SpriteBatch::Draw(Texture2D* t, Rectangle dst, Nullable<Rectangle> src, Color c,
                       float rot, Vector2 origin, SpriteEffects fx, float depth) {
    if (!t || !t->tex) return;
    float sx, sy, sw, sh;
    srcRect(t, src, sx, sy, sw, sh);
    if (sw == 0.0f || sh == 0.0f) return;
    float scaleX = (float)dst.Width / sw;
    float scaleY = (float)dst.Height / sh;
    if (sort != SpriteSortMode::Deferred) batchFor(this).currentDepth = depth;
    quad(t, sx, sy, sw, sh, (float)dst.X, (float)dst.Y, (float)dst.Width, (float)dst.Height,
         origin.X * scaleX, origin.Y * scaleY, rot, c, (int)fx);
}

void SpriteBatch::Draw(Texture2D* t, Vector2 pos, Color c) {
    Draw(t, pos, Nullable<Rectangle>(), c, 0.0f, Vector2::get_Zero(), Vector2::get_One(), SpriteEffects::None, 0.0f);
}

void SpriteBatch::Draw(Texture2D* t, Vector2 pos, Nullable<Rectangle> src, Color c) {
    Draw(t, pos, src, c, 0.0f, Vector2::get_Zero(), Vector2::get_One(), SpriteEffects::None, 0.0f);
}

void SpriteBatch::Draw(Texture2D* t, Vector2 pos, Nullable<Rectangle> src, Color c,
                       float rot, Vector2 origin, float scale, SpriteEffects fx, float depth) {
    Draw(t, pos, src, c, rot, origin, Vector2(scale, scale), fx, depth);
}

void SpriteBatch::Draw(Texture2D* t, Vector2 pos, Nullable<Rectangle> src, Color c,
                       float rot, Vector2 origin, Vector2 scale, SpriteEffects fx, float depth) {
    if (!t || !t->tex) return;
    float sx, sy, sw, sh;
    srcRect(t, src, sx, sy, sw, sh);
    if (sort != SpriteSortMode::Deferred) batchFor(this).currentDepth = depth;
    quad(t, sx, sy, sw, sh, pos.X, pos.Y, sw * scale.X, sh * scale.Y,
         origin.X * scale.X, origin.Y * scale.Y, rot, c, (int)fx);
}

void SpriteBatch::DrawString(SpriteFont* f, String* s, Vector2 pos, Color c) {
    DrawString(f, s, pos, c, 0.0f, Vector2::get_Zero(), Vector2::get_One(), SpriteEffects::None, 0.0f);
}

void SpriteBatch::DrawString(SpriteFont* f, String* s, Vector2 pos, Color c,
                             float rot, Vector2 origin, float scale, SpriteEffects fx, float depth) {
    DrawString(f, s, pos, c, rot, origin, Vector2(scale, scale), fx, depth);
}

void SpriteBatch::DrawString(SpriteFont* f, String* s, Vector2 pos, Color c,
                             float rot, Vector2 origin, Vector2 scale, SpriteEffects fx, float depth) {
    if (!f || !f->texture || !s || s->s.empty()) return;

    Vector2 textSize{};
    if (fx != SpriteEffects::None) {
        textSize = f->MeasureString(s);
    }

    float offsetX = 0.0f;
    float offsetY = 0.0f;
    bool firstOnLine = true;

    for (char16_t ch : s->s) {
        if (ch == u'\r') continue;
        if (ch == u'\n') {
            offsetX = 0.0f;
            offsetY += (float)f->lineSpacing;
            firstOnLine = true;
            continue;
        }
        const SpriteFont::Glyph* g = f->find(ch);
        if (!g) continue;

        if (firstOnLine) {
            offsetX = std::max(g->LeftSideBearing, 0.0f);
            firstOnLine = false;
        } else {
            offsetX += f->spacing + g->LeftSideBearing;
        }

        if (g->BoundsInTexture.Width > 0 && g->BoundsInTexture.Height > 0) {
            float gx = offsetX + (float)g->Cropping.X;
            float gy = offsetY + (float)g->Cropping.Y;
            if (((int)fx & (int)SpriteEffects::FlipHorizontally) != 0) {
                gx = textSize.X - gx - (float)g->BoundsInTexture.Width;
            }
            if (((int)fx & (int)SpriteEffects::FlipVertically) != 0) {
                gy = textSize.Y - gy - (float)g->BoundsInTexture.Height;
            }
            Vector2 glyphOrigin(origin.X - gx, origin.Y - gy);
            Draw(f->texture, pos, Nullable<Rectangle>(g->BoundsInTexture), c, rot, glyphOrigin, scale, fx, depth);
        }

        offsetX += g->Width + g->RightSideBearing;
    }
}

} // namespace Graphics

// ================================================================ audio
namespace Audio {

float SoundEffect::MasterVolume = 1.0f;

SoundEffectInstance* SoundEffect::CreateInstance() {
    auto* inst = ::System::gc_new<SoundEffectInstance>();
    inst->effect = this;
    return inst;
}

bool SoundEffect::Play() {
    return Play(1.0f, 0.0f, 0.0f);
}

bool SoundEffect::Play(float vol, float pitch, float pan) {
    if (!sound) return false;
    plat::Voice* v = plat::voicePlay(sound, vol * MasterVolume, pitch, pan, false);
    if (!v) return false;
    plat::voiceRelease(v);
    return true;
}

SoundEffect* SoundEffect::fromPCM(const uint8_t* data, size_t n, int32_t rate, int32_t channels,
                                  int32_t bits, int32_t loopStart, int32_t loopLen) {
    auto* se = ::System::gc_new<SoundEffect>();
    if (!data || n == 0 || rate <= 0 || channels <= 0) return se;

    int frames = 0;
#ifdef __3DS__
    // The HD sound effects are 48 kHz mono (~21 MB of PCM kept in the main
    // heap). Their Game Boy-style content survives 24 kHz fine, and halving the
    // rate frees ~10 MB, which map loads need (they spike >17 MB in one frame).
    if (bits == 16 && rate >= 44100) {
        size_t inFrames = n / (size_t)(channels * 2);
        size_t outFrames = inFrames / 2;
        if (outFrames > 0) {
            const int16_t* src = (const int16_t*)data;
            std::vector<int16_t> half(outFrames * (size_t)channels);
            for (size_t f = 0; f < outFrames; f++) {
                for (int c = 0; c < channels; c++) {
                    int32_t a = src[(2 * f) * channels + c];
                    int32_t b = src[(2 * f + 1) * channels + c];
                    half[f * channels + c] = (int16_t)((a + b) / 2);
                }
            }
            frames = (int)outFrames;
            se->sound = plat::soundCreate(half.data(), frames, channels, rate / 2, loopStart / 2, loopLen / 2);
            se->duration = ::System::TimeSpan::FromSeconds((double)inFrames / (double)rate);
        }
        return se;
    }
#endif
    if (bits == 16) {
        frames = (int)(n / (size_t)(channels * 2));
        if (frames > 0) {
            se->sound = plat::soundCreate((const int16_t*)data, frames, channels, rate, loopStart, loopLen);
        }
    } else if (bits == 8) {
        size_t samples = n;
        frames = (int)(samples / (size_t)channels);
        std::vector<int16_t> pcm(samples);
        for (size_t i = 0; i < samples; i++) {
            pcm[i] = (int16_t)(((int32_t)data[i] - 128) << 8);
        }
        if (frames > 0) {
            se->sound = plat::soundCreate(pcm.data(), frames, channels, rate, loopStart, loopLen);
        }
    } else if (bits == 32) {
        // 32-bit IEEE float PCM fallback
        size_t samples = n / 4;
        frames = (int)(samples / (size_t)channels);
        std::vector<int16_t> pcm(samples);
        for (size_t i = 0; i < samples; i++) {
            float f = 0.0f;
            std::memcpy(&f, data + i * 4, 4);
            f = std::max(-1.0f, std::min(1.0f, f));
            pcm[i] = (int16_t)(f * 32767.0f);
        }
        if (frames > 0) {
            se->sound = plat::soundCreate(pcm.data(), frames, channels, rate, loopStart, loopLen);
        }
    }

    if (frames > 0 && rate > 0) {
        se->duration = ::System::TimeSpan::FromSeconds((double)frames / (double)rate);
    }
    return se;
}

// `assetPath` is the content-relative asset name ("SoundEffects/D360-01-01").
// The sound stays compressed inside the pack; the platform mixer decodes it
// while it plays, so this costs no file I/O and no PCM memory.
SoundEffect* SoundEffect::fromPack(const char* contentDir, const char* assetPath) {
    static const char kDir[] = "SoundEffects/";
    const size_t dirLen = sizeof(kDir) - 1;
    if (!assetPath || ::strncasecmp(assetPath, kDir, dirLen) != 0) return nullptr;
    std::string name(assetPath + dirLen);
    if (name.size() > 4 && ::strcasecmp(name.c_str() + name.size() - 4, ".xnb") == 0) name.resize(name.size() - 4);
    if (name.empty() || name.find('/') != std::string::npos) return nullptr;

    const sfx::Loaded* l = sfx::find(contentDir, name.c_str());
    if (!l) return nullptr;
    plat::Sound* sound = plat::soundCreateEncoded(l->enc);
    if (!sound) return nullptr;

    auto* se = ::System::gc_new<SoundEffect>();
    se->sound = sound;
    // Same value the XNB path reports: its duration field, else original frames / rate.
    se->duration = l->durationMs > 0
        ? ::System::TimeSpan::FromMilliseconds((double)l->durationMs)
        : ::System::TimeSpan::FromSeconds((double)l->srcFrames / (double)l->srcRate);
    return se;
}

SoundEffect* SoundEffect::FromStream(::System::IO::Stream* s) {
    if (!s) throw ::System::gc_new<::System::ArgumentNullException>(String::New(u"stream"));
    std::vector<uint8_t> buf = s->readAll();
    auto rd16 = [&](size_t off) -> uint16_t { uint16_t v; std::memcpy(&v, buf.data() + off, 2); return v; };
    auto rd32 = [&](size_t off) -> uint32_t { uint32_t v; std::memcpy(&v, buf.data() + off, 4); return v; };

    if (buf.size() < 12 || std::memcmp(buf.data(), "RIFF", 4) != 0 || std::memcmp(buf.data() + 8, "WAVE", 4) != 0) {
        throw ::System::gc_new<::System::InvalidOperationException>(String::New(u"Invalid WAV stream"));
    }

    uint16_t fmtTag = 0, channels = 0, bits = 0;
    uint32_t rate = 0;
    const uint8_t* pcmPtr = nullptr;
    size_t pcmSize = 0;
    int32_t loopStart = 0, loopLen = 0;

    size_t pos = 12;
    while (pos + 8 <= buf.size()) {
        const uint8_t* id = buf.data() + pos;
        uint32_t sz = rd32(pos + 4);
        pos += 8;
        if (pos + sz > buf.size()) sz = (uint32_t)(buf.size() - pos);

        if (std::memcmp(id, "fmt ", 4) == 0 && sz >= 16) {
            fmtTag = rd16(pos + 0);
            channels = rd16(pos + 2);
            rate = rd32(pos + 4);
            bits = rd16(pos + 14);
        } else if (std::memcmp(id, "data", 4) == 0) {
            pcmPtr = buf.data() + pos;
            pcmSize = sz;
        }
        pos += sz + (sz & 1);
    }

    if (!pcmPtr || (fmtTag != 1 && fmtTag != 3)) {
        throw ::System::gc_new<::System::InvalidOperationException>(String::New(u"Unsupported WAV format"));
    }
    return fromPCM(pcmPtr, pcmSize, (int32_t)rate, (int32_t)channels, (int32_t)bits, loopStart, loopLen);
}

SoundEffectInstance::~SoundEffectInstance() {
    if (voice) {
        plat::voiceStop(voice);
        plat::voiceRelease(voice);
        voice = nullptr;
    }
}

void SoundEffectInstance::Dispose() {
    Stop();
}

void SoundEffectInstance::Play() {
    if (state == SoundState::Paused && voice) {
        Resume();
        return;
    }
    if (state == SoundState::Playing && voice && plat::voicePlaying(voice)) {
        return;
    }
    if (voice) {
        plat::voiceStop(voice);
        plat::voiceRelease(voice);
        voice = nullptr;
    }
    if (effect && effect->sound) {
        voice = plat::voicePlay(effect->sound, volume * SoundEffect::MasterVolume, pitch, pan, looped);
        state = voice ? SoundState::Playing : SoundState::Stopped;
    }
}

void SoundEffectInstance::Pause() {
    if (voice && state == SoundState::Playing) {
        plat::voicePause(voice, true);
        state = SoundState::Paused;
    }
}

void SoundEffectInstance::Resume() {
    if (voice && state == SoundState::Paused) {
        plat::voicePause(voice, false);
        state = SoundState::Playing;
    }
}

void SoundEffectInstance::Stop() {
    if (voice) {
        plat::voiceStop(voice);
        plat::voiceRelease(voice);
        voice = nullptr;
    }
    state = SoundState::Stopped;
}

void SoundEffectInstance::set_Volume(float v) {
    volume = v;
    if (auto* dyn = dynamic_cast<DynamicSoundEffectInstance*>(this)) {
        if (dyn->stream) plat::streamVolume(dyn->stream, volume * SoundEffect::MasterVolume);
        return;
    }
    if (voice) plat::voiceSet(voice, volume * SoundEffect::MasterVolume, pitch, pan);
}

void SoundEffectInstance::set_Pitch(float p) {
    pitch = p;
    if (voice) plat::voiceSet(voice, volume * SoundEffect::MasterVolume, pitch, pan);
}

SoundState SoundEffectInstance::get_State() {
    if (state == SoundState::Playing) {
        if (!voice || !plat::voicePlaying(voice)) {
            if (voice) {
                plat::voiceRelease(voice);
                voice = nullptr;
            }
            state = SoundState::Stopped;
        }
    }
    return state;
}

DynamicSoundEffectInstance::DynamicSoundEffectInstance(int32_t rate, AudioChannels ch)
    : rate(rate), channels((int32_t)ch) {
    stream = plat::streamCreate(rate, channels);
}

DynamicSoundEffectInstance::~DynamicSoundEffectInstance() {
    if (stream) {
        plat::streamDestroy(stream);
        stream = nullptr;
    }
}

void DynamicSoundEffectInstance::SubmitBuffer(Array<uint8_t>* buf, int32_t off, int32_t n) {
    if (!stream || !buf || off < 0 || n <= 0) return;
    if ((size_t)(off + n) > buf->data.size()) return;
    int frames = n / (channels * 2);
    if (frames > 0) {
        plat::streamSubmit(stream, (const int16_t*)(buf->data.data() + off), frames);
    }
}

int32_t DynamicSoundEffectInstance::get_PendingBufferCount() {
    return stream ? plat::streamPending(stream) : 0;
}

void DynamicSoundEffectInstance::Play() {
    if (!stream) return;
    plat::streamVolume(stream, volume * SoundEffect::MasterVolume);
    plat::streamPlay(stream, true);
    state = SoundState::Playing;
}

void DynamicSoundEffectInstance::Pause() {
    if (!stream) return;
    plat::streamPlay(stream, false);
    state = SoundState::Paused;
}

void DynamicSoundEffectInstance::Resume() {
    if (!stream) return;
    plat::streamPlay(stream, true);
    state = SoundState::Playing;
}

void DynamicSoundEffectInstance::Stop() {
    if (stream) {
        plat::streamPlay(stream, false);
        plat::streamClear(stream);
    }
    state = SoundState::Stopped;
}

} // namespace Audio

// ================================================================ content (.xnb)
namespace Content {

namespace {
// An XNB read with a gap: when the texture pack already holds an asset's texture,
// the pixel data is not read from the SD card at all. The buffer still has the
// full file size, with [gapBegin, gapEnd) left unread; if the parser ever touches
// that range anyway (asset or parser changed), the gap is read in on the spot,
// so parsing never sees missing bytes.
struct XnbLazyFile {
    std::string path;
    uint8_t* base = nullptr;
    size_t gapBegin = 0, gapEnd = 0;
    const texpack::Entry* entry = nullptr; // pack entry for this file, if any
    bool verify = false;                   // LADXHD_TEXPACK_VERIFY: file fully read, cross-check the pack

    bool hasGap() const { return gapEnd > gapBegin; }
    void fill() {
        size_t n = gapEnd - gapBegin;
        size_t got = 0;
        if (FILE* f = std::fopen(path.c_str(), "rb")) {
#ifdef __3DS__
            std::setvbuf(f, nullptr, _IONBF, 0);
#endif
            if (std::fseek(f, (long)gapBegin, SEEK_SET) == 0) got = std::fread(base + gapBegin, 1, n, f);
            std::fclose(f);
        }
        gapEnd = gapBegin;
        if (got != n) {
            throw ::System::gc_new<::System::IO::EndOfStreamException>(String::New(u"Unexpected end of XNB"));
        }
    }
};

struct XnbReader {
    const uint8_t* data;
    size_t size;
    size_t pos = 0;
    XnbLazyFile* lazy = nullptr;

    void need(size_t n) const {
        if (pos + n > size) {
            throw ::System::gc_new<::System::IO::EndOfStreamException>(String::New(u"Unexpected end of XNB"));
        }
        if (lazy && lazy->hasGap() && pos < lazy->gapEnd && pos + n > lazy->gapBegin) lazy->fill();
    }
    uint8_t u8() { need(1); return data[pos++]; }
    uint16_t u16() { need(2); uint16_t v; std::memcpy(&v, data + pos, 2); pos += 2; return v; }
    int16_t i16() { return (int16_t)u16(); }
    uint32_t u32() { need(4); uint32_t v; std::memcpy(&v, data + pos, 4); pos += 4; return v; }
    int32_t i32() { return (int32_t)u32(); }
    float f32() { need(4); float v; std::memcpy(&v, data + pos, 4); pos += 4; return v; }

    uint32_t read7Bit() {
        uint32_t val = 0;
        int shift = 0;
        for (;;) {
            uint8_t b = u8();
            val |= (uint32_t)(b & 0x7Fu) << shift;
            if (!(b & 0x80u)) return val;
            shift += 7;
        }
    }

    std::string readStr() {
        uint32_t n = read7Bit();
        need(n);
        std::string s((const char*)(data + pos), n);
        pos += n;
        return s;
    }

    char16_t readUtf8Char() {
        uint8_t b0 = u8();
        if (b0 < 0x80) return (char16_t)b0;
        if ((b0 & 0xE0) == 0xC0) {
            uint8_t b1 = u8();
            return (char16_t)(((b0 & 0x1F) << 6) | (b1 & 0x3F));
        }
        if ((b0 & 0xF0) == 0xE0) {
            uint8_t b1 = u8(), b2 = u8();
            return (char16_t)(((b0 & 0x0F) << 12) | ((b1 & 0x3F) << 6) | (b2 & 0x3F));
        }
        uint8_t b1 = u8(), b2 = u8(), b3 = u8();
        uint32_t cp = ((b0 & 0x07u) << 18) | ((b1 & 0x3Fu) << 12) | ((b2 & 0x3Fu) << 6) | (b3 & 0x3Fu);
        return (char16_t)(cp <= 0xFFFF ? cp : u'?');
    }
};

static void unpack565(uint16_t c, uint8_t& r, uint8_t& g, uint8_t& b) {
    uint8_t r5 = (c >> 11) & 0x1F, g6 = (c >> 5) & 0x3F, b5 = c & 0x1F;
    r = (uint8_t)((r5 << 3) | (r5 >> 2));
    g = (uint8_t)((g6 << 2) | (g6 >> 4));
    b = (uint8_t)((b5 << 3) | (b5 >> 2));
}

static void decodeDxtColor(const uint8_t* blk, uint8_t cols[4][4], bool dxt1) {
    uint16_t c0 = (uint16_t)(blk[0] | (blk[1] << 8));
    uint16_t c1 = (uint16_t)(blk[2] | (blk[3] << 8));
    unpack565(c0, cols[0][0], cols[0][1], cols[0][2]); cols[0][3] = 255;
    unpack565(c1, cols[1][0], cols[1][1], cols[1][2]); cols[1][3] = 255;
    if (!dxt1 || c0 > c1) {
        for (int i = 0; i < 3; i++) {
            cols[2][i] = (uint8_t)((2 * cols[0][i] + cols[1][i] + 1) / 3);
            cols[3][i] = (uint8_t)((cols[0][i] + 2 * cols[1][i] + 1) / 3);
        }
        cols[2][3] = 255;
        cols[3][3] = 255;
    } else {
        for (int i = 0; i < 3; i++) {
            cols[2][i] = (uint8_t)((cols[0][i] + cols[1][i]) / 2);
            cols[3][i] = 0;
        }
        cols[2][3] = 255;
        cols[3][3] = 0;
    }
}

static std::vector<uint8_t> decodeDxt(const uint8_t* src, uint32_t w, uint32_t h, int32_t fmt) {
    std::vector<uint8_t> rgba((size_t)w * h * 4, 0);
    uint32_t bw = (w + 3) / 4, bh = (h + 3) / 4;
    size_t step = (fmt == 4) ? 8 : 16;
    for (uint32_t by = 0; by < bh; by++) {
        for (uint32_t bx = 0; bx < bw; bx++) {
            const uint8_t* blk = src + ((size_t)by * bw + bx) * step;
            const uint8_t* cblk = (fmt == 4) ? blk : (blk + 8);
            uint8_t cols[4][4];
            decodeDxtColor(cblk, cols, fmt == 4);
            uint32_t cidx = (uint32_t)cblk[4] | ((uint32_t)cblk[5] << 8) | ((uint32_t)cblk[6] << 16) | ((uint32_t)cblk[7] << 24);
            uint8_t alphas[8]{};
            uint64_t aidx = 0;
            if (fmt == 6) {
                alphas[0] = blk[0]; alphas[1] = blk[1];
                if (alphas[0] > alphas[1]) {
                    for (int i = 0; i < 6; i++) alphas[2 + i] = (uint8_t)(((6 - i) * alphas[0] + (1 + i) * alphas[1] + 3) / 7);
                } else {
                    for (int i = 0; i < 4; i++) alphas[2 + i] = (uint8_t)(((4 - i) * alphas[0] + (1 + i) * alphas[1] + 2) / 5);
                    alphas[6] = 0; alphas[7] = 255;
                }
                for (int i = 0; i < 6; i++) aidx |= (uint64_t)blk[2 + i] << (i * 8);
            }
            for (uint32_t py = 0; py < 4; py++) {
                uint32_t y = by * 4 + py;
                for (uint32_t px = 0; px < 4; px++) {
                    uint32_t x = bx * 4 + px;
                    uint32_t p = py * 4 + px;
                    uint32_t ci = (cidx >> (p * 2)) & 3;
                    uint8_t a = cols[ci][3];
                    if (fmt == 5) {
                        uint8_t nibble = (blk[py * 2 + (px >> 1)] >> ((px & 1) * 4)) & 0x0F;
                        a = (uint8_t)(nibble * 17);
                    } else if (fmt == 6) {
                        a = alphas[(aidx >> (p * 3)) & 7];
                    }
                    if (x < w && y < h) {
                        size_t off = ((size_t)y * w + x) * 4;
                        rgba[off + 0] = cols[ci][0];
                        rgba[off + 1] = cols[ci][1];
                        rgba[off + 2] = cols[ci][2];
                        rgba[off + 3] = a;
                    }
                }
            }
        }
    }
    return rgba;
}

Graphics::Texture2D* readXnbTexture2D(XnbReader& r) {
    int32_t fmt = r.i32();
    uint32_t w = r.u32();
    uint32_t h = r.u32();
    int32_t mips = r.i32();
    if (fmt != 0 && fmt != 4 && fmt != 5 && fmt != 6) {
        throw ::System::gc_new<::System::NotSupportedException>(String::New(u"Unsupported XNB Texture2D surface format"));
    }
    uint32_t dataSize = r.u32();
    // Texture pack: the pixels were converted offline, so they are neither read
    // from the file (they sit in the reader's gap) nor converted here.
    if (const texpack::Entry* e = r.lazy ? r.lazy->entry : nullptr;
        e && e->kind == texpack::kXnbTexture && fmt == 0 && mips == 1 && w == e->w && h == e->h &&
        (uint64_t)dataSize == (uint64_t)w * h * 4 && r.pos == e->srcDataOff && r.pos + dataSize <= r.size) {
        bool gapIntact = r.lazy->hasGap() && r.lazy->gapBegin == r.pos && r.lazy->gapEnd == r.pos + dataSize;
        if (r.lazy->verify && !r.lazy->hasGap()) {
            texpack::verifyAgainst(*e, (int)w, (int)h, r.data + r.pos, texpack::crc32(r.data, r.size));
        }
        if (gapIntact || r.lazy->verify) {
            auto* t = Graphics::Texture2D::withFormat((int32_t)w, (int32_t)h, e->format);
            if (!t->tex || texpack::fill(*e, t->tex)) {
                r.pos += dataSize;
                return t;
            }
            t->Dispose();
        }
    }
    r.need(dataSize);
    std::vector<uint8_t> rgba;
    if (fmt == 0) {
        rgba.assign(r.data + r.pos, r.data + r.pos + dataSize);
    } else {
        rgba = decodeDxt(r.data + r.pos, w, h, fmt);
    }
    r.pos += dataSize;
    for (int32_t m = 1; m < mips; m++) {
        uint32_t msz = r.u32();
        r.need(msz);
        r.pos += msz;
    }
    return Graphics::Texture2D::fromRGBA((int32_t)w, (int32_t)h, rgba);
}

Graphics::SpriteFont* readXnbSpriteFont(XnbReader& r) {
    auto* sf = ::System::gc_new<Graphics::SpriteFont>();
    uint32_t texTid = r.read7Bit();
    if (texTid != 0) {
        sf->texture = readXnbTexture2D(r);
    }

    // List<Rectangle> glyphs
    r.read7Bit();
    uint32_t glyphCount = r.u32();
    std::vector<Rectangle> bounds(glyphCount);
    for (uint32_t i = 0; i < glyphCount; i++) {
        int32_t x = r.i32(), y = r.i32(), w = r.i32(), h = r.i32();
        bounds[i] = Rectangle(x, y, w, h);
    }

    // List<Rectangle> cropping
    r.read7Bit();
    uint32_t cropCount = r.u32();
    std::vector<Rectangle> crops(cropCount);
    for (uint32_t i = 0; i < cropCount; i++) {
        int32_t x = r.i32(), y = r.i32(), w = r.i32(), h = r.i32();
        crops[i] = Rectangle(x, y, w, h);
    }

    // List<char> characters
    r.read7Bit();
    uint32_t charCount = r.u32();
    std::vector<char16_t> chars(charCount);
    for (uint32_t i = 0; i < charCount; i++) {
        chars[i] = r.readUtf8Char();
    }

    sf->lineSpacing = r.i32();
    sf->spacing = r.f32();

    // List<Vector3> kerning
    r.read7Bit();
    uint32_t kernCount = r.u32();
    std::vector<Vector3> kerns(kernCount);
    for (uint32_t i = 0; i < kernCount; i++) {
        float x = r.f32(), y = r.f32(), z = r.f32();
        kerns[i] = Vector3(x, y, z);
    }

    uint8_t hasDefault = r.u8();
    if (hasDefault) {
        sf->defaultChar = Nullable<char16_t>(r.readUtf8Char());
    }

    sf->glyphs = ::System::gc_new<::System::Collections::Generic::Dictionary<char16_t, Graphics::SpriteFont::Glyph>>();
    uint32_t n = std::min({glyphCount, cropCount, charCount, kernCount});
    for (uint32_t i = 0; i < n; i++) {
        Graphics::SpriteFont::Glyph g;
        g.Character = chars[i];
        g.BoundsInTexture = bounds[i];
        g.Cropping = crops[i];
        g.LeftSideBearing = kerns[i].X;
        g.Width = kerns[i].Y;
        g.RightSideBearing = kerns[i].Z;
        g.WidthIncludingBearings = kerns[i].X + kerns[i].Y + kerns[i].Z;
        sf->glyphs->set_Item(g.Character, g);
    }
    sf->chars = ::System::gc_new<::System::Collections::ObjectModel::ReadOnlyCollection<char16_t>>(std::move(chars));
    return sf;
}

Audio::SoundEffect* readXnbSoundEffect(XnbReader& r) {
    uint32_t fmtSize = r.u32();
    r.need(fmtSize);
    size_t fmtStart = r.pos;
    uint16_t tag = r.u16();
    uint16_t ch = r.u16();
    uint32_t rate = r.u32();
    (void)r.u32(); // avgBytesPerSec
    (void)r.u16(); // blockAlign
    uint16_t bits = r.u16();
    r.pos = fmtStart + fmtSize;
    if (tag != 1 && tag != 3) {
        throw ::System::gc_new<::System::NotSupportedException>(String::New(u"Unsupported XNB SoundEffect format"));
    }

    uint32_t dataSize = r.u32();
    r.need(dataSize);
    const uint8_t* pcm = r.data + r.pos;
    r.pos += dataSize;

    int32_t loopStart = r.i32();
    int32_t loopLen = r.i32();
    int32_t durMs = r.i32();

    auto* se = Audio::SoundEffect::fromPCM(pcm, dataSize, (int32_t)rate, (int32_t)ch, (int32_t)bits, loopStart, loopLen);
    if (durMs > 0) {
        se->duration = ::System::TimeSpan::FromMilliseconds((double)durMs);
    }
    return se;
}

Graphics::Effect* readXnbEffect(XnbReader& r, String* assetName) {
    uint32_t sz = r.u32();
    r.need(sz);
    r.pos += sz;
    auto* eff = ::System::gc_new<Graphics::Effect>();
    eff->name = assetName;
    return eff;
}

::MonoGame::Extended::BitmapFonts::BitmapFont* readXnbBitmapFont(XnbReader& r) {
    int32_t texCount = r.i32();
    for (int32_t i = 0; i < texCount; i++) {
        (void)r.readStr();
    }
    (void)r.readStr(); // fontName
    (void)r.u16(); // original HD lineHeight; the embedded 16px face owns the metrics
    (void)r.u16(); // spacing
    (void)r.u16(); // unk
    return ::System::gc_new<::MonoGame::Extended::BitmapFonts::BitmapFont>();
}

std::string normalizeRelPath(const std::string& in) {
    std::string s = in;
    for (char& c : s) {
        if (c == '\\') c = '/';
    }
    while (!s.empty() && s[0] == '/') s.erase(s.begin());
    return s;
}

std::string joinPath(const std::string& a, const std::string& b) {
    if (a.empty()) return b;
    if (b.empty()) return a;
    if (a.back() == '/') return a + b;
    return a + "/" + b;
}

bool readFileBytes(const std::string& path, std::vector<uint8_t>& out) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return false;
#ifdef __3DS__
    // Unbuffered: the single fread below then becomes one read straight into
    // `out` instead of one 1 KB fs:USER IPC per KB (newlib's default buffer).
    std::setvbuf(f, nullptr, _IONBF, 0);
#endif
    std::fseek(f, 0, SEEK_END);
    long sz = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    if (sz <= 0) {
        std::fclose(f);
        return sz == 0;
    }
    out.resize((size_t)sz);
    size_t got = std::fread(out.data(), 1, (size_t)sz, f);
    std::fclose(f);
    out.resize(got);
    return got == (size_t)sz;
}

// readFileBytes for an XNB, minus the bytes the texture pack makes redundant.
// `assetRel` is the asset path relative to the data root ("Content/Menu/x.xnb").
bool readXnbFile(const std::string& path, const std::string& assetRel, std::vector<uint8_t>& out, XnbLazyFile& lazy) {
    lazy = XnbLazyFile{};
    const texpack::Entry* e = texpack::find(assetRel);
    // [xnbpack] maps.pak also carries the XNBs (tools/pack_maps.py): the whole file, or
    // ("XGAP") everything but the pixels textures.pak already has. No SD open at all.
    if (!texpack::verifyEnabled()) {
        std::vector<uint8_t> packed;
        if (::mappack::read(path, packed)) {
            auto rd = [&](size_t o) { return (uint32_t)packed[o] | ((uint32_t)packed[o + 1] << 8) | ((uint32_t)packed[o + 2] << 16) | ((uint32_t)packed[o + 3] << 24); };
            if (packed.size() >= 16 && std::memcmp(packed.data(), "XGAP", 4) == 0) {
                const size_t gapBegin = rd(4), gapLen = rd(8), srcSize = rd(12);
                const size_t gapEnd = gapBegin + gapLen;
                const size_t eGapEnd = !e ? 0 : (e->kind == texpack::kXnbHead ? (size_t)e->srcSize : (size_t)e->srcDataOff + (size_t)e->w * e->h * 4);
                if (e && e->kind != texpack::kPng && e->srcSize == srcSize && e->srcDataOff == gapBegin && eGapEnd == gapEnd &&
                    gapEnd <= srcSize && packed.size() == 16 + srcSize - gapLen) {
                    out.assign(srcSize, 0);
                    std::memcpy(out.data(), packed.data() + 16, gapBegin);
                    std::memcpy(out.data() + gapEnd, packed.data() + 16 + gapBegin, srcSize - gapEnd);
                    lazy.path = path;
                    lazy.base = out.data();
                    lazy.gapBegin = gapBegin;
                    lazy.gapEnd = gapEnd;
                    lazy.entry = e;
                    return true;
                }
                // pack and textures.pak disagree: read the file below
            } else if (!e || e->kind == texpack::kPng || e->srcSize != packed.size()) {
                out.swap(packed);   // whole file (no texture pack entry to honour)
                return true;
            }
        }
    }
    if (!e || e->kind == texpack::kPng) return readFileBytes(path, out);
    if (texpack::verifyEnabled()) {
        // Test mode: read everything so the pixels can be compared with the pack.
        if (!readFileBytes(path, out)) return false;
        if (out.size() == e->srcSize) {
            lazy.entry = e;
            lazy.verify = true;
        }
        return true;
    }

    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return false;
#ifdef __3DS__
    std::setvbuf(f, nullptr, _IONBF, 0);
#endif
    struct stat st{};
    size_t gapBegin = e->srcDataOff;
    size_t gapEnd = (e->kind == texpack::kXnbHead) ? (size_t)e->srcSize : gapBegin + (size_t)e->w * e->h * 4;
    if (::fstat(fileno(f), &st) != 0 || (uint64_t)st.st_size != e->srcSize || gapBegin > gapEnd || gapEnd > e->srcSize) {
        // Not the file the pack was built from: load it the normal way.
        std::fclose(f);
        texpack::noteStale();
        return readFileBytes(path, out);
    }
    // Two exact-size reads (head and tail); the gap stays zero-filled.
    out.assign((size_t)e->srcSize, 0);
    bool ok = gapBegin == 0 || std::fread(out.data(), 1, gapBegin, f) == gapBegin;
    size_t tail = out.size() - gapEnd;
    if (ok && tail > 0) {
        ok = std::fseek(f, (long)gapEnd, SEEK_SET) == 0 && std::fread(out.data() + gapEnd, 1, tail, f) == tail;
    }
    std::fclose(f);
    if (!ok) return readFileBytes(path, out);
    lazy.path = path;
    lazy.base = out.data();
    lazy.gapBegin = gapBegin;
    lazy.gapEnd = gapEnd;
    lazy.entry = e;
    return true;
}
} // namespace

Object* ContentManager::loadAsset(String* name, const std::type_info&) {
    if (!name) throw ::System::gc_new<::System::ArgumentNullException>(String::New(u"assetName"));

    std::string rel = normalizeRelPath(name->utf8());
    String* cacheKey = String::FromUtf8(rel);
    Object* cached = nullptr;
    if (cache && cache->TryGetValue(cacheKey, cached)) {
        return cached;
    }

    std::string xnbRel = rel;
    if (xnbRel.size() < 4 || xnbRel.compare(xnbRel.size() - 4, 4, ".xnb") != 0) {
        xnbRel += ".xnb";
    }

    std::string rootDir = RootDirectory ? normalizeRelPath(RootDirectory->utf8()) : std::string("Content");

    // Sound effects: served from SoundEffects.pack when it has them; otherwise
    // (no pack, or a sound it does not contain) the XNB below is loaded as before.
    if (Audio::SoundEffect* packed = Audio::SoundEffect::fromPack(rootDir.c_str(), rel.c_str())) {
        if (cache) cache->set_Item(cacheKey, packed);
        return packed;
    }

    const char* dr = plat::dataRoot();
    std::string base = dr ? std::string(dr) : std::string(".");
    std::string fullPath = joinPath(joinPath(base, rootDir), xnbRel);

    texpack::ScopedTimer timer(texpack::kTimeXnb);
    std::vector<uint8_t> bytes;
    XnbLazyFile lazy;
    if (!readXnbFile(fullPath, joinPath(rootDir, xnbRel), bytes, lazy)) {
        // Fallback: try relative to base directly
        std::string altPath = joinPath(base, xnbRel);
        if (!readFileBytes(altPath, bytes)) {
            throw ::System::gc_new<::System::IO::FileNotFoundException>(
                String::Concat(String::New(u"Could not load asset: "), String::FromUtf8(fullPath)));
        }
    }

    if (bytes.size() < 10 || bytes[0] != 'X' || bytes[1] != 'N' || bytes[2] != 'B') {
        // A stale/corrupt textures.pak or maps.pak can serve the wrong bytes. Retry the loose
        // file (as prepared on the SD) before failing, and name the asset when it really is bad.
        std::vector<uint8_t> loose;
        bool reread = readFileBytes(fullPath, loose);
        if (!reread) reread = readFileBytes(joinPath(base, xnbRel), loose);
        if (reread && loose.size() >= 10 && loose[0] == 'X' && loose[1] == 'N' && loose[2] == 'B') {
            bytes.swap(loose);
            lazy = XnbLazyFile{};
            std::fprintf(stderr, "[xnb] pack mismatch, reread %s after bad header\n", xnbRel.c_str());
        } else {
            std::fprintf(stderr, "[xnb] invalid header: %s (packed=%d loose=%d, first=%02x %02x %02x %02x)\n",
                         rel.c_str(), (int)bytes.size(), (int)loose.size(),
                         bytes.size() > 0 ? bytes[0] : 0, bytes.size() > 1 ? bytes[1] : 0,
                         bytes.size() > 2 ? bytes[2] : 0, bytes.size() > 3 ? bytes[3] : 0);
            throw ::System::gc_new<::System::IO::InvalidDataException>(
                String::Concat(String::New(u"Invalid XNB header: "), String::FromUtf8(rel)));
        }
    }

    uint8_t flags = bytes[5];
    if (flags & 0xC0u) {
        throw ::System::gc_new<::System::NotSupportedException>(String::New(u"Compressed XNB is not supported"));
    }

    XnbReader r{bytes.data(), bytes.size(), 10, (lazy.entry ? &lazy : nullptr)};
    uint32_t numReaders = r.read7Bit();
    std::vector<std::string> readers(numReaders);
    for (uint32_t i = 0; i < numReaders; i++) {
        readers[i] = r.readStr();
        (void)r.i32(); // reader version
    }
    (void)r.read7Bit(); // shared resource count

    uint32_t primaryTid = r.read7Bit();
    if (primaryTid == 0 || primaryTid > numReaders) {
        throw ::System::gc_new<::System::IO::InvalidDataException>(String::New(u"Invalid XNB primary reader id"));
    }
    const std::string& readerName = readers[primaryTid - 1];

    Object* asset = nullptr;
    if (readerName.find("Texture2DReader") != std::string::npos) {
        asset = readXnbTexture2D(r);
    } else if (readerName.find("SpriteFontReader") != std::string::npos) {
        asset = readXnbSpriteFont(r);
    } else if (readerName.find("SoundEffectReader") != std::string::npos) {
        asset = readXnbSoundEffect(r);
    } else if (readerName.find("EffectReader") != std::string::npos) {
        asset = readXnbEffect(r, cacheKey);
    } else if (readerName.find("BitmapFontContentReader") != std::string::npos) {
        asset = readXnbBitmapFont(r);
    } else {
        throw ::System::gc_new<::System::NotSupportedException>(
            String::Concat(String::New(u"Unsupported XNB reader: "), String::FromUtf8(readerName)));
    }

    if (cache) cache->set_Item(cacheKey, asset);
    return asset;
}

} // namespace Content

// ================================================================ game loop
void GameComponent::__trace() {
    ::System::gc_mark(game);
}

Rectangle GameWindow::get_ClientBounds() {
    if (Graphics::GraphicsDevice::instance && Graphics::GraphicsDevice::instance->pp &&
        Graphics::GraphicsDevice::instance->pp->bbw > 0 && Graphics::GraphicsDevice::instance->pp->bbh > 0) {
        return {0, 0, Graphics::GraphicsDevice::instance->pp->bbw, Graphics::GraphicsDevice::instance->pp->bbh};
    }
    int w = 400, h = 240;
    plat::screenSize(plat::Screen::Top, w, h);
    return {0, 0, w > 0 ? w : 400, h > 0 ? h : 240};
}

Game* Game::instance = nullptr;

Game::Game() {
    instance = this;
    ::System::gc::pin(static_cast<::System::Object*>(this));
    Graphics::ensureGraphicsDevice();
}

void Game::Initialize() {
    if (components && components->items) {
        for (int32_t i = 0; i < components->items->get_Count(); i++) {
            IGameComponent* c = components->items->get_Item(i);
            if (c) c->Initialize();
        }
    }
    LoadContent();
}

void Game::Update(GameTime* t) {
    if (components && components->items) {
        for (int32_t i = 0; i < components->items->get_Count(); i++) {
            IGameComponent* c = components->items->get_Item(i);
            if (!c) continue;
            if (auto* gcComp = dynamic_cast<GameComponent*>(c)) {
                if (!gcComp->enabled) continue;
            }
            if (auto* upd = dynamic_cast<IUpdateable*>(c)) {
                upd->Update(t);
            }
        }
    }
}

void (*g_testFrameHook)() = nullptr;   // optional per-frame test hook (see main.cpp)

void Game::Run() {
    auto* gd = Graphics::ensureGraphicsDevice();
    int initW = 400;
    int initH = 240;

    if (!plat::init(initW, initH)) {
        ::System::fatal("plat::init failed");
    }

    int realW = initW, realH = initH;
    plat::screenSize(plat::Screen::Top, realW, realH);
    if (realW <= 0) realW = initW;
    if (realH <= 0) realH = initH;

    if (gd->pp) {
        gd->pp->bbw = realW;
        gd->pp->bbh = realH;
    }
    gd->viewport = Graphics::Viewport(0, 0, realW, realH);
    gd->scissor = Rectangle(0, 0, realW, realH);

    Initialize();
    BeginRun();
    if (Activated) {
        Activated->Invoke(this, ::System::gc_new<::System::EventArgs>());
    }

    bool headlessStep = false;
    if (const char* mf = std::getenv("LADXHD_MAX_FRAMES")) {
        if (*mf && std::atoi(mf) > 0) headlessStep = true;
    }

    int64_t prevTicks = plat::ticks100ns();
    int64_t totalTicks = 0;

    while (!exitRequested && plat::pump()) {
        int64_t dt;
        if (headlessStep) {
            dt = targetElapsed.ticks > 0 ? targetElapsed.ticks : 166667;
        } else {
            int64_t now = plat::ticks100ns();
            dt = now - prevTicks;
            if (dt < 0) dt = 0;
            if (dt > 2500000) dt = 2500000;
            prevTicks = now;

            int64_t target = targetElapsed.ticks > 0 ? targetElapsed.ticks : 166667;
            static const bool s_noSleep = plat::tune("nosleep");
            if (!s_noSleep && dt < target) {
                int sleepMs = (int)((target - dt) / 10000);
                if (sleepMs > 0) plat::sleepMs(sleepMs);
                now = plat::ticks100ns();
                dt += std::max<int64_t>(0, now - prevTicks);
                prevTicks = now;
            }
        }

        totalTicks += dt;
        gameTime->elapsed = ::System::TimeSpan(dt);
        gameTime->total = ::System::TimeSpan(totalTicks);

#ifdef __3DS__
        // Frame profiler: averages over 120 frames go to memlog.txt as [perf].
        static uint64_t accUpd = 0, accDraw = 0, accBot = 0, accPresent = 0, maxFrame = 0;
        static unsigned accCalls = 0, accIdx = 0, accFrames = 0;
        uint64_t p0 = svcGetSystemTick();
        dual::update();
        if (g_testFrameHook) g_testFrameHook();
        Update(gameTime);
        uint64_t p1 = svcGetSystemTick(), p2 = p1, p3 = p1, p4 = p1;
        if (!exitRequested) {
            plat::setScreen(plat::Screen::Top);
            Draw(gameTime);
            dual::drawTop();
            p2 = svcGetSystemTick();
            plat::setScreen(plat::Screen::Bottom);
            dual::draw();
            p3 = svcGetSystemTick();
            plat::setScreen(plat::Screen::Top);
            plat::present();
            p4 = svcGetSystemTick();
        }
        static uint64_t accSync = 0;
        accSync += plat::g_statSyncTicks; plat::g_statSyncTicks = 0;
        accUpd += p1 - p0; accDraw += p2 - p1; accBot += p3 - p2; accPresent += p4 - p3;
        if (p4 - p0 > maxFrame) maxFrame = p4 - p0;
        accCalls += plat::g_statDrawCalls; accIdx += plat::g_statIndices;
        plat::g_statDrawCalls = 0; plat::g_statIndices = 0;
        if (++accFrames == 120) {
            auto ms = [](uint64_t t) { return (double)t / (double)CPU_TICKS_PER_MSEC; };
            char line[320];
            const unsigned ab = plat::g_statAudioBlocks ? plat::g_statAudioBlocks : 1u;
            std::snprintf(line, sizeof line,
                          "[perf] work=%.1f (upd=%.1f draw+bottom+present=%.1f) vsyncwait=%.1f bottom=%.1f present=%.1f max=%.1f ms/frame  calls=%u tris=%u /frame  audio=%.2f ms/frame (mixer %.2f ms/block, %.1f voices; music main %.2f ms/frame, music thread %.2f ms/frame off-core)",
                          ms(accUpd + accDraw + accBot + accPresent - accSync) / 120.0, ms(accUpd) / 120.0, ms(accDraw + accBot + accPresent - accSync) / 120.0, ms(accSync) / 120.0, ms(accBot) / 120.0, ms(accPresent) / 120.0,
                          ms(maxFrame), accCalls / 120u, accIdx / 360u,
                          ms(plat::g_statAudioTicks + plat::g_statMusicTicks) / 120.0, ms(plat::g_statAudioTicks) / ab, (double)plat::g_statAudioVoices / ab, ms(plat::g_statMusicTicks) / 120.0, ms(plat::g_statMusicThreadTicks) / 120.0);
            plat::g_statMusicTicks = 0; plat::g_statMusicThreadTicks = 0;
            plat::g_statAudioTicks = 0; plat::g_statAudioVoices = 0; plat::g_statAudioBlocks = 0;
            ::System::gc::memLogLine(line);
            {
                // Audio health: output underruns, music starvation, and music produced vs wall clock.
                static u64 lastTick = 0, lastFrames = 0, t0Tick = 0, t0Frames = 0;
                const u64 nowT = svcGetSystemTick();
                if (!t0Tick && plat::g_statStreamFrames) { t0Tick = nowT; t0Frames = plat::g_statStreamFrames; }
                const double wall = ms(nowT - lastTick), prod = (double)(plat::g_statStreamFrames - lastFrames) * 1000.0 / plat::g_statStreamRate;
                std::snprintf(line, sizeof line, "[audio] mixer=%s underruns=%u musicStarves=%u music produced %.0f ms in %.0f ms wall (total %.2f s in %.2f s) maxframe=%.0f ms",
                              plat::g_mixThreadCore >= 0 ? "thread" : "main", plat::g_statUnderruns, plat::g_statStarves, prod, lastTick ? wall : 0.0,
                              t0Tick ? (double)(plat::g_statStreamFrames - t0Frames) / plat::g_statStreamRate : 0.0, t0Tick ? ms(nowT - t0Tick) / 1000.0 : 0.0, ms(maxFrame));
                lastTick = nowT; lastFrames = plat::g_statStreamFrames;
                ::System::gc::memLogLine(line);
            }
#ifdef LADX_PROF_ZONES
            {
                char zl[600]; int n = std::snprintf(zl, sizeof zl, "[zones]");
                for (int z = 0; z < 24; ++z) {
                    if (plat::g_profCount[z]) n += std::snprintf(zl + n, sizeof zl - n, " z%d=%.2f/%u", z, ms(plat::g_profZone[z]) / 120.0, plat::g_profCount[z] / 120u);
                    plat::g_profZone[z] = 0; plat::g_profCount[z] = 0;
                }
                ::System::gc::memLogLine(zl);
            }
#endif
            accUpd = accDraw = accBot = accPresent = maxFrame = accSync = 0;
            accCalls = accIdx = accFrames = 0;
        }
#else
        // Host profiler (LADXHD_PERF=1): Update/Draw time and allocations per frame.
        static int hostPerf = -1;
        if (hostPerf < 0) { const char* e = std::getenv("LADXHD_PERF"); hostPerf = (e && *e && *e != '0') ? 1 : 0; }
        int64_t hp0 = hostPerf ? plat::ticks100ns() : 0;
        size_t ha0 = ::System::gc::totalAllocs();
        dual::update();
        if (g_testFrameHook) g_testFrameHook();
        ::perfMapSeqTick();
        Update(gameTime);
        int64_t hp1 = hostPerf ? plat::ticks100ns() : 0;
        size_t ha1 = ::System::gc::totalAllocs();
        if (!exitRequested) {
            plat::setScreen(plat::Screen::Top);
            Draw(gameTime);
            dual::drawTop();
            plat::setScreen(plat::Screen::Bottom);
            dual::draw();
            plat::setScreen(plat::Screen::Top);
            plat::present();
        }
        if (hostPerf) {
            static int64_t accU = 0, accD = 0, maxU = 0; static size_t accAU = 0, accAD = 0; static int n = 0, frame = 0;
            int64_t hp2 = plat::ticks100ns();
            size_t ha2 = ::System::gc::totalAllocs();
            ++frame;
            if (hp1 - hp0 > 500000) std::fprintf(stderr, "[perf] f=%d long update %.1f ms allocs=%u\n", frame, (hp1 - hp0) / 10000.0, (unsigned)(ha1 - ha0));
            else { accU += hp1 - hp0; if (hp1 - hp0 > maxU) maxU = hp1 - hp0; accD += hp2 - hp1; accAU += ha1 - ha0; accAD += ha2 - ha1; ++n; }
            if (frame % 120 == 0 && n > 0) {
                std::fprintf(stderr, "[perf] f=%d upd=%.3f (max %.3f) draw=%.3f ms/frame  allocs upd=%.1f draw=%.1f /frame  objs=%u\n", frame,
                             accU / 10000.0 / n, maxU / 10000.0, accD / 10000.0 / n, (double)accAU / n, (double)accAD / n, (unsigned)::System::gc::liveObjects());
                accU = accD = maxU = 0; accAU = accAD = 0; n = 0;
            }
        }
#endif
        { PROFZ(15); ::System::gc::maybeCollect(); }
    }

    ::System::IO::File::__flushDeferred();   // [perf-update] pending save writes
    if (Exiting) {
        Exiting->Invoke(this, ::System::gc_new<ExitingEventArgs>());
    }
    UnloadContent();
    plat::shutdown();
}

void Game::__trace() {
    ::System::gc_mark(components);
    ::System::gc_mark(services);
    ::System::gc_mark(content);
    ::System::gc_mark(window);
    ::System::gc_mark(gameTime);
    ::System::gc_mark(Activated);
    ::System::gc_mark(Deactivated);
    ::System::gc_mark(Exiting);
}

GraphicsDeviceManager::GraphicsDeviceManager(Game* g) : game(g) {
    device = Graphics::ensureGraphicsDevice();
}

void GraphicsDeviceManager::ApplyChanges() {
    if (!device) return;
    int topW = 400, topH = 240;
    plat::screenSize(plat::Screen::Top, topW, topH);
    if (topW <= 0) topW = 400;
    if (topH <= 0) topH = 240;
    prefW = topW;
    prefH = topH;
    if (device->pp) {
        device->pp->bbw = topW;
        device->pp->bbh = topH;
    }
    device->viewport = Graphics::Viewport(0, 0, topW, topH);
    device->scissor = Rectangle(0, 0, topW, topH);
}

} // namespace Microsoft::Xna::Framework
