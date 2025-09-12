#pragma once
#include "Block.h"
#include "SpriteID.h"
class BrickPiece : public Block
{
public:
    BrickPiece(Vec2 pos, Vec2 vel)
        : Block(BLOCK_BRICK, pos) {
        transform.pos = pos;
        transform.velocity = vel;
        active = true;
        lifetime = GameConfig::PIECE_LIFETIME_FRAMES;
    }
    ~BrickPiece() = default;

    void OnUpdate() override;
    void OnDraw(float cameraX) override;

private:
    Vec2 velocity;
    int lifetime; // ê∂ë∂éûä‘
};
