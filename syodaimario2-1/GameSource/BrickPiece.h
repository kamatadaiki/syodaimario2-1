#pragma once
#include "GameObject.h"

class BrickPiece : public GameObject
{
public:
    BrickPiece(Vec2 pos, Vec2 vel);

    void OnUpdate() override;
    void OnDraw(float cameraX) override;

private:
    Vec2 velocity;
    int lifetime; // ê∂ë∂éûä‘
};
