#pragma once
#include "Vec2.h"
struct Transform
{
    Vec2 pos{0, 0 };       ///< ワールド座標
    Vec2 velocity{ 0, 0 };  ///< 移動ベクトル
    float speed{0.0f };    ///< 移動速度（velocity に倍率を掛ける用）
    float scroll{ 0.0f };   ///< スクロール量（ステージ用）

    float rotation{ 0.0f }; ///< 回転角度（必要なら）
    float scale{ 1.0f };    ///< 拡大率
    bool facingRight{ true }; ///< 向きフラグ（true=右, false=左）

    Transform() = default;
    Transform(Vec2 p) : pos(p) {}
};

