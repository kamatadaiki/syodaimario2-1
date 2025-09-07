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
        lifetime = 60; // 60ÉtÉåÅ[ÉÄÇ≈è¡Ç¶ÇÈ
    }
    ~BrickPiece() = default;

    void OnUpdate() override;
    void OnDraw(float cameraX) override;

private:
    Vec2 velocity;
    int lifetime; // ê∂ë∂éûä‘
};
