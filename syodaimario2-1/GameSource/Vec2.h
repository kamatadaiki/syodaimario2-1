#pragma once

struct Vec2
{
    float x = 0.0f;
    float y = 0.0f;

    // --- コンストラクタ ---
    constexpr Vec2() = default;
    constexpr Vec2(float x_val, float y_val) : x(x_val), y(y_val) {}
    constexpr Vec2(int x_val, int y_val) : x(static_cast<float>(x_val)), y(static_cast<float>(y_val)) {}
    constexpr Vec2(const Vec2& vec2) = default;

    // --- セッター ---
    constexpr Vec2& set(float x_val, float y_val) {
        x = x_val;
        y = y_val;
        return *this;
    }
    constexpr Vec2& setAll(float val) {
        x = val;
        y = val;
        return *this;
    }

    // --- 演算子 ---
    constexpr Vec2 operator+(const Vec2& rhs) const {
        return Vec2(x + rhs.x, y + rhs.y);
    }
    constexpr Vec2 operator-(const Vec2& rhs) const {
        return Vec2(x - rhs.x, y - rhs.y);
    }
    constexpr Vec2 operator*(float scalar) const {
        return Vec2(x * scalar, y * scalar);
    }
    constexpr Vec2 operator/(float scalar) const {
        return Vec2(x / scalar, y / scalar);
    }

    constexpr Vec2& operator+=(const Vec2& rhs) {
        x += rhs.x;
        y += rhs.y;
        return *this;
    }
    constexpr Vec2& operator-=(const Vec2& rhs) {
        x -= rhs.x;
        y -= rhs.y;
        return *this;
    }

    constexpr bool operator==(const Vec2& rhs) const {
        return x == rhs.x && y == rhs.y;
    }
    constexpr bool operator!=(const Vec2& rhs) const {
        return !(*this == rhs);
    }
};


