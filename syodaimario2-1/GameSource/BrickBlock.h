#pragma once
#include "Block.h"

class BrickBlock : public Block
{
public:
    enum class State {
        Normal,
        Breaking,
        Destroyed
    };
    int spriteID;
    BrickBlock(Vec2 pos)
        : Block(BLOCK_BRICK, pos), state(State::Normal), breakTimer(GameConfig::BRICK_BREAK_ANIMATION_FRAMES),spriteID(BLOCK_BRICK){
    }
    ~BrickBlock() = default;

    void OnDraw(float cameraX) override;
    void OnUpdate() override;

    void OnHitFromBelow(bool isSuperMario); // ƒvƒŒƒCƒ„[‚ª‰º‚©‚ç“–‚½‚Á‚½‚Ìˆ—

private:
    State state;
    int breakTimer;
};