#include "Goomba.h"
#include "project.h"

Goomba::Goomba() {
    speed = 0.4f;
    isBig = false;
    transform.velocity = { -speed, 0.0f };

    collider.halfWidth = 8.0f;
    collider.halfHeight = 8.0f;
    UpdateCollider();
}

void Goomba::OnUpdate()
{
    if (!active) return;
    Enemy::DeltaTime();

    switch (state) {
    case State::Move:
        // 通常の移動処理
        // 共通移動処理
        transform.velocity.x = (float)direction * speed;

        // 重力
        Gravity(HitFloor);

        // 移動
        transform.pos += transform.velocity;
        UpdateCollider();
        break;

    case State::Stepped:
        stepTimer++;
        if (stepTimer > 50) {  // 60FPS → 50フレーム ≒ 0.83秒
            Dead(); // 消滅
        }
        break;

    case State::Dead:
        active = false; // 完全削除 or Stage側で消す
        break;
    }
    Enemy::OnUpdate();
    UpdateCollider();
}

void Goomba::OnDraw(float cameraX) {
    if (!active) return;

    int spriteID = (animFrame == 0) ? ENEMY_GOOMBA_WALK1 : ENEMY_GOOMBA_WALK2;

    if (state == State::Stepped) {
        spriteID = ENEMY_GOOMBA_FLAT; // 踏まれた絵
    }

    DrawCharacterSprite(transform.pos, spriteID, isBig, (direction < 0), cameraX);
}

void Goomba::OnStepped(const Vec2& playerPos) {
    if (state == State::Dead || state == State::Stepped) return;

    state = State::Stepped;
    stepTimer = 0.0f;   // タイマー開始
    transform.velocity = { 0,0 }; // 動きを止める
}