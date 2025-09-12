#include "project.h"
#include "Mush.h"

Mush::Mush(Vec2 pos) : ItemBase(pos) {
    transform.pos = pos;
	UpdateCollider();
}

void Mush::OnCreate() {
    transform.velocity = { 1.0f, 0.0f }; // 右に移動開始
    UpdateCollider();
}

void Mush::OnUpdate() {
    transform.velocity.y = 2.0f; // 重力
    transform.velocity.x = 0.5f; // 重力
    ItemBase::OnUpdate();
}

int Mush::GetSpriteID() const {
    return ITEM_MUSH;
}