#include "project.h"
#include "SoilPipe.h"

    void SoilPipe::OnCreate() {
        active = true;
        collider.Set(transform.pos.x, transform.pos.y, 32, 32); // 2x2 ÉTÉCÉY
    }


    void SoilPipe::OnUpdate() {
        if (!active || !isGoal) return;
    }

    void SoilPipe::OnDraw(float cameraX) {
        int sprite = PLAYER_SMALL_IDLE;

		int spriteID = PIPE_TOP_LEFT;
        if (orientation == Orientation::Vertical) {
            // ècìyä«
            DrawSprite({ transform.pos.x, transform.pos.y },
                PIPE_TOP_LEFT, cameraX);
            DrawSprite({ transform.pos.x + 16, transform.pos.y },
                PIPE_TOP_RIGHT, cameraX);
            DrawSprite({ transform.pos.x, transform.pos.y + 16 },
                PIPE_BODY_LEFT, cameraX);
            DrawSprite({ transform.pos.x + 16, transform.pos.y + 16 },
                PIPE_BODY_RIGHT, cameraX);
        }
        else if (orientation == Orientation::Horizontal) {
            // â°ìyä«
            DrawSprite({ transform.pos.x, transform.pos.y },
                PIPE_LEFT_TOP, cameraX);
            DrawSprite({ transform.pos.x, transform.pos.y + 16 },
                PIPE_LEFT_BOTTOM, cameraX);
            DrawSprite({ transform.pos.x + 16, transform.pos.y },
                PIPE_BODY_TOP, cameraX);
            DrawSprite({ transform.pos.x + 16, transform.pos.y + 16 },
                PIPE_BODY_BOTTOM, cameraX);
        }
    }