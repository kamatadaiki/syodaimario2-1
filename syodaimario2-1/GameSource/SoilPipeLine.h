#pragma once
#include "Block.h"
// 前方宣言
class GameObject;
class SoilPipe;

class SoilPipeLine : public Block {
public:
    enum class Orientation { Vertical, Horizontal };

    Orientation orientation;
    int length = 0; // パイプの長さ（タイル単位）

    SoilPipeLine(Vec2 pos, Orientation orientation);
    ~SoilPipeLine() = default;

    void OnCreate() override;
    void OnUpdate() override;
    void OnDraw(float cameraX) override;
};
