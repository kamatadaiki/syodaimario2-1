#pragma once
#include "GameObject.h"

class ItemBase : public GameObject
{
public:
    ItemBase(Vec2 pos);
    virtual ~ItemBase() = default;

    virtual int GetSpriteID() const = 0;

    virtual void OnCreate() override = 0;
    virtual void OnUpdate() override;
    void OnDraw(float cameraX) override;

    virtual void ReadBlock(int x, int y);
    void UpdateCollider();
};