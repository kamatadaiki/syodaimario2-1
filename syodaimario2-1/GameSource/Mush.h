#pragma once
#include "Item.h"

class Mush : public ItemBase
{
public:
    Mush(Vec2 pos);
    ~Mush() override = default;

    void OnCreate() override;
    void OnUpdate() override;

    int GetSpriteID() const override;
};