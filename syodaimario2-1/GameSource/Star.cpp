#include "project.h"
#include "Star.h"

Star::Star(Vec2 pos) : ItemBase(pos), jumpTimer(0) {}


void Star::OnCreate() {
    transform.velocity = { 1.0f, -5.0f }; // Å‰‚É­‚µ’µ‚Ë‚é
    UpdateCollider();
}

void Star::OnUpdate() {
    jumpTimer++;
    if (jumpTimer > 30) {
        transform.velocity.y = -6.0f;
        jumpTimer = 0;
    }

    // d—Í
    transform.velocity.y += 0.5f;
    if (transform.velocity.y > 6.0f) transform.velocity.y = 6.0f;

    ItemBase::OnUpdate();
}

int Star::GetSpriteID() const {
    return ITEM_STAR;
}
