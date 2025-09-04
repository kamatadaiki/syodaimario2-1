#pragma once
#include "Block.h"
#include "project.h"

class Stage;

class ItemBlock : public Block
{    
public:
    enum class ItemType {
        MUSH = 1,
        STAR = 2,
        COIN = 3
	};
    Stage* stage;
    ItemType itemType;   ///< ITEM_MUSH, ITEM_STAR, ITEM_COIN
    bool used;      ///< 叩かれて使用済みか

    ItemBlock(const Vec2& pos, ItemType itemType);
    ~ItemBlock() override = default;

    void OnCreate() override;
    void OnUpdate() override;
    void OnDraw(float cameraX) override;

    void ReadBlock();

    void OnHit();   ///< プレイヤーに叩かれたとき

};
