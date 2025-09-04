#include "project.h"

void Block::OnCreate()
{
    collider.halfWidth = 8.0f;   // 16x16
    collider.halfHeight = 8.0f;
}

void Block::OnUpdate()
{
    UpdateCollider();
}

void Block::OnDraw(float cameraX)
{
}

void Block::ReadBlock(int x, int y)
{
    transform.pos.x = (float)x;
    transform.pos.y = (float)y;
    UpdateCollider();
}
