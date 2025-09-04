#pragma once
#include "Block.h"

class FloorBlock : public Block
{
public:
    FloorBlock(Vec2 pos)
        : Block(BLOCK_SOLID, pos) // å≈íËè∞ÉuÉçÉbÉN
    {
    }
    ~FloorBlock() = default;
    void OnDraw(float cameraX) override;
};
