#pragma once
#include "Vec2.h"
#include "Box.h"

class GameObject;
enum class CollisionDir
{
    None,
    Top,    ///< 上から踏んだ
    Bottom, ///< 下からぶつかった
    Left,   ///< 左からぶつかった
    Right   ///< 右からぶつかった
};

class Collision
{
public:
    Collision();
    ~Collision();

    ///< 衝突方向を返す（マリオ用）
    CollisionDir CollisionRectDir(const GameObject& obj, const Box& myBox, float velocityY = 0);

    ///< 押し出しベクトルを返す
    Vec2 CollisionRectVec(const GameObject& obj, const Box&, const CollisionDir& dir);
};