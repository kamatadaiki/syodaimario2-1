#pragma once

struct Vec2
{
    float x, y;

    Vec2();
    Vec2(float x, float y);
    Vec2(int x, int y);
    Vec2(const Vec2& vec2);

    Vec2& set(float x, float y);
    Vec2& setAll(float val);

    // ‰‰ŽZŽq
    Vec2 operator+(const Vec2& rhs) const;
    Vec2 operator-(const Vec2& rhs) const;
    Vec2 operator*(float scalar) const;
    Vec2 operator/(float scalar) const;

    Vec2& operator+=(const Vec2& rhs);
    Vec2& operator-=(const Vec2& rhs);

    bool operator==(const Vec2& rhs) const;
    bool operator!=(const Vec2& rhs) const;
};


