#include "project.h"
#include "ItemBlock.h"
#include "Mush.h"
#include "Star.h"

ItemBlock::ItemBlock(const Vec2& pos,ItemType itemType)
    : Block(BLOCK_QUESTION,pos), itemType(itemType), used(false)
{
    active = true;
    visible = true;
}

void ItemBlock::OnCreate()
{
    collider.halfWidth = 8.0f;
    collider.halfHeight = 8.0f;
    UpdateCollider();
}

void ItemBlock::ReadBlock()
{
    UpdateCollider();
}

void ItemBlock::OnUpdate()
{
    // 特に処理なし
}

void ItemBlock::OnDraw(float cameraX)
{
    int sprite = used ? BLOCK_EMPTY : BLOCK_QUESTION;
    DrawSprite(transform.pos, sprite, cameraX);
}

//------------------------------------
// プレイヤーに叩かれたとき
//------------------------------------
void ItemBlock::OnHit()
{
    if (used) return;
    used = true;

    std::unique_ptr<GameObject> newItem = nullptr;

    if (itemType == ItemType::MUSH) // キノコ
    {
        auto mush = std::make_unique<Mush>(transform.pos + Vec2{ 0, -16 });
        newItem = std::move(mush);
    }
    else if (itemType == ItemType::STAR) // スター
    {
        auto star = std::make_unique<Star>(transform.pos + Vec2{ 0, -16 });
        newItem = std::move(star);
    }
    else if (itemType == ItemType::COIN) // コイン
    {
        auto coin = std::make_unique<Coin>(transform.pos + Vec2{ 0, -16 });
        coin->Collect();
        newItem = std::move(coin);
    }

    if (newItem)
    {
        Stage::Instance().AddObject(std::move(newItem));
    }
}
