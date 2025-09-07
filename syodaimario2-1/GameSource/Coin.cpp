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
        if (animCounter > 10)
        {
            transform.velocity.y += 0.1f;
            if (animCounter > 60) { // 20フレーム後に消える
                active = false;
                visible = false;
            }
        }
        else {
            transform.velocity.y = -2.0f;
        }
    }
	ItemBase::OnUpdate();
}

void Coin::OnDraw(float cameraX)
{
    if (!visible) return;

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
