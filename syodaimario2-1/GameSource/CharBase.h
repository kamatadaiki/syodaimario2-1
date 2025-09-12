#pragma once
#include "GameObject.h"

class CharBase : public GameObject
{
public:
    // デフォルトの当たり判定サイズ
    static constexpr float DEFAULT_COLLIDER_HALF_WIDTH = 8.0f;
    static constexpr float DEFAULT_COLLIDER_HALF_HEIGHT = 16.0f;

    // 重力加速度
    static constexpr float GRAVITY_ACCELERATION = 0.49f;

    bool died = false;
    bool HitFloor = false;

    CharBase();
    virtual ~CharBase();

    void OnCreate() override;   ///< 初期化処理
    virtual void OnUpdate() override {}; ///< 派生で実装
    virtual void OnDraw(float cameraX) override {};   ///< 派生で実装
    virtual void Dead(){};

    float Gravity(bool HitFloor); ///< 重力適用
};