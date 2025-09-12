#include "BrickPiece.h"
#include "project.h"


void BrickPiece::OnUpdate()
{
    // 重力
    transform.velocity.y += 0.2f;

    // 移動
    transform.pos += transform.velocity;

    // 寿命
    if (--lifetime <= 0) {
        visible = false;
        active = false;
    }
}

void BrickPiece::OnDraw(float cameraX)
{
    if (!visible) return;
    const int PIECE_SIZE = 8;
    const int TILE_SIZE = 16;
    const int SPRITE_COLS = 32;

    // 1. 元となるブロックのスプライトの左上座標を取得
    int sx = (BLOCK_BRICK % SPRITE_COLS) * TILE_SIZE;
    int sy = (BLOCK_BRICK / SPRITE_COLS) * TILE_SIZE;

    // 2. ブロックの左上から8x8サイズの破片を描画
    DrawRectGraph(
        (int)(transform.pos.x - PIECE_SIZE / 2 - cameraX),
        (int)(transform.pos.y - PIECE_SIZE / 2),
        sx, sy, PIECE_SIZE, PIECE_SIZE,
        gTexMario, TRUE
    );
}
