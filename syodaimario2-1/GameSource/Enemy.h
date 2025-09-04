#pragma once
#include "CharBase.h"
class Enemy : public CharBase
{
public:
    enum class State {
        Move,       ///< ’ÊíˆÚ“®
        Vase,       ///< b—…‚É‚±‚à‚Á‚½ó‘Ô
        VaseMove,   ///< b—…‚ª“®‚¢‚Ä‚¢‚éó‘Ô
        Dead        ///< Á–Å
    };
    int direction;      ///< -1:¶, +1:‰E
    State state;

private:
    int timeCounter;
    float speed;        ///< ’ÊíˆÚ“®‘¬“x
    float vaseSpeed;    ///< b—…ˆÚ“®‘¬“x
    int animFrame = 0;
    bool isBig = false;
public:
    Enemy();
    ~Enemy() override = default;

    void OnCreate() override;
    void OnUpdate() override;
    void OnDraw(float cameraX) override;
    void Dead() override;

    void ReadBlock(int x, int y);

    // ó‘ÔŠÇ—
    void SetState(State s) { state = s; }
    State GetState() const { return state; }

    void OnStepped(const Vec2& playerPos);      ///< “¥‚Ü‚ê‚½‚Æ‚«‚Ìˆ—
    void OnKicked(int dir);///< ƒLƒbƒN‚³‚ê‚½‚Æ‚«
};
