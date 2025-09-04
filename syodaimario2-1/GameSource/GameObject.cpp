#include "GameObject.h"

// ---------------- GameObject ----------------
GameObject::GameObject()
    : active(true), visible(true)
{
}
GameObject::~GameObject() {}

void GameObject::Destroy() {
    active = false;
    visible = false;
}

void GameObject::UpdateCollider() {
    collider.center = transform.pos;
}
