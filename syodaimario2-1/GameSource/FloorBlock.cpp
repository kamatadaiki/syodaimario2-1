#include "project.h"
void FloorBlock::OnDraw(float cameraX)
{
    blockID = BLOCK_SOLID;
    DrawSprite(transform.pos, blockID, cameraX);
}
