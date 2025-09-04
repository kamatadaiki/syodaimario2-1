#pragma once
#include "CharBase.h"
#include "project.h"
enum class PlayerState 
{ 
    Small, 
    Star,
	Dead
};

class Player : public CharBase
{
private:
    bool big;              ///< 成長状態か
    bool invincible;       ///< 無敵状態か
    int invincibleTimer;   ///< 無敵残り時間
    int animFrame = 0;     ///< アニメーションカウンタ
	bool facingLeft; ///< 左向きか
    bool isCrouching;
    bool jumpPressed;
    // ==== 移動パラメータ ====
    float accel = 1.0f;       // 加速度
    float decel = 0.1f;      // 減速度
    float maxSpeedWalk = 2.0f;
    float maxSpeedRun = 4.0f;
    float brakeThreshold = 2.5f; // この速度を超えると「滑る」ブレーキになる
	int coinCount = 0;  ///< コイン枚数
    int deathTimer = 0; ///< 死亡後のカウント

public:
    bool Goal = false;
    PlayerState state = PlayerState::Small;

    Player();
    ~Player() override = default;

    void OnCreate() override;
    void OnUpdate() override;
    void OnDraw(float cameraX) override;
    void Dead() override;
    void OnCollisionWithBlock(CollisionDir dir, GameObject* block);

    void TakeDamage();
    void PowerUp();                ///< キノコ取得で成長
    void SetInvincible(int time);  ///< スター取得で無敵化

	int GetInvincibleTimer() const { return invincibleTimer; }
	void AddCoin() { coinCount++; }
	int GetCoinCount() const { return coinCount; } 
    bool IsBig() const { return big; }       // プレイヤーが大きい状態かどうかを返す
};
