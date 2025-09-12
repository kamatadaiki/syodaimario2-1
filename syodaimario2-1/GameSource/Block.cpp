#include "project.h"

void Block::OnCreate()
{
    collider.halfWidth = GameConfig::BLOCK_HALF_SIZE;
    collider.halfHeight = GameConfig::BLOCK_HALF_SIZE;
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
