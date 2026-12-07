// Microsoft.Xna.Framework (MonoGame 3.8) subset used by the game, on top of plat.h.
#pragma once
#include <concepts>
#include "system.h"
#include "plat.h"

namespace MonoGame::Extended { struct SizeF; }

namespace Microsoft::Xna::Framework {
using ::System::Object; using ::System::String; using ::System::Array; using ::System::Nullable;

struct Matrix;
struct Point {
    int32_t X = 0, Y = 0;
    Point() {}
    Point(int32_t x, int32_t y) : X(x), Y(y) {}
    explicit Point(int32_t v) : X(v), Y(v) {}
    static Point get_Zero() { return {}; }
    struct Vector2 ToVector2() const;
    bool operator==(const Point& o) const { return X == o.X && Y == o.Y; }
    bool operator!=(const Point& o) const { return !(*this == o); }
    Point operator+(const Point& o) const { return {X + o.X, Y + o.Y}; }
    Point operator-(const Point& o) const { return {X - o.X, Y - o.Y}; }
    Point operator*(const Point& o) const { return {X * o.X, Y * o.Y}; }
    Point operator/(const Point& o) const { return {X / o.X, Y / o.Y}; }
    String* ToString() const;
};
struct Vector2 {
    float X = 0, Y = 0;
    Vector2() {}
    Vector2(float x, float y) : X(x), Y(y) {}
    explicit Vector2(float v) : X(v), Y(v) {}
    explicit Vector2(const ::MonoGame::Extended::SizeF& s);
    static Vector2 get_Zero() { return {}; }
    static Vector2 get_One() { return {1, 1}; }
    static Vector2 get_UnitX() { return {1, 0}; }
    static Vector2 get_UnitY() { return {0, 1}; }
    float Length() const { return std::sqrt(X * X + Y * Y); }
    float LengthSquared() const { return X * X + Y * Y; }
    void Normalize() { float l = 1.0f / Length(); X *= l; Y *= l; }
    static Vector2 Normalize(Vector2 v) { v.Normalize(); return v; }
    Point ToPoint() const { return {(int32_t)X, (int32_t)Y}; }
    bool Equals(const Vector2& o) const { return X == o.X && Y == o.Y; }
    static float Distance(Vector2 a, Vector2 b) { return (a - b).Length(); }
    static float DistanceSquared(Vector2 a, Vector2 b) { return (a - b).LengthSquared(); }
    static float Dot(Vector2 a, Vector2 b) { return a.X * b.X + a.Y * b.Y; }
    static Vector2 Lerp(Vector2 a, Vector2 b, float t) { return {a.X + (b.X - a.X) * t, a.Y + (b.Y - a.Y) * t}; }
    static Vector2 Min(Vector2 a, Vector2 b) { return {std::min(a.X, b.X), std::min(a.Y, b.Y)}; }
    static Vector2 Max(Vector2 a, Vector2 b) { return {std::max(a.X, b.X), std::max(a.Y, b.Y)}; }
    static Vector2 Transform(Vector2 p, const Matrix& m);
    Vector2 operator-() const { return {-X, -Y}; }
    Vector2 operator+(const Vector2& o) const { return {X + o.X, Y + o.Y}; }
    Vector2 operator-(const Vector2& o) const { return {X - o.X, Y - o.Y}; }
    Vector2 operator*(const Vector2& o) const { return {X * o.X, Y * o.Y}; }
    Vector2 operator/(const Vector2& o) const { return {X / o.X, Y / o.Y}; }
    Vector2 operator*(float s) const { return {X * s, Y * s}; }
    Vector2 operator/(float s) const { return {X / s, Y / s}; }
    friend Vector2 operator*(float s, const Vector2& v) { return {v.X * s, v.Y * s}; }
    Vector2& operator+=(const Vector2& o) { X += o.X; Y += o.Y; return *this; }
    Vector2& operator-=(const Vector2& o) { X -= o.X; Y -= o.Y; return *this; }
    Vector2& operator*=(float s) { X *= s; Y *= s; return *this; }
    Vector2& operator*=(const Vector2& o) { X *= o.X; Y *= o.Y; return *this; }
    Vector2& operator/=(float s) { X /= s; Y /= s; return *this; }
    bool operator==(const Vector2& o) const { return X == o.X && Y == o.Y; }
    bool operator!=(const Vector2& o) const { return !(*this == o); }
    String* ToString() const;
};
inline Vector2 Point::ToVector2() const { return {(float)X, (float)Y}; }
struct Vector3 {
    float X = 0, Y = 0, Z = 0;
    Vector3() {}
    Vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    Vector3(Vector2 v, float z) : X(v.X), Y(v.Y), Z(z) {}
    explicit Vector3(float v) : X(v), Y(v), Z(v) {}
    static Vector3 get_Zero() { return {}; }
    static Vector3 get_One() { return {1, 1, 1}; }
    float Length() const { return std::sqrt(X * X + Y * Y + Z * Z); }
    float LengthSquared() const { return X * X + Y * Y + Z * Z; }
    void Normalize() { float l = 1.0f / Length(); X *= l; Y *= l; Z *= l; }
    static Vector3 Lerp(Vector3 a, Vector3 b, float t) { return {a.X + (b.X - a.X) * t, a.Y + (b.Y - a.Y) * t, a.Z + (b.Z - a.Z) * t}; }
    Vector3 operator-() const { return {-X, -Y, -Z}; }
    Vector3 operator+(const Vector3& o) const { return {X + o.X, Y + o.Y, Z + o.Z}; }
    Vector3 operator-(const Vector3& o) const { return {X - o.X, Y - o.Y, Z - o.Z}; }
    Vector3 operator*(float s) const { return {X * s, Y * s, Z * s}; }
    Vector3 operator/(float s) const { return {X / s, Y / s, Z / s}; }
    friend Vector3 operator*(float s, const Vector3& v) { return v * s; }
    Vector3& operator+=(const Vector3& o) { X += o.X; Y += o.Y; Z += o.Z; return *this; }
    Vector3& operator-=(const Vector3& o) { X -= o.X; Y -= o.Y; Z -= o.Z; return *this; }
    Vector3& operator*=(float s) { X *= s; Y *= s; Z *= s; return *this; }
    Vector3& operator/=(float s) { X /= s; Y /= s; Z /= s; return *this; }
    bool operator==(const Vector3& o) const { return X == o.X && Y == o.Y && Z == o.Z; }
    bool operator!=(const Vector3& o) const { return !(*this == o); }
    String* ToString() const;
};
struct Vector4 {
    float X = 0, Y = 0, Z = 0, W = 0;
    Vector4() {}
    Vector4(float x, float y, float z, float w) : X(x), Y(y), Z(z), W(w) {}
    bool operator==(const Vector4& o) const { return X == o.X && Y == o.Y && Z == o.Z && W == o.W; }
    bool operator!=(const Vector4& o) const { return !(*this == o); }
    Vector4 operator*(float s) const { return {X * s, Y * s, Z * s, W * s}; }
    Vector4& operator*=(float s) { X *= s; Y *= s; Z *= s; W *= s; return *this; }
    Vector4 operator+(const Vector4& o) const { return {X + o.X, Y + o.Y, Z + o.Z, W + o.W}; }
    String* ToString() const;
};
struct Rectangle {
    int32_t X = 0, Y = 0, Width = 0, Height = 0;
    Rectangle() {}
    Rectangle(int32_t x, int32_t y, int32_t w, int32_t h) : X(x), Y(y), Width(w), Height(h) {}
    Rectangle(Point p, Point s) : X(p.X), Y(p.Y), Width(s.X), Height(s.Y) {}
    static Rectangle get_Empty() { return {}; }
    int32_t get_Left() const { return X; }
    int32_t get_Right() const { return X + Width; }
    int32_t get_Top() const { return Y; }
    int32_t get_Bottom() const { return Y + Height; }
    Point get_Center() const { return {X + Width / 2, Y + Height / 2}; }
    Point get_Location() const { return {X, Y}; }
    void set_Location(Point p) { X = p.X; Y = p.Y; }
    Point get_Size() const { return {Width, Height}; }
    bool get_IsEmpty() const { return X == 0 && Y == 0 && Width == 0 && Height == 0; }
    bool Contains(int32_t x, int32_t y) const { return X <= x && x < X + Width && Y <= y && y < Y + Height; }
    bool Contains(float x, float y) const { return X <= x && x < X + Width && Y <= y && y < Y + Height; }
    bool Contains(Point p) const { return Contains(p.X, p.Y); }
    bool Contains(Vector2 p) const { return Contains(p.X, p.Y); }
    bool Contains(Rectangle r) const { return X <= r.X && r.X + r.Width <= X + Width && Y <= r.Y && r.Y + r.Height <= Y + Height; }
    bool Intersects(Rectangle r) const { return r.X < X + Width && X < r.X + r.Width && r.Y < Y + Height && Y < r.Y + r.Height; }
    void Offset(Point p) { X += p.X; Y += p.Y; }
    void Offset(int32_t x, int32_t y) { X += x; Y += y; }
    void Inflate(int32_t h, int32_t v) { X -= h; Y -= v; Width += 2 * h; Height += 2 * v; }
    static Rectangle Intersect(Rectangle a, Rectangle b) {
        if (!a.Intersects(b)) return {};
        int32_t r = std::min(a.X + a.Width, b.X + b.Width), l = std::max(a.X, b.X);
        int32_t bt = std::min(a.Y + a.Height, b.Y + b.Height), t = std::max(a.Y, b.Y);
        return {l, t, r - l, bt - t};
    }
    static Rectangle Union(Rectangle a, Rectangle b) {
        int32_t l = std::min(a.X, b.X), t = std::min(a.Y, b.Y);
        return {l, t, std::max(a.get_Right(), b.get_Right()) - l, std::max(a.get_Bottom(), b.get_Bottom()) - t};
    }
    bool operator==(const Rectangle& o) const { return X == o.X && Y == o.Y && Width == o.Width && Height == o.Height; }
    bool operator!=(const Rectangle& o) const { return !(*this == o); }
    String* ToString() const;
};
struct Color {
    uint8_t R = 0, G = 0, B = 0, A = 0;
    Color() {}
    template<std::integral R_, std::integral G_, std::integral B_>
    Color(R_ r, G_ g, B_ b) : R(clamp((int32_t)r)), G(clamp((int32_t)g)), B(clamp((int32_t)b)), A(255) {}
    template<std::integral R_, std::integral G_, std::integral B_, std::integral A_>
    Color(R_ r, G_ g, B_ b, A_ a) : R(clamp((int32_t)r)), G(clamp((int32_t)g)), B(clamp((int32_t)b)), A(clamp((int32_t)a)) {}
    Color(float r, float g, float b) : Color((int32_t)(r * 255 + .5f), (int32_t)(g * 255 + .5f), (int32_t)(b * 255 + .5f)) {}
    Color(float r, float g, float b, float a) : Color((int32_t)(r * 255 + .5f), (int32_t)(g * 255 + .5f), (int32_t)(b * 255 + .5f), (int32_t)(a * 255 + .5f)) {}
    Color(Color c, float a) : R(c.R), G(c.G), B(c.B), A(clamp((int32_t)(a * 255))) {}
    template<std::integral A_>
    Color(Color c, A_ a) : R(c.R), G(c.G), B(c.B), A(clamp((int32_t)a)) {}
    explicit Color(Vector4 v) : Color(v.X, v.Y, v.Z, v.W) {}
    explicit Color(Vector3 v) : Color(v.X, v.Y, v.Z) {}
    static uint8_t clamp(int32_t v) { return (uint8_t)(v < 0 ? 0 : v > 255 ? 255 : v); }
    uint8_t get_R() const { return R; } uint8_t get_G() const { return G; } uint8_t get_B() const { return B; } uint8_t get_A() const { return A; }
    void set_R(uint8_t v) { R = v; } void set_G(uint8_t v) { G = v; } void set_B(uint8_t v) { B = v; } void set_A(uint8_t v) { A = v; }
    uint32_t get_PackedValue() const { return R | (G << 8) | (B << 16) | ((uint32_t)A << 24); }
    Vector4 ToVector4() const { return {R / 255.f, G / 255.f, B / 255.f, A / 255.f}; }
    Vector3 ToVector3() const { return {R / 255.f, G / 255.f, B / 255.f}; }
    static Color Lerp(Color a, Color b, float t) {
        t = t < 0 ? 0 : t > 1 ? 1 : t;
        return Color((int32_t)(a.R + (b.R - a.R) * t), (int32_t)(a.G + (b.G - a.G) * t), (int32_t)(a.B + (b.B - a.B) * t), (int32_t)(a.A + (b.A - a.A) * t));
    }
    Color operator*(float s) const { return Color((int32_t)(R * s), (int32_t)(G * s), (int32_t)(B * s), (int32_t)(A * s)); }
    Color& operator*=(float s) { R = clamp((int32_t)(R * s)); G = clamp((int32_t)(G * s)); B = clamp((int32_t)(B * s)); A = clamp((int32_t)(A * s)); return *this; }
    friend Color operator*(float s, Color c) { return c * s; }
    bool operator==(const Color& o) const { return R == o.R && G == o.G && B == o.B && A == o.A; }
    bool operator!=(const Color& o) const { return !(*this == o); }
    String* ToString() const;
#define XNA_COLOR(N, r, g, b, a) static Color get_##N() { return Color((uint8_t)r, (uint8_t)g, (uint8_t)b, (uint8_t)a); }
    XNA_COLOR(Transparent, 0, 0, 0, 0) XNA_COLOR(AliceBlue, 240, 248, 255, 255) XNA_COLOR(Aqua, 0, 255, 255, 255)
    XNA_COLOR(Black, 0, 0, 0, 255) XNA_COLOR(Blue, 0, 0, 255, 255) XNA_COLOR(CadetBlue, 95, 158, 160, 255)
    XNA_COLOR(DarkBlue, 0, 0, 139, 255) XNA_COLOR(DarkRed, 139, 0, 0, 255) XNA_COLOR(DeepPink, 255, 20, 147, 255)
    XNA_COLOR(DodgerBlue, 30, 144, 255, 255) XNA_COLOR(Gray, 128, 128, 128, 255) XNA_COLOR(Green, 0, 128, 0, 255)
    XNA_COLOR(GreenYellow, 173, 255, 47, 255) XNA_COLOR(HotPink, 255, 105, 180, 255) XNA_COLOR(LightBlue, 173, 216, 230, 255)
    XNA_COLOR(LightGray, 211, 211, 211, 255) XNA_COLOR(Orange, 255, 165, 0, 255) XNA_COLOR(OrangeRed, 255, 69, 0, 255)
    XNA_COLOR(Pink, 255, 192, 203, 255) XNA_COLOR(Red, 255, 0, 0, 255) XNA_COLOR(Sienna, 160, 82, 45, 255)
    XNA_COLOR(White, 255, 255, 255, 255) XNA_COLOR(Yellow, 255, 255, 0, 255) XNA_COLOR(YellowGreen, 154, 205, 50, 255)
    XNA_COLOR(CornflowerBlue, 100, 149, 237, 255) XNA_COLOR(DarkGray, 169, 169, 169, 255) XNA_COLOR(Lime, 0, 255, 0, 255)
    XNA_COLOR(Purple, 128, 0, 128, 255) XNA_COLOR(Magenta, 255, 0, 255, 255) XNA_COLOR(Gold, 255, 215, 0, 255)
#undef XNA_COLOR
};
struct Matrix {
    float M11 = 1, M12 = 0, M13 = 0, M14 = 0, M21 = 0, M22 = 1, M23 = 0, M24 = 0,
          M31 = 0, M32 = 0, M33 = 1, M34 = 0, M41 = 0, M42 = 0, M43 = 0, M44 = 1;
    static Matrix get_Identity() { return {}; }
    static Matrix CreateScale(float s) { return CreateScale(s, s, s); }
    static Matrix CreateScale(float x, float y, float z) { Matrix m; m.M11 = x; m.M22 = y; m.M33 = z; return m; }
    static Matrix CreateScale(Vector3 v) { return CreateScale(v.X, v.Y, v.Z); }
    static Matrix CreateTranslation(float x, float y, float z) { Matrix m; m.M41 = x; m.M42 = y; m.M43 = z; return m; }
    static Matrix CreateTranslation(Vector3 v) { return CreateTranslation(v.X, v.Y, v.Z); }
    static Matrix CreateRotationZ(float r) { Matrix m; float c = std::cos(r), s = std::sin(r); m.M11 = c; m.M12 = s; m.M21 = -s; m.M22 = c; return m; }
    static Matrix CreateOrthographicOffCenter(float l, float r, float b, float t, float n, float f) {
        Matrix m; m.M11 = 2 / (r - l); m.M22 = 2 / (t - b); m.M33 = 1 / (n - f);
        m.M41 = (l + r) / (l - r); m.M42 = (t + b) / (b - t); m.M43 = n / (n - f); return m;
    }
    Matrix operator*(const Matrix& o) const;
    bool operator==(const Matrix& o) const { return std::memcmp(this, &o, sizeof(Matrix)) == 0; }
    bool operator!=(const Matrix& o) const { return !(*this == o); }
};
inline Vector2 Vector2::Transform(Vector2 p, const Matrix& m) { return {p.X * m.M11 + p.Y * m.M21 + m.M41, p.X * m.M12 + p.Y * m.M22 + m.M42}; }
struct MathHelper {
    static constexpr float Pi = 3.14159265f, TwoPi = 6.28318530f, PiOver2 = 1.57079633f, PiOver4 = 0.785398163f;
    static float Clamp(float v, float lo, float hi) { return v > hi ? hi : v < lo ? lo : v; }
    static int32_t Clamp(int32_t v, int32_t lo, int32_t hi) { return v > hi ? hi : v < lo ? lo : v; }
    static float Lerp(float a, float b, float t) { return a + (b - a) * t; }
    static float Max(float a, float b) { return a > b ? a : b; }
    static int32_t Max(int32_t a, int32_t b) { return a > b ? a : b; }
    static float Min(float a, float b) { return a < b ? a : b; }
    static int32_t Min(int32_t a, int32_t b) { return a < b ? a : b; }
    static float ToDegrees(float r) { return r * 57.2957795f; }
    static float ToRadians(float d) { return d * 0.0174532925f; }
    static float WrapAngle(float a);
};

struct GameTime : virtual Object {
    ::System::TimeSpan total, elapsed;
    ::System::TimeSpan get_TotalGameTime() const { return total; }
    ::System::TimeSpan get_ElapsedGameTime() const { return elapsed; }
    bool get_IsRunningSlowly() const { return false; }
};
struct ExitingEventArgs : ::System::EventArgs {};

// ---------------------------------------------------------------- input
namespace Input {
enum class ButtonState : int32_t { Released = 0, Pressed = 1 };
enum class Buttons : int32_t {
    None = 0, DPadUp = 1, DPadDown = 2, DPadLeft = 4, DPadRight = 8, Start = 16, Back = 32, LeftStick = 64, RightStick = 128,
    LeftShoulder = 256, RightShoulder = 512, BigButton = 2048, A = 4096, B = 8192, X = 16384, Y = 32768,
    LeftThumbstickLeft = 2097152, RightTrigger = 4194304, LeftTrigger = 8388608, RightThumbstickUp = 16777216,
    RightThumbstickDown = 33554432, RightThumbstickRight = 67108864, RightThumbstickLeft = 134217728,
    LeftThumbstickUp = 268435456, LeftThumbstickDown = 536870912, LeftThumbstickRight = 1073741824,
};
enum class Keys : int32_t {
    None = 0, Back = 8, Tab = 9, Enter = 13, Pause = 19, CapsLock = 20, Escape = 27, Space = 32, PageUp = 33, PageDown = 34,
    End = 35, Home = 36, Left = 37, Up = 38, Right = 39, Down = 40, Insert = 45, Delete = 46,
    D0 = 48, D1, D2, D3, D4, D5, D6, D7, D8, D9,
    A = 65, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
    NumPad0 = 96, NumPad1, NumPad2, NumPad3, NumPad4, NumPad5, NumPad6, NumPad7, NumPad8, NumPad9,
    Multiply = 106, Add = 107, Separator = 108, Subtract = 109, Decimal = 110, Divide = 111,
    F1 = 112, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
    LeftShift = 160, RightShift = 161, LeftControl = 162, RightControl = 163, LeftAlt = 164, RightAlt = 165,
    OemSemicolon = 186, OemPlus = 187, OemComma = 188, OemMinus = 189, OemPeriod = 190, OemQuestion = 191, OemTilde = 192,
};
struct KeyboardState {
    uint64_t bits[4] = {0, 0, 0, 0};
    bool IsKeyDown(Keys k) const { int i = (int)k; return i >= 0 && i < 256 && (bits[i >> 6] >> (i & 63)) & 1; }
    bool IsKeyUp(Keys k) const { return !IsKeyDown(k); }
    void set(Keys k) { int i = (int)k; if (i >= 0 && i < 256) bits[i >> 6] |= 1ull << (i & 63); }
    Array<Keys>* GetPressedKeys() const;
    bool operator==(const KeyboardState& o) const { return std::memcmp(bits, o.bits, sizeof bits) == 0; }
};
struct Keyboard { static KeyboardState GetState(); };
struct MouseState {
    int32_t x = 0, y = 0, wheel = 0; ButtonState l{}, m{}, r{};
    int32_t get_X() const { return x; } int32_t get_Y() const { return y; }
    Point get_Position() const { return {x, y}; }
    int32_t get_ScrollWheelValue() const { return wheel; }
    ButtonState get_LeftButton() const { return l; } ButtonState get_MiddleButton() const { return m; } ButtonState get_RightButton() const { return r; }
    bool operator==(const MouseState& o) const { return std::memcmp(this, &o, sizeof o) == 0; }
};
struct Mouse { static MouseState GetState(); static void SetPosition(int32_t, int32_t) {} };
struct GamePadThumbSticks {
    Vector2 left, right;
    GamePadThumbSticks() {}
    GamePadThumbSticks(Vector2 l, Vector2 r) : left(l), right(r) {}
    Vector2 get_Left() const { return left; } Vector2 get_Right() const { return right; }
    bool operator==(const GamePadThumbSticks& o) const { return left == o.left && right == o.right; }
};
struct GamePadTriggers {
    float left = 0, right = 0;
    GamePadTriggers() {}
    GamePadTriggers(float l, float r) : left(l), right(r) {}
    float get_Left() const { return left; } float get_Right() const { return right; }
    bool operator==(const GamePadTriggers& o) const { return left == o.left && right == o.right; }
};
struct GamePadButtons {
    Buttons b = Buttons::None;
    GamePadButtons() {}
    explicit GamePadButtons(Buttons v) : b(v) {}
    bool operator==(const GamePadButtons& o) const { return b == o.b; }
};
struct GamePadDPad {
    ButtonState u{}, d{}, l{}, r{};
    GamePadDPad() {}
    GamePadDPad(ButtonState up, ButtonState down, ButtonState left, ButtonState right) : u(up), d(down), l(left), r(right) {}
    ButtonState get_Up() const { return u; } ButtonState get_Down() const { return d; }
    ButtonState get_Left() const { return l; } ButtonState get_Right() const { return r; }
    bool operator==(const GamePadDPad& o) const { return u == o.u && d == o.d && l == o.l && r == o.r; }
};
struct GamePadState {
    GamePadThumbSticks sticks; GamePadTriggers triggers; GamePadButtons buttons; GamePadDPad dpad; bool connected = false;
    uint32_t allMask = 0;
    GamePadState() {}
    GamePadState(GamePadThumbSticks s, GamePadTriggers t, GamePadButtons b, GamePadDPad d) : sticks(s), triggers(t), buttons(b), dpad(d), connected(true) { computeMask(); }
    void computeMask();
    bool IsButtonDown(Buttons x) const { return connected && x != Buttons::None && (allMask & (uint32_t)x) == (uint32_t)x; }
    bool IsButtonUp(Buttons x) const { return !IsButtonDown(x); }
    GamePadThumbSticks get_ThumbSticks() const { return sticks; }
    GamePadTriggers get_Triggers() const { return triggers; }
    GamePadButtons get_Buttons() const { return buttons; }
    GamePadDPad get_DPad() const { return dpad; }
    bool get_IsConnected() const { return connected; }
    bool operator==(const GamePadState& o) const { return sticks == o.sticks && triggers == o.triggers && buttons == o.buttons && dpad == o.dpad && connected == o.connected; }
};
struct GamePad { static GamePadState GetState(int32_t index); static bool SetVibration(int32_t, float, float) { return false; } };
namespace Touch {
struct TouchPanel { };
}
}

// ---------------------------------------------------------------- graphics
namespace Graphics {
enum class SpriteSortMode : int32_t { Deferred = 0, Immediate = 1, Texture = 2, BackToFront = 3, FrontToBack = 4 };
enum class SpriteEffects : int32_t { None = 0, FlipHorizontally = 1, FlipVertically = 2 };
enum class Blend : int32_t { One, Zero, SourceColor, InverseSourceColor, SourceAlpha, InverseSourceAlpha, DestinationColor, InverseDestinationColor, DestinationAlpha, InverseDestinationAlpha, BlendFactor, InverseBlendFactor, SourceAlphaSaturation };
enum class BlendFunction : int32_t { Add, Subtract, ReverseSubtract, Min, Max };
enum class CullMode : int32_t { None, CullClockwiseFace, CullCounterClockwiseFace };
enum class DepthFormat : int32_t { None, Depth16, Depth24, Depth24Stencil8 };
enum class SurfaceFormat : int32_t { Color = 0 };
enum class RenderTargetUsage : int32_t { DiscardContents, PreserveContents, PlatformContents };
enum class GraphicsProfile : int32_t { Reach, HiDef };
enum class PrimitiveType : int32_t { TriangleList, TriangleStrip, LineList, LineStrip };
enum class VertexElementFormat : int32_t { Single, Vector2, Vector3, Vector4, Color };
enum class VertexElementUsage : int32_t { Position, Color, TextureCoordinate };
enum class TextureFilter : int32_t { Linear, Point, Anisotropic };
enum class TextureAddressMode : int32_t { Wrap, Clamp, Mirror };

struct GraphicsDevice;
struct GraphicsResource : virtual Object {
    bool disposed = false;
    GraphicsDevice* get_GraphicsDevice();
    bool get_IsDisposed() const { return disposed; }
    virtual void Dispose() { disposed = true; }
};
struct Texture : GraphicsResource {
    int32_t get_LevelCount() const { return 1; }
};
struct Texture2D : Texture {
    plat::Tex* tex = nullptr;
    int32_t w = 0, h = 0;
    float texelW = 0, texelH = 0;     // HdTexture scale hack: logical texel size
    Texture2D() {}
    Texture2D(GraphicsDevice*, int32_t w, int32_t h) : Texture2D(nullptr, w, h, false, SurfaceFormat::Color) {}
    Texture2D(GraphicsDevice*, int32_t w, int32_t h, bool mip, SurfaceFormat fmt);
    ~Texture2D();
    int32_t get_Width() const { return w; }
    int32_t get_Height() const { return h; }
    Rectangle get_Bounds() const { return {0, 0, w, h}; }
    void Dispose() override;
    void setPixels(const Rectangle& r, const uint8_t* rgba);
    void getPixels(const Rectangle& r, uint8_t* rgba);
    template<class T> void SetData(Array<T>* data) { SetData<T>(0, Nullable<Rectangle>(), data, 0, data->get_Length()); }
    template<class T> void SetData(Array<T>* data, int32_t start, int32_t count) { SetData<T>(0, Nullable<Rectangle>(), data, start, count); }
    template<class T> void SetData(int32_t level, Nullable<Rectangle> rect, Array<T>* data, int32_t start, int32_t count) {
        Rectangle r = rect.HasValue ? rect.Value : Rectangle(0, 0, w, h);
        setPixels(r, (const uint8_t*)(data->data.data() + start));
    }
    template<class T> void GetData(Array<T>* data) { GetData<T>(0, Nullable<Rectangle>(), data, 0, data->get_Length()); }
    template<class T> void GetData(Array<T>* data, int32_t start, int32_t count) { GetData<T>(0, Nullable<Rectangle>(), data, start, count); }
    template<class T> void GetData(int32_t level, Nullable<Rectangle> rect, Array<T>* data, int32_t start, int32_t count) {
        Rectangle r = rect.HasValue ? rect.Value : Rectangle(0, 0, w, h);
        getPixels(r, (uint8_t*)(data->data.data() + start));
    }
    static Texture2D* FromStream(GraphicsDevice* gd, ::System::IO::Stream* s);
    static Texture2D* FromStream(GraphicsDevice* gd, ::System::IO::Stream* s, ::System::Delegate<void(Array<uint8_t>*)>* processor);
    static Texture2D* fromRGBA(int32_t w, int32_t h, std::vector<uint8_t>& rgba);
    // Texture whose storage uses the native format picked for these pixels
    // (texpack::chooseFormat); `lowPriority` as in texpack::lowPriorityAsset.
    static Texture2D* fromPixels(int32_t w, int32_t h, const uint8_t* rgba, bool lowPriority);
    // Empty texture in a given plat::RawFormat (as uint8_t; 0 = default).
    static Texture2D* withFormat(int32_t w, int32_t h, uint8_t rawFormat);
    // FromStream for a PNG asset whose path is known: served from the pre-converted
    // texture pack (texpack.h) when it has an up-to-date entry, else decoded as usual.
    static Texture2D* FromStreamCached(GraphicsDevice* gd, ::System::IO::Stream* s, String* assetPath);
    static void LogTexturePackStats(const char* tag);
};
struct DefaultColorProcessors {
    static ::System::Delegate<void(Array<uint8_t>*)>* ZeroTransparentPixels;
    static ::System::Delegate<void(Array<uint8_t>*)>* PremultiplyAlpha;
};
struct RenderTarget2D : Texture2D {
    RenderTarget2D(GraphicsDevice* gd, int32_t w, int32_t h);
    RenderTarget2D(GraphicsDevice* gd, int32_t w, int32_t h, bool mip, SurfaceFormat f, DepthFormat d) : RenderTarget2D(gd, w, h) {}
    RenderTarget2D(GraphicsDevice* gd, int32_t w, int32_t h, bool mip, SurfaceFormat f, DepthFormat d, int32_t ms, RenderTargetUsage u) : RenderTarget2D(gd, w, h) {}
};

struct BlendState : GraphicsResource {
    Blend ColorSourceBlend = Blend::One, ColorDestinationBlend = Blend::Zero, AlphaSourceBlend = Blend::One, AlphaDestinationBlend = Blend::Zero;
    BlendFunction ColorBlendFunction = BlendFunction::Add, AlphaBlendFunction = BlendFunction::Add;
    BlendState() {}
    BlendState(Blend s, Blend d) : ColorSourceBlend(s), ColorDestinationBlend(d), AlphaSourceBlend(s), AlphaDestinationBlend(d) {}
    void set_ColorSourceBlend(Blend b) { ColorSourceBlend = b; } void set_ColorDestinationBlend(Blend b) { ColorDestinationBlend = b; }
    void set_AlphaSourceBlend(Blend b) { AlphaSourceBlend = b; } void set_AlphaDestinationBlend(Blend b) { AlphaDestinationBlend = b; }
    void set_ColorBlendFunction(BlendFunction f) { ColorBlendFunction = f; } void set_AlphaBlendFunction(BlendFunction f) { AlphaBlendFunction = f; }
    Blend get_ColorSourceBlend() { return ColorSourceBlend; }
    static BlendState* AlphaBlend; static BlendState* NonPremultiplied; static BlendState* Opaque; static BlendState* Additive;
    plat::Blend toPlat() const;
};
struct SamplerState : GraphicsResource {
    TextureFilter Filter = TextureFilter::Linear; TextureAddressMode AddressU = TextureAddressMode::Clamp, AddressV = TextureAddressMode::Clamp;
    SamplerState() {}
    SamplerState(TextureFilter f, TextureAddressMode a) : Filter(f), AddressU(a), AddressV(a) {}
    static SamplerState *PointClamp, *PointWrap, *LinearClamp, *LinearWrap, *AnisotropicClamp, *AnisotropicWrap;
};
struct DepthStencilState : GraphicsResource { static DepthStencilState *Default, *None, *DepthRead; };
struct RasterizerState : GraphicsResource {
    CullMode cull = CullMode::CullCounterClockwiseFace; bool scissor = false;
    void set_CullMode(CullMode c) { cull = c; } CullMode get_CullMode() { return cull; }
    void set_ScissorTestEnable(bool b) { scissor = b; } bool get_ScissorTestEnable() { return scissor; }
    static RasterizerState *CullNone, *CullCounterClockwise, *CullClockwise;
};
struct SamplerStateCollection : virtual Object {
    SamplerState* s[4] = {};
    SamplerState* get_Item(int32_t i) { return s[i & 3]; }
    void set_Item(int32_t i, SamplerState* v) { s[i & 3] = v; }
    void __trace() override { for (auto x : s) ::System::gc_mark(x); }
};
struct TextureCollection : virtual Object {
    Texture* t[8] = {};
    Texture* get_Item(int32_t i) { return t[i & 7]; }
    void set_Item(int32_t i, Texture* v) { t[i & 7] = v; }
    void __trace() override { for (auto x : t) ::System::gc_mark(x); }
};
struct Viewport {
    int32_t X = 0, Y = 0, Width = 0, Height = 0;
    Viewport() {}
    Viewport(int32_t x, int32_t y, int32_t w, int32_t h) : X(x), Y(y), Width(w), Height(h) {}
    int32_t get_Width() const { return Width; } int32_t get_Height() const { return Height; }
    int32_t get_X() const { return X; } int32_t get_Y() const { return Y; }
    Rectangle get_Bounds() const { return {X, Y, Width, Height}; }
    float get_AspectRatio() const { return Height ? (float)Width / Height : 0; }
};
struct PresentationParameters : virtual Object {
    int32_t bbw = 0, bbh = 0;
    int32_t get_BackBufferWidth() { return bbw; }
    int32_t get_BackBufferHeight() { return bbh; }
};
struct DisplayMode : virtual Object { int32_t w, h; DisplayMode(int32_t a, int32_t b) : w(a), h(b) {} int32_t get_Width() { return w; } int32_t get_Height() { return h; } };
struct GraphicsAdapter : virtual Object {
    static GraphicsAdapter* get_DefaultAdapter();
    DisplayMode* get_CurrentDisplayMode();
};
struct VertexElement {
    int32_t Offset = 0; VertexElementFormat Format{}; VertexElementUsage Usage{}; int32_t UsageIndex = 0;
    VertexElement() {}
    VertexElement(int32_t o, VertexElementFormat f, VertexElementUsage u, int32_t i) : Offset(o), Format(f), Usage(u), UsageIndex(i) {}
    bool operator==(const VertexElement& o) const { return Offset == o.Offset && Format == o.Format && Usage == o.Usage && UsageIndex == o.UsageIndex; }
};
struct VertexDeclaration : GraphicsResource {
    std::vector<VertexElement> elems;
    explicit VertexDeclaration(Array<VertexElement>* e) : elems(e->data) {}
};
struct IVertexType : virtual Object { virtual VertexDeclaration* get_VertexDeclaration() = 0; };

struct EffectParameter : virtual Object {
    String* name = nullptr;
    void SetValue(float) {}
    void SetValue(bool) {}
    template<std::integral I> requires (!std::same_as<I, bool>)
    void SetValue(I) {}
    void SetValue(Texture* t) { tex = t; }
    void SetValue(Matrix) {} void SetValue(Vector2) {} void SetValue(Vector3) {} void SetValue(Vector4) {}
    void SetValue(Array<float>*) {} void SetValue(Array<Vector2>*) {} void SetValue(Array<Vector4>*) {}
    float GetValueSingle() { return 0; }
    Texture* tex = nullptr;
    void __trace() override { ::System::gc_mark(name); ::System::gc_mark(tex); }
};
struct EffectParameterCollection : virtual Object {
    ::System::Collections::Generic::Dictionary<String*, EffectParameter*>* params = nullptr;
    EffectParameter* get_Item(String* name);
    void __trace() override { ::System::gc_mark(params); }
};
struct EffectPass : virtual Object { void Apply() {} };
struct EffectPassCollection : virtual Object {
    EffectPass* pass = ::System::gc_new<EffectPass>();
    EffectPass* get_Item(int32_t) { return pass; }
    int32_t get_Count() { return 1; }
    EffectPass** begin() { return &pass; }
    EffectPass** end() { return &pass + 1; }
    void __trace() override { ::System::gc_mark(pass); }
};
struct EffectTechnique : virtual Object {
    EffectPassCollection* passes = ::System::gc_new<EffectPassCollection>();
    EffectPassCollection* get_Passes() { return passes; }
    void __trace() override { ::System::gc_mark(passes); }
};
struct Effect : GraphicsResource {
    String* name = nullptr;
    EffectParameterCollection* params = ::System::gc_new<EffectParameterCollection>();
    EffectTechnique* tech = ::System::gc_new<EffectTechnique>();
    EffectParameterCollection* get_Parameters() { return params; }
    EffectTechnique* get_CurrentTechnique() { return tech; }
    void __trace() override { ::System::gc_mark(name); ::System::gc_mark(params); ::System::gc_mark(tech); }
};

struct GraphicsDevice : virtual Object {
    BlendState* blend = nullptr; DepthStencilState* depth = nullptr; RasterizerState* raster = nullptr;
    SamplerStateCollection* samplers = ::System::gc_new<SamplerStateCollection>();
    TextureCollection* textures = ::System::gc_new<TextureCollection>();
    PresentationParameters* pp = ::System::gc_new<PresentationParameters>();
    Rectangle scissor;
    Viewport viewport;
    RenderTarget2D* target = nullptr;
    ::System::Delegate<void(Object*, ::System::EventArgs*)>* DeviceReset = nullptr;
    static GraphicsDevice* instance;

    void Clear(Color c);
    void SetRenderTarget(RenderTarget2D* rt);
    BlendState* get_BlendState() { return blend; } void set_BlendState(BlendState* b) { blend = b; }
    DepthStencilState* get_DepthStencilState() { return depth; } void set_DepthStencilState(DepthStencilState* d) { depth = d; }
    RasterizerState* get_RasterizerState() { return raster; } void set_RasterizerState(RasterizerState* r) { raster = r; }
    SamplerStateCollection* get_SamplerStates() { return samplers; }
    TextureCollection* get_Textures() { return textures; }
    PresentationParameters* get_PresentationParameters() { return pp; }
    Rectangle get_ScissorRectangle() { return scissor; }
    void set_ScissorRectangle(Rectangle r) { scissor = r; }
    Viewport get_Viewport() { return viewport; }
    void set_Viewport(Viewport v) { viewport = v; }
    template<class T> void DrawUserIndexedPrimitives(PrimitiveType pt, Array<T>* verts, int32_t vOff, int32_t nVerts, Array<int16_t>* idx, int32_t iOff, int32_t nPrims) {
        drawUserIndexed(pt, (const uint8_t*)(verts->data.data() + vOff), sizeof(T), nVerts, idx->data.data() + iOff, nPrims);
    }
    void drawUserIndexed(PrimitiveType pt, const uint8_t* verts, size_t stride, int32_t nVerts, const int16_t* idx, int32_t nPrims);
    void __trace() override;
};

struct SpriteFont : virtual Object {
    struct Glyph {
        char16_t Character = 0;
        Rectangle BoundsInTexture, Cropping;
        float LeftSideBearing = 0, RightSideBearing = 0, Width = 0, WidthIncludingBearings = 0;
    };
    Texture2D* texture = nullptr;
    ::System::Collections::Generic::Dictionary<char16_t, Glyph>* glyphs = nullptr;
    ::System::Collections::ObjectModel::ReadOnlyCollection<char16_t>* chars = nullptr;
    int32_t lineSpacing = 0; float spacing = 0;
    Nullable<char16_t> defaultChar;
    Texture2D* get_Texture() { return texture; }
    ::System::Collections::Generic::Dictionary<char16_t, Glyph>* GetGlyphs() { return glyphs; }
    ::System::Collections::ObjectModel::ReadOnlyCollection<char16_t>* get_Characters() { return chars; }
    int32_t get_LineSpacing() { return lineSpacing; } void set_LineSpacing(int32_t v) { lineSpacing = v; }
    float get_Spacing() { return spacing; } void set_Spacing(float v) { spacing = v; }
    Nullable<char16_t> get_DefaultCharacter() { return defaultChar; } void set_DefaultCharacter(Nullable<char16_t> c) { defaultChar = c; }
    Vector2 MeasureString(String* s);
    const Glyph* find(char16_t c);
    void __trace() override { ::System::gc_mark(texture); ::System::gc_mark(glyphs); ::System::gc_mark(chars); }
};

using SpriteFont_Glyph = SpriteFont::Glyph;
struct SpriteBatch : GraphicsResource {
    GraphicsDevice* gd;
    bool begun = false;
    SpriteSortMode sort{}; BlendState* blend = nullptr; SamplerState* sampler = nullptr; RasterizerState* raster = nullptr; Effect* effect = nullptr;
    Matrix transform; bool hasTransform = false;
    explicit SpriteBatch(GraphicsDevice* g) : gd(g) {}
    SpriteBatch(GraphicsDevice* g, int32_t) : gd(g) {}
    void Begin(SpriteSortMode s = SpriteSortMode::Deferred, BlendState* b = nullptr, SamplerState* ss = nullptr, DepthStencilState* d = nullptr,
               RasterizerState* r = nullptr, Effect* e = nullptr, Nullable<Matrix> m = Nullable<Matrix>());
    void End();
    void Draw(Texture2D* t, Rectangle dst, Color c);
    void Draw(Texture2D* t, Rectangle dst, Nullable<Rectangle> src, Color c);
    void Draw(Texture2D* t, Rectangle dst, Nullable<Rectangle> src, Color c, float rot, Vector2 origin, SpriteEffects fx, float depth);
    void Draw(Texture2D* t, Vector2 pos, Color c);
    void Draw(Texture2D* t, Vector2 pos, Nullable<Rectangle> src, Color c);
    void Draw(Texture2D* t, Vector2 pos, Nullable<Rectangle> src, Color c, float rot, Vector2 origin, float scale, SpriteEffects fx, float depth);
    void Draw(Texture2D* t, Vector2 pos, Nullable<Rectangle> src, Color c, float rot, Vector2 origin, Vector2 scale, SpriteEffects fx, float depth);
    void DrawString(SpriteFont* f, String* s, Vector2 pos, Color c);
    void DrawString(SpriteFont* f, String* s, Vector2 pos, Color c, float rot, Vector2 origin, float scale, SpriteEffects fx, float depth);
    void DrawString(SpriteFont* f, String* s, Vector2 pos, Color c, float rot, Vector2 origin, Vector2 scale, SpriteEffects fx, float depth);
    // core: quad with source rect in texels, destination as position + size, rotated around origin
    void quad(Texture2D* t, float sx, float sy, float sw, float sh, float x, float y, float w, float h, float ox, float oy, float rot, Color c, int fx);
    void __trace() override { ::System::gc_mark(gd); ::System::gc_mark(blend); ::System::gc_mark(sampler); ::System::gc_mark(raster); ::System::gc_mark(effect); }
};
} // namespace Graphics

// ---------------------------------------------------------------- audio
namespace Audio {
enum class SoundState : int32_t { Playing, Paused, Stopped };
enum class AudioChannels : int32_t { Mono = 1, Stereo = 2 };
struct SoundEffect;
struct SoundEffectInstance : virtual ::System::IDisposable {
    SoundEffect* effect = nullptr;
    plat::Voice* voice = nullptr;
    bool looped = false; float volume = 1, pitch = 0, pan = 0;
    SoundState state = SoundState::Stopped;
    virtual void Play(); virtual void Pause(); virtual void Resume(); virtual void Stop();
    void Stop(bool) { Stop(); }
    void Dispose() override;
    ~SoundEffectInstance();
    bool get_IsLooped() { return looped; } void set_IsLooped(bool b) { looped = b; }
    float get_Volume() { return volume; } void set_Volume(float v);
    float get_Pitch() { return pitch; } void set_Pitch(float p);
    float get_Pan() { return pan; } void set_Pan(float p) { pan = p; }
    virtual SoundState get_State();
    void __trace() override { ::System::gc_mark(effect); }
};
struct SoundEffect : virtual ::System::IDisposable {
    plat::Sound* sound = nullptr;
    ::System::TimeSpan duration;
    SoundEffectInstance* CreateInstance();
    bool Play();
    bool Play(float vol, float pitch, float pan);
    ::System::TimeSpan get_Duration() { return duration; }
    static SoundEffect* FromStream(::System::IO::Stream* s);
    static SoundEffect* fromPCM(const uint8_t* data, size_t n, int32_t rate, int32_t channels, int32_t bits, int32_t loopStart, int32_t loopLen);
    // From the pre-converted sound effect pack (sfxpack.h); nullptr when the pack or the sound is missing.
    static SoundEffect* fromPack(const char* contentDir, const char* assetPath);
    void Dispose() override {}
    static float MasterVolume;
};
struct DynamicSoundEffectInstance : SoundEffectInstance {
    plat::Stream* stream = nullptr;
    int32_t rate, channels;
    DynamicSoundEffectInstance(int32_t rate, AudioChannels ch);
    ~DynamicSoundEffectInstance();
    void SubmitBuffer(Array<uint8_t>* buf) { SubmitBuffer(buf, 0, buf->get_Length()); }
    void SubmitBuffer(Array<uint8_t>* buf, int32_t off, int32_t n);
    int32_t get_PendingBufferCount();
    void Play() override; void Pause() override; void Resume() override; void Stop() override;
    SoundState get_State() override { return state; }
    ::System::Delegate<void(Object*, ::System::EventArgs*)>* BufferNeeded = nullptr;
};
}

// ---------------------------------------------------------------- content
namespace Content {
struct ContentManager : virtual ::System::IDisposable {
    String* RootDirectory = nullptr;
    ::System::Collections::Generic::Dictionary<String*, Object*>* cache = ::System::gc_new<::System::Collections::Generic::Dictionary<String*, Object*>>();
    ContentManager() {}
    String* get_RootDirectory() { return RootDirectory; }
    void set_RootDirectory(String* s) { RootDirectory = s; }
    Object* loadAsset(String* name, const std::type_info& want);
    template<class T> T Load(String* name) { return ::System::cast<std::remove_pointer_t<T>>(loadAsset(name, typeid(std::remove_pointer_t<T>))); }
    void Unload() { cache->Clear(); }
    void Dispose() override {}
    void __trace() override { ::System::gc_mark(RootDirectory); ::System::gc_mark(cache); }
};
}

// ---------------------------------------------------------------- game
struct Game;
struct IGameComponent : virtual Object { virtual void Initialize() = 0; };
struct IUpdateable : virtual Object { virtual void Update(GameTime* t) = 0; };
struct GameComponent : virtual IGameComponent, virtual IUpdateable, virtual ::System::IDisposable {
    Game* game = nullptr; bool enabled = true;
    GameComponent() {}
    explicit GameComponent(Game* g) : game(g) {}
    GameComponent* __ctor(Game* g) { game = g; return this; }
    void Initialize() override {}
    void Update(GameTime* t) override {}
    Game* get_Game() { return game; }
    bool get_Enabled() { return enabled; } void set_Enabled(bool b) { enabled = b; }
    void Dispose() override {}
    void __trace() override;
};
struct GameComponentCollection : virtual Object {
    ::System::Collections::Generic::List<IGameComponent*>* items = ::System::gc_new<::System::Collections::Generic::List<IGameComponent*>>();
    void Add(IGameComponent* c) { items->Add(c); }
    bool Remove(IGameComponent* c) { return items->Remove(c); }
    int32_t get_Count() { return items->get_Count(); }
    void __trace() override { ::System::gc_mark(items); }
};
struct GameServiceContainer : virtual Object {
    ::System::Collections::Generic::Dictionary<::System::Type*, Object*>* services = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::Type*, Object*>>();
    Object* GetService(::System::Type* t) { Object* o = nullptr; services->TryGetValue(t, o); return o; }
    void AddService(::System::Type* t, Object* o) { services->set_Item(t, o); }
    void __trace() override { ::System::gc_mark(services); }
};
struct GameWindow : virtual Object {
    String* title = nullptr; bool resizing = false;
    Rectangle get_ClientBounds();
    void set_Title(String* s) { title = s; } String* get_Title() { return title; }
    void set_AllowUserResizing(bool b) { resizing = b; } bool get_AllowUserResizing() { return resizing; }
    void set_IsBorderless(bool) {}
    Point get_Position() { return {}; } void set_Position(Point) {}
    ::System::Delegate<void(Object*, ::System::EventArgs*)>* ClientSizeChanged = nullptr;
    void __trace() override { ::System::gc_mark(title); ::System::gc_mark(ClientSizeChanged); }
};
struct Game : virtual ::System::IDisposable {
    GameComponentCollection* components = ::System::gc_new<GameComponentCollection>();
    GameServiceContainer* services = ::System::gc_new<GameServiceContainer>();
    Content::ContentManager* content = ::System::gc_new<Content::ContentManager>();
    GameWindow* window = ::System::gc_new<GameWindow>();
    GameTime* gameTime = ::System::gc_new<GameTime>();
    bool fixedStep = true, mouseVisible = false, exitRequested = false;
    ::System::TimeSpan targetElapsed = ::System::TimeSpan(166667);
    ::System::Delegate<void(Object*, ::System::EventArgs*)>* Activated = nullptr;
    ::System::Delegate<void(Object*, ::System::EventArgs*)>* Deactivated = nullptr;
    ::System::Delegate<void(Object*, ExitingEventArgs*)>* Exiting = nullptr;
    static Game* instance;

    Game();
    Game* __ctor() { return this; }
    virtual void Initialize();
    virtual void LoadContent() {}
    virtual void UnloadContent() {}
    virtual void Update(GameTime* t);
    virtual void Draw(GameTime* t) {}
    virtual void BeginRun() {}
    void Run();
    void Exit() { exitRequested = true; }
    void Dispose() override {}
    GameComponentCollection* get_Components() { return components; }
    GameServiceContainer* get_Services() { return services; }
    Content::ContentManager* get_Content() { return content; }
    GameWindow* get_Window() { return window; }
    bool get_IsActive() { return true; }
    bool get_IsFixedTimeStep() { return fixedStep; } void set_IsFixedTimeStep(bool b) { fixedStep = b; }
    bool get_IsMouseVisible() { return mouseVisible; } void set_IsMouseVisible(bool b) { mouseVisible = b; }
    ::System::TimeSpan get_TargetElapsedTime() { return targetElapsed; } void set_TargetElapsedTime(::System::TimeSpan t) { targetElapsed = t; }
    void ResetElapsedTime() {}
    void __trace() override;
};
struct GraphicsDeviceManager : virtual Object {
    Game* game; Graphics::GraphicsDevice* device;
    int32_t prefW = 800, prefH = 480; bool vsync = true, fullscreen = false;
    Graphics::GraphicsProfile profile{};
    explicit GraphicsDeviceManager(Game* g);
    Graphics::GraphicsDevice* get_GraphicsDevice() { return device; }
    int32_t get_PreferredBackBufferWidth() { return prefW; } void set_PreferredBackBufferWidth(int32_t v) { prefW = v; }
    int32_t get_PreferredBackBufferHeight() { return prefH; } void set_PreferredBackBufferHeight(int32_t v) { prefH = v; }
    bool get_SynchronizeWithVerticalRetrace() { return vsync; } void set_SynchronizeWithVerticalRetrace(bool b) { vsync = b; }
    Graphics::GraphicsProfile get_GraphicsProfile() { return profile; } void set_GraphicsProfile(Graphics::GraphicsProfile p) { profile = p; }
    bool get_IsFullScreen() { return fullscreen; } void set_IsFullScreen(bool b) { fullscreen = b; }
    bool get_HardwareModeSwitch() { return false; } void set_HardwareModeSwitch(bool) {}
    void set_PreferMultiSampling(bool) {}
    void ApplyChanges();
    void ToggleFullScreen() {}
    void __trace() override { ::System::gc_mark(game); ::System::gc_mark(device); }
};
} // namespace Microsoft::Xna::Framework

// ---------------------------------------------------------------- MonoGame.Extended / NVorbis (stubs for now)
namespace MonoGame::Extended {
struct SizeF { float Width = 0, Height = 0; bool operator==(const SizeF& o) const { return Width == o.Width && Height == o.Height; } };
}
inline ::Microsoft::Xna::Framework::Vector2::Vector2(const ::MonoGame::Extended::SizeF& s) : X(s.Width), Y(s.Height) {}
namespace MonoGame::Extended {
namespace BitmapFonts {
struct BitmapFont : virtual ::System::Object {
    int32_t get_LineHeight() { return 16; }
    SizeF MeasureString(::System::String* s);
};
struct BitmapFontExtensions {
    using SB = ::Microsoft::Xna::Framework::Graphics::SpriteBatch;
    using V2 = ::Microsoft::Xna::Framework::Vector2;
    using C = ::Microsoft::Xna::Framework::Color;
    using R = ::Microsoft::Xna::Framework::Rectangle;
    static void DrawString(SB*, BitmapFont*, ::System::String*, V2, C, ::System::Nullable<R>);
    static void DrawString(SB*, BitmapFont*, ::System::String*, V2, C, float, V2, V2, ::Microsoft::Xna::Framework::Graphics::SpriteEffects, float, ::System::Nullable<R>);
};
}
}
namespace NVorbis {
namespace Contracts { struct ITagData : virtual ::System::Object { ::System::String* GetTagSingle(::System::String*, bool) { return nullptr; } }; }
struct VorbisReader : virtual ::System::IDisposable {
    VorbisReader(::System::IO::Stream*, bool) { throw ::System::gc_new<::System::NotSupportedException>(::System::String::New(u"ogg playback not available")); }
    int32_t get_Channels() { return 2; }
    int32_t get_SampleRate() { return 44100; }
    int64_t get_SamplePosition() { return 0; }
    void set_SamplePosition(int64_t) {}
    Contracts::ITagData* get_Tags() { return nullptr; }
    int32_t ReadSamples(::System::Array<float>*, int32_t, int32_t) { return 0; }
    void SeekTo(int64_t, ::System::IO::SeekOrigin) {}
    void Dispose() override {}
};
}

// Enum names for the XNA input enums: the game calls ToString() on them (button hints,
// key names in the controls page) and looks the result up by name (ControlHandler.ButtonIndexMap).
namespace System {
template<> struct EnumInfo<::Microsoft::Xna::Framework::Input::Buttons> {
    static constexpr int N = 26; static constexpr bool Flags = true;
    static const char16_t* name(int i) { static const char16_t* const n[] = {u"None", u"DPadUp", u"DPadDown", u"DPadLeft", u"DPadRight", u"Start", u"Back", u"LeftStick", u"RightStick", u"LeftShoulder", u"RightShoulder", u"BigButton", u"A", u"B", u"X", u"Y", u"LeftThumbstickLeft", u"RightTrigger", u"LeftTrigger", u"RightThumbstickUp", u"RightThumbstickDown", u"RightThumbstickRight", u"RightThumbstickLeft", u"LeftThumbstickUp", u"LeftThumbstickDown", u"LeftThumbstickRight"}; return n[i]; }
    static int32_t value(int i) { static const int32_t v[] = {0, 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 2048, 4096, 8192, 16384, 32768, 2097152, 4194304, 8388608, 16777216, 33554432, 67108864, 134217728, 268435456, 536870912, 1073741824}; return v[i]; }
};
template<> struct EnumInfo<::Microsoft::Xna::Framework::Input::Keys> {
    static constexpr int N = 95; static constexpr bool Flags = false;
    static const char16_t* name(int i) { static const char16_t* const n[] = {u"None", u"Back", u"Tab", u"Enter", u"Pause", u"CapsLock", u"Escape", u"Space", u"PageUp", u"PageDown", u"End", u"Home", u"Left", u"Up", u"Right", u"Down", u"Insert", u"Delete", u"D0", u"D1", u"D2", u"D3", u"D4", u"D5", u"D6", u"D7", u"D8", u"D9", u"A", u"B", u"C", u"D", u"E", u"F", u"G", u"H", u"I", u"J", u"K", u"L", u"M", u"N", u"O", u"P", u"Q", u"R", u"S", u"T", u"U", u"V", u"W", u"X", u"Y", u"Z", u"NumPad0", u"NumPad1", u"NumPad2", u"NumPad3", u"NumPad4", u"NumPad5", u"NumPad6", u"NumPad7", u"NumPad8", u"NumPad9", u"Multiply", u"Add", u"Separator", u"Subtract", u"Decimal", u"Divide", u"F1", u"F2", u"F3", u"F4", u"F5", u"F6", u"F7", u"F8", u"F9", u"F10", u"F11", u"F12", u"LeftShift", u"RightShift", u"LeftControl", u"RightControl", u"LeftAlt", u"RightAlt", u"OemSemicolon", u"OemPlus", u"OemComma", u"OemMinus", u"OemPeriod", u"OemQuestion", u"OemTilde"}; return n[i]; }
    static int32_t value(int i) { static const int32_t v[] = {0, 8, 9, 13, 19, 20, 27, 32, 33, 34, 35, 36, 37, 38, 39, 40, 45, 46, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 160, 161, 162, 163, 164, 165, 186, 187, 188, 189, 190, 191, 192}; return v[i]; }
};
}
