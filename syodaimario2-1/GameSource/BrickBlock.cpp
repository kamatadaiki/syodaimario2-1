#include "project.h"
#include "BrickBlock.h"

//=================================
// 下から叩かれたときの処理
//=================================
void BrickBlock::OnHitFromBelow(bool isSuperMario)
{
    if (state != State::Normal) return;
    if (isSuperMario) {
        // 破壊してブロック消滅
        active = false;
        state = State::Destroyed;

        // 破片を生成（4つ）
        Vec2 base = transform.pos;
        Stage::Instance().AddObject(std::move(std::make_unique<BrickPiece>(base, GameConfig::PIECE_VELOCITY_TOP_LEFT)));
        Stage::Instance().AddObject(std::move(std::make_unique<BrickPiece>(base, GameConfig::PIECE_VELOCITY_TOP_RIGHT)));
        Stage::Instance().AddObject(std::move(std::make_unique<BrickPiece>(base, GameConfig::PIECE_VELOCITY_BOTTOM_LEFT)));
        Stage::Instance().AddObject(std::move(std::make_unique<BrickPiece>(base, GameConfig::PIECE_VELOCITY_BOTTOM_RIGHT)));
    }
    else {
        // 小マリオなら通常のブロック揺れ演出だけ（ここは後で実装可能）
    }
}

//=================================
// 更新処理
//=================================
void BrickBlock::OnUpdate()
{
    if (state == State::Breaking) {
        // 破壊演出（例: タイマーで管理）
        if (--breakTimer <= 0) {
            state = State::Destroyed;
            active = false;  // 実際には削除
        }
    }
}

//=================================
// 描画処理
//=================================
void BrickBlock::OnDraw(float cameraX)
{
    if (state == State::Destroyed) return;

    if (state == State::Breaking) {

    }
    else {
        // 通常レンガ描画
        DrawSprite(transform.pos, spriteID, cameraX);
    }
}