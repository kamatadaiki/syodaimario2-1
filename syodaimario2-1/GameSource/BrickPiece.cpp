#include "BrickPiece.h"
#include "DxLib.h"

BrickPiece::BrickPiece(Vec2 pos, Vec2 vel)
{
    transform.pos = pos;
    velocity = vel;
    active = true;
    lifetime = 60; // 60ƒtƒŒ[ƒ€‚ÅÁ‚¦‚é
}

void BrickPiece::OnUpdate()
{
    if (!active) return;

    // d—Í
    velocity.y += 0.2f;

    // ˆÚ“®
    transform.pos += velocity;

    // õ–½
    if (--lifetime <= 0) {
        active = false;
    }
}

void BrickPiece::OnDraw(float cameraX)
{
    if (!active) return;

    int size = 8;
    DrawBox(
        (int)(transform.pos.x - size / 2 - cameraX),
        (int)(transform.pos.y - size / 2),
        (int)(transform.pos.x + size / 2 - cameraX),
        (int)(transform.pos.y + size / 2),
        GetColor(200, 100, 50), TRUE
    );
}
