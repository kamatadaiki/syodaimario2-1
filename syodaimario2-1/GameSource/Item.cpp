#include "Item.h"
#include "project.h"

ItemBase::ItemBase(Vec2 pos) {
    transform.pos = pos;
    active = true;
    visible = true;
}

void ItemBase::OnUpdate() {
    transform.pos += transform.velocity;
    UpdateCollider();

    if (transform.pos.y > 240)
        active = false;
}

void ItemBase::OnDraw(float cameraX) {
    DrawSprite(transform.pos, GetSpriteID(), cameraX);
}

void ItemBase::ReadBlock(int x, int y) {
    transform.pos = { (float)x, (float)y };
    UpdateCollider();
}

void ItemBase::UpdateCollider() {
    collider.Set(transform.pos.x, transform.pos.y, 16, 16);
}