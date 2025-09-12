#pragma once
#include "CharBase.h"
class Enemy : public CharBase
{
public:
public:
    enum class State {
        Move,       ///< 通常移動
		Stepped,    ///< 踏まれた
        Dead        ///< 消滅
    };

protected:
    int direction;      ///< -1:左, +1:右
    State state;
    int timeCounter;
    float speed;        ///< 通常移動速度
    int animFrame;
    bool isBig;

public:

    Enemy();
    ~Enemy() override = default;

    void OnCreate() override;
    void OnUpdate() override;
    void OnDraw(float cameraX) override;
    virtual void Dead() override;
    void DeltaTime();

    // 状態取得
    State GetState() const { return state; }

    // 派生クラスごとの処理
    virtual void OnStepped(const Vec2& playerPos) = 0; ///< 踏まれたとき
    virtual void OnKicked(int dir) {};                 ///< キックされたとき（必要なら）
    // Enemyクラスのメンバー関数追加
    // 現在の移動方向を返す（右:+1, 左:-1 など）
    int GetDirection() const { return direction; }
    // 移動方向を設定する
    void SetDirection(int dir) { direction = dir; }
};
