#pragma once
#include "Vec2.h" // Vec2を使用するためインクルード

namespace GameConfig {
    //=================================
    // 物理関連
    //=================================
    // キャラクターに適用される重力加速度
    constexpr float GRAVITY_ACCELERATION = 0.49f;
    // ブロックの破片に適用される重力加速度
    constexpr float PIECE_GRAVITY_ACCEL = 0.2f;

    //=================================
    // キャラクター関連
    //=================================
    // デフォルトの当たり判定サイズ（半径）
    constexpr float PLAYER_COLLIDER_HALF_WIDTH = 8.0f;
    constexpr float PLAYER_COLLIDER_HALF_HEIGHT = 16.0f;

    //=================================
    // ブロック関連
    //=================================
    // ブロックの基本サイズ
    constexpr float BLOCK_SIZE = 16.0f;
    constexpr float BLOCK_HALF_SIZE = BLOCK_SIZE / 2.0f;

    // レンガブロックが破壊されてから消えるまでのフレーム数
    constexpr int BRICK_BREAK_ANIMATION_FRAMES = 10;

    // レンガブロック破壊時の破片の初速ベクトル
    constexpr Vec2 PIECE_VELOCITY_TOP_LEFT = { -2.0f, -4.0f };
    constexpr Vec2 PIECE_VELOCITY_TOP_RIGHT = { 2.0f, -4.0f };
    constexpr Vec2 PIECE_VELOCITY_BOTTOM_LEFT = { -1.5f, -2.5f };
    constexpr Vec2 PIECE_VELOCITY_BOTTOM_RIGHT = { 1.5f, -2.5f };

    // 破片の生存フレーム数
    constexpr int PIECE_LIFETIME_FRAMES = 60;

    //=================================
    // コイン関連
    //=================================
    // 上昇から落下に切り替わるフレーム数
    constexpr int COIN_RISE_TO_FALL_FRAME = 10;
    // 完全に消滅するまでのフレーム数
    constexpr int COIN_DISAPPEAR_FRAME = 60;
    // 上昇時のY軸初速
    constexpr float COIN_RISING_VELOCITY = -2.0f;
    // 落下時のY軸加速度
    constexpr float COIN_FALLING_ACCELERATION = 0.1f;
    // 点滅間隔（フレーム単位）
    constexpr int COIN_BLINK_INTERVAL = 4;
}