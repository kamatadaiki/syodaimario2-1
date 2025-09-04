#pragma once
#include "Block.h"

class LiftBlock : public Block
{
public:
    LiftBlock(Vec2 pos, float range, float speed);
   
	void OnCreate() override;
    void OnUpdate() override;
    void OnDraw(float cameraX) override;

    float GetDeltaY() const { return deltaY; }

private:
    Vec2 startPos;     ///< 初期位置
    float moveSpeed;   ///< 移動速度
    float deltaY;      ///< 前フレームとのY移動差
    float startY;      // 開始位置（上の基準）
    float endY;        // 一番下の位置
    float currentY;    // 現在のY座標
    bool movingDown;   // 下に動いているかどうか
};
