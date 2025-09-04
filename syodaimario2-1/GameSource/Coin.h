#pragma once
#include "Item.h"

// コインクラス
class Coin : public ItemBase
{
public:
    enum class State {
        Normal,
        Collected
    };

    State state;
    int animCounter;

    Coin(Vec2 pos);

    virtual int GetSpriteID() const override;

    virtual void OnCreate() override;
    virtual void OnUpdate() override;
	void OnDraw(float cameraX) override;
    virtual void ReadBlock(int x, int y) override;

    void Collect(); // 取得時に呼ばれる
};