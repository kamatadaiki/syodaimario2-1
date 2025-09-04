#pragma once
#include "Item.h"

class Star : public ItemBase
{
public:
    Star(Vec2 pos);
    ~Star() override = default;

    void OnCreate() override;
    void OnUpdate() override;

    int GetSpriteID() const override;

private:
    int jumpTimer;
};