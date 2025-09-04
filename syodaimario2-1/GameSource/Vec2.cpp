#include "Vec2.h"
// ---------------- Vec2 ----------------
Vec2::Vec2() : x(0), y(0) {}
Vec2::Vec2(float _x, float _y) : x(_x), y(_y) {}
Vec2::Vec2(int _x, int _y) : x((float)_x), y((float)_y) {}
Vec2::Vec2(const Vec2& v) : x(v.x), y(v.y) {}

Vec2& Vec2::set(float _x, float _y) { x = _x; y = _y; return *this; }
Vec2& Vec2::setAll(float val) { x = val; y = val; return *this; }

Vec2 Vec2::operator+(const Vec2& rhs) const { return Vec2(x + rhs.x, y + rhs.y); }
Vec2 Vec2::operator-(const Vec2& rhs) const { return Vec2(x - rhs.x, y - rhs.y); }
Vec2 Vec2::operator*(float s) const { return Vec2(x * s, y * s); }
Vec2 Vec2::operator/(float s) const { return Vec2(x / s, y / s); }

Vec2& Vec2::operator+=(const Vec2& rhs) { x += rhs.x; y += rhs.y; return *this; }
Vec2& Vec2::operator-=(const Vec2& rhs) { x -= rhs.x; y -= rhs.y; return *this; }

bool Vec2::operator==(const Vec2& rhs) const { return x == rhs.x && y == rhs.y; }
bool Vec2::operator!=(const Vec2& rhs) const { return !(*this == rhs); }