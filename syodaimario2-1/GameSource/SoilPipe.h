#pragma once
#include "Block.h"

class SoilPipe : public Block {
public:
    enum class Orientation { Vertical, Horizontal };

    Orientation orientation;
    bool isGoal = true; ///< ゴール専用土管

    SoilPipe(Vec2 pos, Orientation orientation)
        : Block(BLOCK_SOLID, pos), orientation(orientation) {
    }
    ~SoilPipe() {};

    void OnCreate() override;
    void OnUpdate()override;  ///< プレイヤー判定追加
    void OnDraw(float cameraX) override;
};