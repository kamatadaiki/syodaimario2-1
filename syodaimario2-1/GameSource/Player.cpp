#include "project.h"

Player::Player()
	: big(false), invincible(false), invincibleTimer(0), facingLeft(false), isCrouching(false),
	jumpPressed(false)
{
}

void Player::OnCreate()
{
    transform.pos = { 50.0f, 100.0f };
    collider.halfWidth = 8.0f;
    collider.halfHeight = 8.0f; // 16pxの半分
    UpdateCollider();
}

void Player::OnUpdate()
{
    // 移動入力
    auto& input = InputReader::Instance();
    bool left = input.Instance().IsHeld(InputReader::LEFT);
    bool right = input.Instance().IsHeld(InputReader::RIGHT);
    bool down = input.Instance().IsHeld(InputReader::DOWN);

    if (died) {
        // 死亡中は操作を受け付けず、落下だけ
        HitFloor = false;
        Gravity(HitFloor);
        transform.pos += transform.velocity;
        return;
    }

    // === Bダッシュは大きいマリオ限定 ===
    bool dashKey = CheckHitKey(KEY_INPUT_LSHIFT) || CheckHitKey(KEY_INPUT_RSHIFT);
	bool canDash = big; // 小さいマリオはダッシュできない

    float targetMax = canDash && dashKey ? maxSpeedRun : maxSpeedWalk;

    if (left) {
        if (transform.velocity.x > 0) {
            // 右に進んでる状態で左を押した
            if (fabs(transform.velocity.x) > brakeThreshold) {
                // 高速 → ブレーキ減速（滑る）
                transform.velocity.x -= decel;
            }
            else {
                // 低速ならすぐに反転
                transform.velocity.x -= accel;
            }
        }
        else {
            // 左加速
            transform.velocity.x -= accel;
            if (transform.velocity.x < -targetMax) transform.velocity.x = -targetMax;
        }
        facingLeft = true;
    }
    else if (right) {
        if (transform.velocity.x < 0) {
            // 左に進んでる状態で右を押した
            if (fabs(transform.velocity.x) > brakeThreshold) {
                // 高速 → ブレーキ減速
                transform.velocity.x += decel;
            }
            else {
                // 低速ならすぐに反転
                transform.velocity.x += accel;
            }
        }
        else {
            // 右加速
            transform.velocity.x += accel;
            if (transform.velocity.x > targetMax) transform.velocity.x = targetMax;
        }
        facingLeft = false;
    }
    else {
        // 入力なし → 通常減速
        if (transform.velocity.x > 0) {
            transform.velocity.x -= decel;
            if (transform.velocity.x < 0) transform.velocity.x = 0;
        }
        else if (transform.velocity.x < 0) {
            transform.velocity.x += decel;
            if (transform.velocity.x > 0) transform.velocity.x = 0;
        }
    }
    // ジャンプ
    if (input.Instance().IsDown(InputReader::JUMP) && HitFloor) {
        transform.velocity.y = -8.0f;
        HitFloor = false;
    }

    // プレイヤーの下端を固定する基準
    float footY = transform.pos.y + collider.halfHeight;

    // 状態更新
    if (HitFloor && down && big) {
        if (!isCrouching) {
            // 立ち → しゃがみ の切り替え時だけ補正
            isCrouching = true;
            collider.halfHeight = 8.0f;
            transform.pos.y = footY - collider.halfHeight;
            UpdateCollider();
        }
    }
    else {
        if (isCrouching) {
            // しゃがみ → 立ち の切り替え時だけ補正
            isCrouching = false;
            collider.halfHeight = 16.0f;
            transform.pos.y = footY - collider.halfHeight;
            UpdateCollider();
        }
    }
    // 重力
    Gravity(HitFloor);

    // 移動更新
    transform.pos += transform.velocity;
    UpdateCollider();
    // 床から落下しすぎたら消す
    if (transform.pos.y > 240)
    {
		big = false;
		transform.velocity = { 0,0 };
        state = PlayerState::Dead;
        Dead();
    }

    // 無敵時間カウントダウン
    if (invincible)
    {
        invincibleTimer--;
        if (invincibleTimer <= 0)
        {
            invincible = false;
            invincibleTimer = 0.0f;
        }
    }

    // === アニメーション更新 ===
    if (transform.velocity.x != 0 && HitFloor) {
        animFrame++;
        if (animFrame > 20) animFrame = 0; // ループ
    }
    else {
        animFrame = 0; // Idle
    }

}

void Player::OnDraw(float cameraX)
{
    int sprite = PLAYER_SMALL_IDLE;
    auto& input = InputReader::Instance();
    bool leftKey = input.Instance().IsHeld(InputReader::LEFT);
    bool rightKey = input.Instance().IsHeld(InputReader::RIGHT);
    bool down = input.Instance().IsHeld(InputReader::DOWN);
    float direction = 0.0f;
	Vec2 pos = transform.pos;
    // 無敵中なら点滅させる
    if (invincible)
    {
        // 例: 5フレームごとに表示/非表示を切り替え
        if ((invincibleTimer / 5) % 2 == 0)
        {
            // 非表示（描画しない）
            return;
        }
    }
    // プレイヤー側で状態を決定
    switch (state) {
    case PlayerState::Small:
        if (!HitFloor) {
            sprite = PLAYER_SMALL_JUMP;
        }
        else if ((transform.velocity.x > 0.9f && leftKey) ||   // 右に進んでるのに左押し
            (transform.velocity.x < -0.9f && rightKey)) { // 左に進んでるのに右押し
            sprite = PLAYER_SMALL_BRAKE; // ← 新しく brake スプライトを用意
        }
        else if (transform.velocity.x != 0) {
            // 3枚ループ
            int idx = (animFrame / 10) % 3;
            if (idx == 0) sprite = PLAYER_SMALL_WALK1;
            if (idx == 1) sprite = PLAYER_SMALL_WALK2;
            if (idx == 2) sprite = PLAYER_SMALL_WALK3;
        }
        else {
            sprite = PLAYER_SMALL_IDLE;
        }
        if (isCrouching && big) {
            direction = -4.0f;
            sprite = PLAYER_SMALL_SQUAT;
        }
        break;
    case PlayerState::Star:
        if (!HitFloor) {
            sprite = PLAYER_STAR_JUMP;
        }
        else if (transform.velocity.x != 0) {
            int idx = (animFrame / 10) % 3;
            if (idx == 0) sprite = PLAYER_STAR_WALK1;
            if (idx == 1) sprite = PLAYER_STAR_WALK2;
            if (idx == 2) sprite = PLAYER_STAR_WALK3;
        }
        else {
            sprite = PLAYER_STAR_IDLE;
        }
        break;
        
	case PlayerState::Dead:
        sprite = PLAYER_SMALL_DEAD;
        break;
    }

    // 小さいIDを渡せば自動的に大きいスプライトに切り替わる
    DrawPlayerSprite(Vec2(pos.x,pos.y + direction), sprite, big, facingLeft, cameraX);

    // ==============================
    // デバッグ用 当たり判定の描画
    // ==============================
#ifdef _DEBUG
    int left = (int)(collider.center.x - collider.halfWidth - cameraX);
    int right = (int)(collider.center.x + collider.halfWidth - cameraX);
    int top = (int)(collider.center.y - collider.halfHeight);
    int bottom = (int)(collider.center.y + collider.halfHeight);

    DrawBox(left, top, right, bottom, GetColor(255, 0, 0), FALSE); // 赤枠で描画
#endif
}


// Player.cpp
void Player::Dead() {
    state = PlayerState::Dead;
    died = true;
    deathTimer = 0;
    transform.velocity.y = -12.0f;
    HitFloor = false;
}

void Player::OnCollisionWithBlock(CollisionDir dir, GameObject* block)
{
    if (dir == CollisionDir::Bottom)
    {
        transform.velocity.y = 0.0f;
    }
    else if (dir == CollisionDir::Top) // 下からぶつかった
    {
        transform.velocity.y = 0.0f;

        // アイテムブロックを叩いたらアイテムを出す
        if (auto itemBlock = dynamic_cast<ItemBlock*>(block))
        {
            itemBlock->OnHit();
        }
    }
    else if (dir == CollisionDir::Left || dir == CollisionDir::Right)
    {
        transform.velocity.x = 0.0f;
    }
}

//------------------------------------
// ダメージ処理
//------------------------------------
void Player::TakeDamage()
{
    if (invincible) return;
    if (big)
    {
        big = false;
        collider.halfHeight = 8.0f; // 小さいマリオに戻す
        transform.pos.y += 8.0f;    // 位置調整（32→16に戻すので半分下げる）
        UpdateCollider();
        // 無敵時間を付与
        invincible = true;
        invincibleTimer = 120; // 例: 120フレーム（2秒くらい）
    }
    else
    {
        Dead();
    }
}

//------------------------------------
// キノコ取得で成長
//------------------------------------
void Player::PowerUp()
{
    if (!big)
    {
        big = true;
        collider.halfHeight = 16.0f; // 32pxの半分
        transform.pos.y -= 8.0f;     // めり込み防止（16→32で高さ+16されるので8分上げる）
        UpdateCollider();
    }
}

//------------------------------------
// スター取得で無敵
//------------------------------------
void Player::SetInvincible(int time)
{
    state = PlayerState::Star;
    invincible = true;
    invincibleTimer = time;
}
