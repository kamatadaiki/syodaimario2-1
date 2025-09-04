#pragma once
#include "GameObject.h"
#include "project.h"

class CharBase : public GameObject
{
public:
    bool died = false;
    bool HitFloor = false;

    CharBase();
    virtual ~CharBase();

    void OnCreate() override;   ///< ‰Šú‰»ˆ—
    virtual void OnUpdate() override {}; ///< ”h¶‚ÅŽÀ‘•
    virtual void OnDraw(float cameraX) override {};   ///< ”h¶‚ÅŽÀ‘•
    virtual void Dead(){};

    float Gravity(bool HitFloor); ///< d—Í“K—p
};