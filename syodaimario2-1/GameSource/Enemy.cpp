#include "project.h"

Enemy::Enemy()
    : state(State::Move), timeCounter(0),
    direction(-1), speed(0.5f), vaseSpeed(2.0f)
{
}

void Enemy::OnCreate()
{
    transform.pos = { 100.0f, 100.0f };
    transform.velocity = { -speed, 0.0f };
    transform.speed = speed;

    collider.halfWidth = 8.0f;
    collider.halfHeight = 16.0f;
    UpdateCollider();
}

void Enemy::ReadBlock(int x, int y)
{
    transform.pos = { (float)x, (float)y };
    UpdateCollider();
}

void Enemy::OnUpdate()
{
    if (!active) return;

    if (state != State::Dead) {
        switch (state)
        {
        case State::Move:
            transform.velocity.x = (float)direction * speed;
            isBig = true;
            break;

        case State::Vase:
            transform.velocity.x = 0.0f; // Ã~
            break;

        case State::VaseMove:
            transform.velocity.x = (float)direction * vaseSpeed;
            break;

        default: break;
        }

        // d—Í
        Gravity(HitFloor);

        // ˆÚ“®
        transform.pos += transform.velocity;
        UpdateCollider();

        // °‚©‚ç—‰º‚µ‚·‚¬‚½‚çÁ‚·
        if (transform.pos.y > 240)
        {
            state = State::Dead;
            active = false;
        }
    }
    // ƒAƒjƒ[ƒVƒ‡ƒ“
    timeCounter++;
    if (state == State::Move) {
        if (timeCounter % 10 == 0) {
            animFrame = (animFrame + 1) % 2;
        }
    }

}

void Enemy::OnDraw(float cameraX)
{
    if (!active) return;

    int spriteID = 0;
    switch (state) {
    case State::Move:
        if (animFrame == 0) spriteID = ENEMY_KOOPA_WALK1;
        if (animFrame == 1) spriteID = ENEMY_KOOPA_WALK2;
        break;
    case State::Vase:
        spriteID = ENEMY_KOOPA_SHELL;
        break;
    case State::VaseMove:
        spriteID = ENEMY_KOOPA_SHELL;
        break;
    case State::Dead:
        spriteID = ENEMY_KOOPA_WALK1; // 1–‡‚ğ—¬—pi‚Ğ‚Á‚­‚è•Ô‚·j
        break;
    }

    if (state == State::Dead) {
        // ã‰º”½“]‚Å•`‰æ
        DrawRotaGraph(
            (int)(transform.pos.x - cameraX),
            (int)(transform.pos.y),
            1.0, 0.0,
            gTexMario, TRUE,
            FALSE, TRUE // © c”½“]
        );
    }
    else {
        bool facingLeft = (direction > 0); // ¶Œü‚«‚È‚ç trueA‰EŒü‚«‚È‚ç false        
        DrawCharacterSprite(transform.pos, spriteID,isBig, facingLeft, cameraX);
    }    
    // ==============================
    // ƒfƒoƒbƒO—p “–‚½‚è”»’è‚Ì•`‰æ
    // ==============================
#ifdef _DEBUG
    int left = (int)(collider.center.x - collider.halfWidth - cameraX);
    int right = (int)(collider.center.x + collider.halfWidth - cameraX);
    int top = (int)(collider.center.y - collider.halfHeight);
    int bottom = (int)(collider.center.y + collider.halfHeight);

    DrawBox(left, top, right, bottom, GetColor(255, 0, 0), FALSE); // Ô˜g‚Å•`‰æ
#endif

}

void Enemy::Dead()
{
    if (state == State::Dead) return;
    state = State::Dead;

    // ã‚É”ò‚Ô
    transform.velocity.y = -2.0f;
    // ‚à‚¤ˆÚ“®‚µ‚È‚¢
    speed = 0.0f;
}

//------------------------------------
void Enemy::OnStepped(const Vec2& playerPos)
{
    switch (state)
    {
    case State::Move:
        // b—…‚É‚È‚é
        state = State::Vase;
        collider.halfHeight = 8.0f;
        transform.pos.y += 8.0f;
        transform.velocity.x = 0.0f;
        isBig = false;
        UpdateCollider();
        break;

    case State::Vase:
        // Ã~b—…‚ğ“¥‚ñ‚¾‚ç“®‚«o‚·
        state = State::VaseMove;
        direction = (playerPos.x < transform.pos.x) ? 1 : -1;
        transform.velocity.x = (float)direction * vaseSpeed;
        break;

    case State::VaseMove:
        // “®‚¢‚Ä‚¢‚éb—…‚ğ“¥‚ñ‚¾‚ç’â~
        state = State::Vase;
        transform.velocity.x = 0.0f;
        break;

    default:
        break;
    }
}

//------------------------------------
// ‰¡‚©‚ç“–‚½‚Á‚ÄR‚ç‚ê‚½‚Æ‚«
//------------------------------------
void Enemy::OnKicked(int dir)
{
    if (state == State::Vase)
    {
        // “¥‚ñ‚¾‚Æ“¯‚¶‹““®‚É‚·‚é
        state = State::VaseMove;
        direction = dir;
        transform.velocity.x = (float)direction * vaseSpeed;
    }
}