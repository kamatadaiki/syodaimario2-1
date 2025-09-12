#include "project.h"

CharBase::CharBase() = default;
CharBase::~CharBase() = default;

void CharBase::OnCreate()
{
    active = true;
    visible = true;
    died = false;
    HitFloor = false;

    // Transform 初期化
    transform.pos = { 0.0f, 0.0f };
    transform.velocity = { 0.0f, 0.0f };
    transform.speed = 0.0f;

    // Collider のデフォルトサイズ（プレイヤー/敵で上書き可能）
    collider.center = transform.pos;
    collider.halfWidth = DEFAULT_COLLIDER_HALF_WIDTH;
    collider.halfHeight = DEFAULT_COLLIDER_HALF_HEIGHT;
}

float CharBase::Gravity(bool HitFloor)
{
    if (!HitFloor)
    {
        transform.velocity.y += GRAVITY_ACCELERATION; // 下方向に加速
    }
    else
    {
        transform.velocity.y = 0.0f;
    }
	return transform.velocity.y;
}
