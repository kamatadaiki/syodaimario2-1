#include "project.h"
#include "SoilPipe.h"

    void SoilPipe::OnCreate() {
        active = true;
        collider.Set(transform.pos.x + 8, transform.pos.y + 8, 32, 32);
		transform.pos.x += 8; // 土管の中心を合わせる
		transform.pos.y += 8;   
        UpdateCollider();
    }


    void SoilPipe::OnUpdate() {
        if (!active || !isGoal) return;
        Block::OnUpdate();
    }

    void SoilPipe::OnDraw(float cameraX) {
        // 基準座標(左上)から各スプライトの中心座標(pos + 8)を計算して渡す
        const float offset = 8.0f;

        if (orientation == Orientation::Vertical) {
            // 縦土管
            DrawSprite({ transform.pos.x - offset, transform.pos.y - offset },
                PIPE_TOP_LEFT, cameraX);
            DrawSprite({ transform.pos.x + offset, transform.pos.y - offset },
                PIPE_TOP_RIGHT, cameraX);
            DrawSprite({ transform.pos.x - offset, transform.pos.y + offset },
                PIPE_BODY_LEFT, cameraX);
            DrawSprite({ transform.pos.x + offset, transform.pos.y + offset },
                PIPE_BODY_RIGHT, cameraX);
        }
        else if (orientation == Orientation::Horizontal) {
            // 横土管
            DrawSprite({ transform.pos.x - offset, transform.pos.y - offset },
                PIPE_LEFT_TOP, cameraX);
            DrawSprite({ transform.pos.x - offset, transform.pos.y + offset },
                PIPE_LEFT_BOTTOM, cameraX);
            DrawSprite({ transform.pos.x + offset, transform.pos.y - offset },
                PIPE_BODY_TOP, cameraX);
            DrawSprite({ transform.pos.x + offset, transform.pos.y + offset },
                PIPE_BODY_BOTTOM, cameraX);
        }
    }