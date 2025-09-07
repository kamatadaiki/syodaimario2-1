#pragma once
#include "CharBase.h"
#include "Collision.h"

// プレイヤーの状態を定義するenum
enum class PlayerState
{
    Small,
    Star,
    Dead
};

class Player : public CharBase
{
private:
    // ==== 定数定義 ====
    // サイズ関連
    static constexpr float SMALL_HALF_HEIGHT = 8.0f;
    static constexpr float BIG_HALF_HEIGHT = 16.0f;
    static constexpr float PLAYER_HALF_WIDTH = 8.0f;

    // 移動パラメータ
    static constexpr float ACCEL = 1.0f;
    static constexpr float DECEL = 0.1f;
    static constexpr float MAX_SPEED_WALK = 2.0f;
    static constexpr float MAX_SPEED_RUN = 4.0f;
    static constexpr float BRAKE_THRESHOLD = 2.5f;

    // 物理パラメータ
    static constexpr float JUMP_VELOCITY = -9.0f;
    static constexpr float DEATH_JUMP_VELOCITY = -12.0f;
    static constexpr float DEATH_PLANE_Y = 240.0f;

    // タイマー関連
    static constexpr int INVINCIBILITY_DURATION = 120; // 2秒 (60fps想定)

    // アニメーション関連
    static constexpr int ANIM_WALK_CYCLE = 20;
    static constexpr int ANIM_WALK_SPEED = 10;
    static constexpr int ANIM_WALK_FRAMES = 3;
    static constexpr int INVINCIBILITY_BLINK_RATE = 5;

    // ==== メンバ変数 ====
    PlayerState state = PlayerState::Small;
    bool big = false;
    bool invincible = false;
    int invincibleTimer = 0;
    int animFrame = 0;
    bool facingLeft = false;
    bool isCrouching = false;
    bool justJumped = false; // "Jump"からリネーム
    bool hasReachedGoal = false;
    int coinCount = 0;
    int deathTimer = 0;


    // ==== プライベートヘルパー関数 ====
    void HandleInput();
    void ApplyMovement();
    void ApplyGravityAndCollision();
    void UpdateAnimation();
    void UpdateTimers();
    void CheckFallDeath();
    void UpdateDeadState();

    void SetSize(bool makeBig);
    int GetCurrentSpriteId() const;

public:
    bool Goal = false;

    Player();
    ~Player() override = default;

    // ==== オーバーライド関数 ====
    void OnCreate() override;
    void OnUpdate() override;
    void OnDraw(float cameraX) override;
    void Dead() override;
    void OnCollisionWithBlock(CollisionDir dir, GameObject* block);

    // ==== publicインターフェース ====
    void TakeDamage();
    void PowerUp();
    void SetInvincible(int time);

    void AddCoin() { coinCount++; }

    // ==== ゲッター関数 ====
    int GetInvincibleTimer() const { return invincibleTimer; }
    int GetCoinCount() const { return coinCount; }
    bool IsBig() const { return big; }
    bool DidJustJump() const { return justJumped; }
    bool GetGoal() const { return Goal; }
    PlayerState GetState() const { return state; }
};