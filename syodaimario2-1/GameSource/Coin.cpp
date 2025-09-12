#include "Coin.h"
#include "project.h" // COIN_SPRITE_ID の定義などがある場合

Coin::Coin(Vec2 pos)
    : ItemBase(pos), state(State::Normal), animCounter(0)
{
    transform.pos = pos;
}

int Coin::GetSpriteID() const
{
    return ITEM_COIN; // スプライトシート上のコインIDに置き換え
}

void Coin::OnCreate()
{
    transform.velocity = { 0.0f, 0.0f };
}

void Coin::OnUpdate()
{
    // ItemBase の更新処理を利用
    if (state == State::Normal) {
        // 通常はそのまま
        UpdateCollider();
    }
    else if (state == State::Collected) {
        // 上に浮かせて消す
        animCounter++;
        if (animCounter > GameConfig::COIN_RISE_TO_FALL_FRAME)
        {
            transform.velocity.y += GameConfig::COIN_FALLING_ACCELERATION;
            if (animCounter > GameConfig::COIN_DISAPPEAR_FRAME) {
                active = false;
                visible = false;
            }
        }
        else {
            transform.velocity.y = GameConfig::COIN_RISING_VELOCITY;
        }
    }
    ItemBase::OnUpdate();
}
void Coin::OnDraw(float cameraX)
{
    if (!visible) return;
    // 取得されてCollected状態のときだけ点滅処理を行う
    if (state == State::Collected) {
        // BLINK_INTERVALフレームごとに表示/非表示を切り替える
        if ((animCounter / GameConfig::COIN_BLINK_INTERVAL) % 2 != 0) {
            return; // このフレームはコインを描画しない
        }
    }    
    DrawSprite(transform.pos, GetSpriteID(), cameraX);
}

void Coin::ReadBlock(int x, int y)
{
    // ブロック配置用の初期位置設定
    ItemBase::ReadBlock(x, y);
}

void Coin::Collect()
{
    if (state == State::Normal) {
        state = State::Collected;
        animCounter = 0;
        collider.Set(0, 0, 0, 0); // 当たり判定消す
    }
}
