#include <cmath> 
#include "Collision.h"
#include "GameObject.h"

Collision::Collision() {}
Collision::~Collision() {}

CollisionDir Collision::CollisionRectDir(const GameObject& obj, const Box& myBox, float velocityY)
{
    if (!myBox.Intersects(obj.collider))
        return CollisionDir::None;

    float dx = myBox.center.x - obj.collider.center.x;
    float dy = myBox.center.y - obj.collider.center.y;

    float overlapX = (myBox.halfWidth + obj.collider.halfWidth) - std::abs(dx);
    float overlapY = (myBox.halfHeight + obj.collider.halfHeight) - std::abs(dy);

    float stompBias = 4.0f;
    float myBottom = myBox.center.y + myBox.halfHeight;
    float myTop = myBox.center.y - myBox.halfHeight;
    float objTop = obj.collider.center.y - obj.collider.halfHeight;
    float objBottom = obj.collider.center.y + obj.collider.halfHeight;

    // ====== 足で踏んだ ======
    if (velocityY > 0 && myBottom <= objTop + stompBias)
        return CollisionDir::Bottom;

    // ====== 頭でぶつかった ======
    if (velocityY < 0 && myTop >= objBottom - stompBias)
        return CollisionDir::Top;

    // ====== 押し出し量で決定 ======
    if (overlapX < overlapY)
        return (dx > 0) ? CollisionDir::Right : CollisionDir::Left;
    else
        return (dy > 0) ? CollisionDir::Top : CollisionDir::Bottom;
}

Vec2 Collision::CollisionRectVec(const GameObject& obj, const Box& myBox,const CollisionDir& dir)
{
    Vec2 vec{ 0, 0 };
    if (!myBox.Intersects(obj.collider))
        return vec;

    float dx = myBox.center.x - obj.collider.center.x;
    float dy = myBox.center.y - obj.collider.center.y;

    float overlapX = (myBox.halfWidth + obj.collider.halfWidth) - std::abs(dx);
    float overlapY = (myBox.halfHeight + obj.collider.halfHeight) - std::abs(dy);

    switch (dir)
    {
    case CollisionDir::Left:   vec.x = -overlapX; break;
    case CollisionDir::Right:  vec.x = overlapX; break;
    case CollisionDir::Top:    vec.y = overlapY; break;
    case CollisionDir::Bottom: vec.y = -overlapY; break;
    default: break;
    }

    return vec;
}