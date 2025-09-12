#pragma once
#include "Enemy.h"

class Koopa : public Enemy {
public:
    enum class KoopaState {
        Move,
        Vase,
        VaseMove,
        Dead
    };

private:
    KoopaState koopaState;
    float vaseSpeed;
    int revivalTimer = 0;
public:
    Koopa();
    ~Koopa() override = default;

    void OnUpdate() override;
    void OnDraw(float cameraX) override;
    void OnStepped(const Vec2& playerPos) override;
    void OnKicked(int dir) override;
    // Koopa ‚Ìó‘Ô‚ğæ“¾‚·‚éƒQƒbƒ^[‚ğ’Ç‰Á
    KoopaState GetKoopaState() const { return koopaState; }
};