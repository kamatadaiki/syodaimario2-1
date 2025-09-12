#pragma once
#include "Enemy.h"

class Goomba : public Enemy {
public:
	float stepTimer = 0.0f; // 踏まれた後のタイマー

    Goomba();
    ~Goomba() override = default;

	void OnUpdate() override;
    void OnDraw(float cameraX) override;
    void OnStepped(const Vec2& playerPos) override;
};