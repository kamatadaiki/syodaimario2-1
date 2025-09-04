#pragma once
#include "Vec2.h"

struct Box {
    Vec2 center;       // 中心座標
    float halfWidth;   // 半分の幅
    float halfHeight;  // 半分の高さ

    float Left()   const { return center.x - halfWidth; }
    float Right()  const { return center.x + halfWidth; }
    float Top()    const { return center.y - halfHeight; }
    float Bottom() const { return center.y + halfHeight; }

    // 中心座標と幅高さで設定
    void Set(float cx, float cy, float w, float h) {
        center = { cx, cy };
        halfWidth = w / 2.0f;
        halfHeight = h / 2.0f;
    }

    // 他のBoxと交差しているか判定
    bool Intersects(const Box& other) const {
        return !(Right() < other.Left() ||
            Left() > other.Right() ||
            Bottom() < other.Top() ||
            Top() > other.Bottom());
    }
};
