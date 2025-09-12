#include "project.h"

//================================================================
// コンストラクタ・初期化
//================================================================
Player::Player() = default; // メンバ変数はヘッダで初期化済み

void Player::OnCreate()
{
    transform.pos = { 50.0f, 0.0f };
    collider.halfWidth = PLAYER_HALF_WIDTH;
    collider.halfHeight = SMALL_HALF_HEIGHT;
    UpdateCollider();
}

//================================================================
// メイン更新処理
//================================================================
void Player::OnUpdate()
{
    if (died) {
        UpdateDeadState();
        return;
    }
    else if(Goal){
		return;
    }
    else {
        HandleInput();
        ApplyMovement();
        ApplyGravityAndCollision();
        UpdateAnimation();
        UpdateTimers();
        CheckFallDeath();
    }
}

void Player::UpdateDeadState()
{
    // 死亡中は落下のみ
    HitFloor = false;
    Gravity(HitFloor);
    transform.pos += transform.velocity;
}


//================================================================
// 更新処理のヘルパー関数
//================================================================

// --- 入力処理 ---
void Player::HandleInput()
{
    auto& input = InputReader::Instance();
    bool left = input.IsHeld(InputReader::LEFT);
    bool right = input.IsHeld(InputReader::RIGHT);
    bool down = input.IsHeld(InputReader::DOWN);

    // しゃがみ処理
    if (down && big && HitFloor && !isCrouching) {
        isCrouching = true;
        // プレイヤーの下端を記録
        float footY = transform.pos.y + collider.halfHeight;
        // 当たり判定を小さくする
        collider.halfHeight = SMALL_HALF_HEIGHT;
        // 下端を基準に座標を再設定
        transform.pos.y = footY - collider.halfHeight;
        UpdateCollider();
    }
    else if (!down && isCrouching) {
        isCrouching = false;
        justJumped = true; // 立ち上がるアニメーションのため
        float footY = transform.pos.y + collider.halfHeight;
        collider.halfHeight = BIG_HALF_HEIGHT;
        transform.pos.y = footY - collider.halfHeight;
        UpdateCollider();
    }

    // ジャンプ処理 (変更なし)
    if (input.IsDown(InputReader::JUMP) && HitFloor) {
        transform.velocity.y = JUMP_VELOCITY;
        HitFloor = false;
        justJumped = true;
    }
}

// --- 移動処理 ---
void Player::ApplyMovement()
{
    auto& input = InputReader::Instance();
    bool left = input.IsHeld(InputReader::LEFT);
    bool right = input.IsHeld(InputReader::RIGHT);

    // Bダッシュ判定
    bool dashKey = CheckHitKey(KEY_INPUT_LSHIFT) || CheckHitKey(KEY_INPUT_RSHIFT);
    float targetMaxSpeed = big && dashKey ? MAX_SPEED_RUN : MAX_SPEED_WALK;

    // 左右移動（しゃがみ中は不可）
    if (isCrouching) {
        left = right = false;
    }

    // 加速・減速
    if (left) {
        // 急ブレーキ
        if (transform.velocity.x > BRAKE_THRESHOLD) {
            transform.velocity.x -= DECEL;
        }
        else {
            transform.velocity.x -= ACCEL;
        }
        transform.velocity.x = max(transform.velocity.x, -targetMaxSpeed);
        facingLeft = true;
    }
    else if (right) {
        // 急ブレーキ
        if (transform.velocity.x < -BRAKE_THRESHOLD) {
            transform.velocity.x += DECEL;
        }
        else {
            transform.velocity.x += ACCEL;
        }
        transform.velocity.x = min(transform.velocity.x, targetMaxSpeed);
        facingLeft = false;
    }
    else {
        // 自然減速（摩擦）
        if (transform.velocity.x > 0) {
            transform.velocity.x -= DECEL;
            if (transform.velocity.x < 0) transform.velocity.x = 0;
        }
        else if (transform.velocity.x < 0) {
            transform.velocity.x += DECEL;
            if (transform.velocity.x > 0) transform.velocity.x = 0;
        }
    }
}

// --- 物理・衝突 ---
void Player::ApplyGravityAndCollision()
{
    Gravity(HitFloor);
    transform.pos += transform.velocity;
    UpdateCollider();
}

// --- アニメーション ---
void Player::UpdateAnimation()
{
    if (transform.velocity.x != 0 && HitFloor) {
        animFrame = (animFrame + 1) % ANIM_WALK_CYCLE;
    }
    else {
        animFrame = 0; // 静止
    }

    if (HitFloor) {
        justJumped = false;
    }
}

// --- タイマー ---
void Player::UpdateTimers()
{
    if (invincible) {
        invincibleTimer--;
        if (invincibleTimer <= 0) {
            invincible = false;
            invincibleTimer = 0;
            if (state == PlayerState::Star) {
                state = PlayerState::Small;
            }
        }
    }
}

// --- 落下死チェック ---
void Player::CheckFallDeath()
{
    if (transform.pos.y > DEATH_PLANE_Y) {
        Dead();
    }
}

//================================================================
// 描画処理
//================================================================
void Player::OnDraw(float cameraX)
{
    // 無敵中の点滅
    if (invincible && (invincibleTimer / INVINCIBILITY_BLINK_RATE) % 2 == 0) {
        return; // 描画しない
    }

    int spriteId = GetCurrentSpriteId();
    Vec2 pos = transform.pos;

    // しゃがみ中の座標補正
    float yOffset = (isCrouching && big) ? -4.0f : 0.0f;

    DrawPlayerSprite(Vec2(pos.x, pos.y + yOffset), spriteId, big, facingLeft, cameraX);
}

int Player::GetCurrentSpriteId() const
{
    auto& input = InputReader::Instance();
    bool leftKey = input.IsHeld(InputReader::LEFT);
    bool rightKey = input.IsHeld(InputReader::RIGHT);

    // 死亡
    if (state == PlayerState::Dead) {
        return PLAYER_SMALL_DEAD;
    }

    // ジャンプ中
    if (!HitFloor) {
        return (state == PlayerState::Star) ? PLAYER_STAR_JUMP : PLAYER_SMALL_JUMP;
    }

    // しゃがみ中
    if (isCrouching && big) {
        return (state == PlayerState::Star) ? PLAYER_STAR_SQUAT : PLAYER_SMALL_SQUAT;
    }

    // ブレーキ中
    if ((transform.velocity.x > 0.9f && leftKey) || (transform.velocity.x < -0.9f && rightKey)) {
        return  (state == PlayerState::Star) ? PLAYER_STAR_BRAKE : PLAYER_SMALL_BRAKE;
    }

    // 歩行中
    if (std::abs(transform.velocity.x) > 0) {
        int walkFrame = (animFrame / ANIM_WALK_SPEED) % ANIM_WALK_FRAMES;
        if (state == PlayerState::Star) {
            return PLAYER_STAR_WALK1 + walkFrame;
        }
        return PLAYER_SMALL_WALK1 + walkFrame;
    }

    // アイドル状態
    return (state == PlayerState::Star) ? PLAYER_STAR_IDLE : PLAYER_SMALL_IDLE;
}

//================================================================
// 状態変化
//================================================================

void Player::Dead()
{
    if (died) return; // 既に死んでいたら何もしない
    state = PlayerState::Dead;
    died = true;
    deathTimer = 0;
    transform.velocity.y = DEATH_JUMP_VELOCITY;
    transform.velocity.x = 0;
    HitFloor = false;
    big = false;
}

void Player::TakeDamage()
{
    if (invincible) return;

    if (big) {
        big = false;
        SetSize(false); // 小さくなる
        // ダメージ後の無敵時間
        invincible = true;
        invincibleTimer = INVINCIBILITY_DURATION;
    }
    else {
        Dead();
    }
}

void Player::PowerUp()
{
    if (!big) {
		big = true;
        SetSize(true); // 大きくなる
    }
}

void Player::SetInvincible(int time)
{
    state = PlayerState::Star;
    invincible = true;
    invincibleTimer = time;
}

// プレイヤーのサイズを変更するヘルパー関数
void Player::SetSize(bool makeBig)
{
    float oldHalfHeight = collider.halfHeight;
    //big = makeBig;
    collider.halfHeight = big ? BIG_HALF_HEIGHT : SMALL_HALF_HEIGHT;

    // 足元を基準に座標を補正
    transform.pos.y += (oldHalfHeight - collider.halfHeight);
    UpdateCollider();
}

//================================================================
// 衝突処理
//================================================================
void Player::OnCollisionWithBlock(CollisionDir dir, GameObject* block)
{
    if (dir == CollisionDir::Bottom) {
        transform.velocity.y = 0.0f;
    }
    else if (dir == CollisionDir::Top) {
        transform.velocity.y = 0.0f;
        if (auto itemBlock = dynamic_cast<ItemBlock*>(block)) {
            itemBlock->OnHit();
        }
    }
    else if (dir == CollisionDir::Left || dir == CollisionDir::Right) {
        transform.velocity.x = 0.0f;
    }
}