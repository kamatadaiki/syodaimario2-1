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
    collider.halfWidth = 8.0f;
    collider.halfHeight = 16.0f;
}

float CharBase::Gravity(bool HitFloor)
{
	float maxgravity = 0.49f; // 最大落下速度
    if (!HitFloor)
    {
        transform.velocity.y += maxgravity; // 下方向に加速
    }
    else
    {
        transform.velocity.y = 0.0f;
    }
	return transform.velocity.y;
}
