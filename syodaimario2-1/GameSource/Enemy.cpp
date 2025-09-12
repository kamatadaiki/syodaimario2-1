#include "project.h"

Enemy::Enemy()
    : state(State::Move), timeCounter(0),
    direction(-1), speed(0.5f), animFrame(0), isBig(true)
{
}

void Enemy::OnCreate()
{
}

void Enemy::OnUpdate()
{
    if (!active) return;

    if (state != State::Dead) {
        // 画面外処理
        if (transform.pos.y > 240) {
            state = State::Dead;
            active = false;
        }
    }
}

void Enemy::OnDraw(float cameraX)
{
    if (!active) return;

    // 子クラスで描画処理を実装するならここは virtual にしても良い
    // とりあえず「デバッグ用に四角」で描画
    DrawBox(
        (int)(transform.pos.x - cameraX - collider.halfWidth),
        (int)(transform.pos.y - collider.halfHeight),
        (int)(transform.pos.x - cameraX + collider.halfWidth),
        (int)(transform.pos.y + collider.halfHeight),
        GetColor(255, 0, 0), TRUE
    );
}

void Enemy::Dead()
{
    if (state == State::Dead) return;
    state = State::Dead;
    transform.velocity.y = -2.0f;
    speed = 0.0f;
	active = false; // 即消える場合
}

void Enemy::DeltaTime()
{
    // 共通アニメーション
    timeCounter++;

    if (state == State::Move) {
        // 歩行アニメーション（2コマ切替）
        if (timeCounter % 10 == 0) {
            animFrame = (animFrame + 1) % 2;
        }
    }
    else if (state == State::Stepped) {
        // 踏まれ中 → 固定で潰れ絵
        animFrame = 0; // 1枚固定
    }
    else if (state == State::Dead) {
        // 死亡 → 非表示または削除待ち
    }
}
