#pragma once
// C++ 標準
#include <memory>
#include <vector>
#include <string>
#include <cmath>

// DxLib
#include "DxLib.h"

// 基本構造体（低レイヤ）
#include "Vec2.h"
#include "Transform.h"
#include "Box.h"
#include "Timer.h"

// スプライトID定義 
#include "SpriteID.h"
#include "GameObject.h"
#include "Collision.h"
#include "GameConfig.h"

// ここから上位（必要に応じて）
#include "CharBase.h"
#include "Item.h"
#include "Block.h"
#include "FloorBlock.h"
#include "ItemBlock.h"
#include "BrickPiece.h"
#include "BrickBlock.h"
#include "SoilPipe.h"
#include "SoilPipeLine.h"
#include "LiftBlock.h"
#include "Player.h"
#include "Enemy.h"
#include "Goomba.h"
#include "Koopa.h"
#include "Mush.h"
#include "Star.h"
#include "Coin.h"
#include "Stage.h"
#include "InputReader.h"


extern int gTexMario; 
void LoadMarioTextures();
// ==== 共通描画関数 ====
// pos = ワールド座標
// cameraX = スクロールオフセット
inline void DrawSprite(Vec2 pos, int spriteID, float cameraX = 0.0f) {
    const int TILE_SIZE = 16;
    const int SPRITE_COLS = 32;

    int sx = (spriteID % SPRITE_COLS) * TILE_SIZE;
    int sy = (spriteID / SPRITE_COLS) * TILE_SIZE;

    DrawRectGraph(
        (int)(pos.x - TILE_SIZE / 2 - cameraX),  // 中心から横を合わせる
        (int)(pos.y - TILE_SIZE / 2),               // 足元に合わせる（高さ16分上にずらす）
        sx, sy, TILE_SIZE, TILE_SIZE,
        gTexMario, TRUE
    );
}
// ==== キャラクター用描画関数 ====
// pos      = 中心座標
// spriteID = スプライトシート上の番号
// big      = trueなら16x32、大きいマリオ
// facingLeft = trueなら左向き
// cameraX  = スクロールオフセット
inline void DrawCharacterSprite(const Vec2& pos,const int& spriteID,const bool& big,const bool& facingLeft, float cameraX = 0.0f) {
    const int SPRITE_COLS = 32;
    const int TILE_SIZE = 16;

    int width = TILE_SIZE;
    int height = big ? TILE_SIZE * 2 : TILE_SIZE;

    int sx = (spriteID % SPRITE_COLS) * TILE_SIZE;
    int sy = (spriteID / SPRITE_COLS) * TILE_SIZE;

    DrawRectGraph(
        (int)(pos.x - width / 2 - cameraX),
        (int)(pos.y - height / 2),
        sx, sy, width, height,
        gTexMario,
        TRUE,           // TransFlag: TRUEなら透過
        facingLeft,     // ReverseXFlag: 左右反転
        FALSE           // ReverseYFlag: 上下反転なし
    );
}

inline int ResolvePlayerSpriteID(int smallSpriteID, bool isBig) {
    if (!isBig) return smallSpriteID;
	int bigSpriteID = SPRITE_ID(2,0); // 仮の変換ルール
    // 例: 大きいマリオのスプライトは小さいマリオの +32 にある場合
    return smallSpriteID - bigSpriteID;
}

// ==== プレイヤー用描画関数 ====
// pos       = ワールド座標（足元基準）
// baseSpriteID = 小さいマリオのSpriteID
// isBig     = 大きい状態なら true
// cameraX   = スクロールオフセット
// facingLeft= 左を向いているなら true
inline void DrawPlayerSprite(Vec2 pos, int baseSpriteID, bool isBig, bool facingLeft, float cameraX = 0.0f) {
    const int SPRITE_COLS = 32;
    const int TILE_SIZE = 16;

    // === IDを解決 ===
    int spriteID = ResolvePlayerSpriteID(baseSpriteID, isBig);

    int width = TILE_SIZE;
    int height = isBig ? TILE_SIZE * 2 : TILE_SIZE;

    int sx = (spriteID % SPRITE_COLS) * TILE_SIZE;
    int sy = (spriteID / SPRITE_COLS) * TILE_SIZE;

    DrawRectGraph(
        (int)(pos.x - width / 2 - cameraX),
        (int)(pos.y - height / 2),
        sx, sy, width, height,
        gTexMario, TRUE, facingLeft
    );
}