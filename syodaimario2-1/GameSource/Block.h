#pragma once
#include "GameObject.h"

class Block : public GameObject
{
public:
    int blockID; // SpriteIDで管理

    Block(int id, Vec2 pos) {
        blockID = id;
        transform.pos = pos;
        collider.Set(pos.x, pos.y, GameConfig::BLOCK_SIZE, GameConfig::BLOCK_SIZE);
    }
    virtual ~Block() = default;

    void OnCreate() override;
    void OnUpdate() override;
    virtual void OnDraw(float cameraX);

    void ReadBlock(int x, int y); ///< マップから座標を設定
};
