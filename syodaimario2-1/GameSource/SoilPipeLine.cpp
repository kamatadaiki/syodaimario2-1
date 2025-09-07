#include "project.h"
#include "SoilPipeLine.h"
#include "SoilPipe.h" // SoilPipeを探すためにインクルード

SoilPipeLine::SoilPipeLine(Vec2 pos, Orientation orientation)
    : Block(BLOCK_SOLID, pos), orientation(orientation)
{
}

void SoilPipeLine::OnCreate() {
    active = true;

    // パイプラインの基準座標を中心にする
    // 横向き(16x32)なら中心は(8, 16)
    // 縦向き(32x16)なら中心は(16, 8)
    if (orientation == Orientation::Horizontal) {
        transform.pos.x += 8.0f;
    }
    else { // Vertical
        transform.pos.x += 8.0f;
    }

    // 中心座標から当たり判定の左上を計算
    if (orientation == Orientation::Horizontal) {
        collider.Set(transform.pos.x - 8.0f, transform.pos.y - 16.0f, 16.0f, 32.0f);
    }
    else { // Vertical
        collider.Set(transform.pos.x - 16.0f, transform.pos.y - 8.0f, 32.0f, 16.0f);
    }
    UpdateCollider();
}

void SoilPipeLine::OnUpdate() {
    // 静的なオブジェクトなので、更新処理は不要
}

void SoilPipeLine::OnDraw(float cameraX)
{
    // 基準(中心)から各パーツの中心を計算して描画
    const float offset = 8.0f;

    if (orientation == Orientation::Horizontal) {
        // 水平なパイプラインは、上下の胴体パーツで構成
        DrawSprite({ transform.pos.x, transform.pos.y - offset }, PIPE_BODY_TOP, cameraX);
        DrawSprite({ transform.pos.x, transform.pos.y + offset }, PIPE_BODY_BOTTOM, cameraX);
    }
    else { // Vertical
        // 垂直なパイプラインは、左右の胴体パーツで構成
        DrawSprite({ transform.pos.x - offset, transform.pos.y }, PIPE_BODY_LEFT, cameraX);
        DrawSprite({ transform.pos.x + offset, transform.pos.y }, PIPE_BODY_RIGHT, cameraX);
    }
}