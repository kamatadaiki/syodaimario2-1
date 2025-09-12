#include "LiftBlock.h"
#include "project.h"



LiftBlock::LiftBlock(Vec2 pos, float range, float speed)
    : Block(BLOCK_LIFT, pos), moveSpeed(speed)
{
    startY = 0;
    endY = range;   // ‰º‚É range •ª“®‚­
    currentY = pos.y;
    movingDown = true;
    transform.pos = pos;
}

void LiftBlock::OnCreate()
{
    collider.halfWidth = 8.0f;
    collider.halfHeight = 8.0f;
    UpdateCollider();
}

void LiftBlock::OnUpdate()
{
    if (movingDown)
    {
        currentY += moveSpeed;
        if (currentY >= endY)
        {
            // ˆê”Ô‰º‚É“’B ¨ ã‚É–ß‚·
            currentY = startY;
        }
    }
	deltaY = currentY - transform.pos.y;
    transform.pos.y = currentY;
    UpdateCollider();
}

void LiftBlock::OnDraw(float cameraX)
{
    int sprite = BLOCK_LIFT;
    DrawSprite(transform.pos, sprite, cameraX);
}