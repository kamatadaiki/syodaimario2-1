#include "Koopa.h"
#include "project.h"

Koopa::Koopa()
    : koopaState(KoopaState::Move), vaseSpeed(2.0f)
{
    speed = 0.5f;
    isBig = true;
    transform.velocity = { -speed, 0.0f };

    collider.halfWidth = 8.0f;
    collider.halfHeight = 16.0f;
    UpdateCollider();
}

void Koopa::OnUpdate() {
    if (!active) return;
    Enemy::DeltaTime();
    switch (koopaState) {
    case KoopaState::Move:
        transform.velocity.x = (float)direction * speed;
        break;
    case KoopaState::Vase:
        transform.velocity.x = 0.0f;
        break;
    case KoopaState::VaseMove:
        transform.velocity.x = (float)direction * vaseSpeed;
        break;
    case KoopaState::Dead:
        break;
    }

    Gravity(HitFloor);
    transform.pos += transform.velocity;
    UpdateCollider();

    if (transform.pos.y > 240) {
        koopaState = KoopaState::Dead;
        active = false;
    }
}

void Koopa::OnDraw(float cameraX) {
    if (!active) return;

    int spriteID = 0;
    switch (koopaState) {
    case KoopaState::Move:
        spriteID = (animFrame == 0) ? ENEMY_KOOPA_WALK1 : ENEMY_KOOPA_WALK2;
        break;
    case KoopaState::Vase:
    case KoopaState::VaseMove:
        spriteID = ENEMY_KOOPA_SHELL;
        break;
    case KoopaState::Dead:
        spriteID = ENEMY_KOOPA_WALK1; // ‚Ğ‚Á‚­‚è•Ô‚·
        break;
    }

    if (koopaState == KoopaState::Dead) {
        DrawRotaGraph(
            (int)(transform.pos.x - cameraX),
            (int)(transform.pos.y),
            1.0, 0.0,
            gTexMario, TRUE,
            FALSE, TRUE
        );
    }
    else {
        DrawCharacterSprite(transform.pos, spriteID, isBig, (direction > 0), cameraX);
    }
}

void Koopa::OnStepped(const Vec2& playerPos) {
    switch (koopaState) {
    case KoopaState::Move:
        koopaState = KoopaState::Vase;
        collider.halfHeight = 8.0f;
        transform.pos.y += 8.0f;
        transform.velocity.x = 0.0f;
        isBig = false;
        UpdateCollider();
        break;
    case KoopaState::Vase:
        koopaState = KoopaState::VaseMove;
        direction = (playerPos.x < transform.pos.x) ? 1 : -1;
        transform.velocity.x = (float)direction * vaseSpeed;
        break;
    case KoopaState::VaseMove:
        koopaState = KoopaState::Vase;
        transform.velocity.x = 0.0f;
        revivalTimer++;
        if (revivalTimer > 300) { // 5•b(60fps‚Ìê‡)‚Å•œŠˆ
            koopaState = KoopaState::Move;
            //  collider‚âisBig‚ğŒ³‚É–ß‚·ˆ—‚à‚±‚±‚É‘‚­
            isBig = true;
            collider.halfHeight = 16.0f;
            transform.pos.y -= 8.0f;
        }
        break;
    default:
        break;
    }
}

void Koopa::OnKicked(int dir) {
    if (koopaState == KoopaState::Vase) {
        koopaState = KoopaState::VaseMove;
        direction = dir;
        transform.velocity.x = (float)direction * vaseSpeed;
    }
}
