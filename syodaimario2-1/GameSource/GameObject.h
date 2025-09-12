#pragma once
#include "Transform.h"
#include "Box.h"
#include "Vec2.h"
class GameObject
{
public:
    Transform transform;  ///< 位置・速度など
    Box collider;         ///< 当たり判定
    bool active = true;   ///< 有効フラグ
    bool visible = true;  ///< 描画フラグ

    GameObject();
    virtual ~GameObject();

    virtual void OnCreate() {}
    virtual void OnUpdate() {}
    virtual void OnDraw(float cameraX) {}

    virtual void Destroy();        ///< オブジェクト削除
    void UpdateCollider(); ///< collider を transform に同期
    // 派生クラスでこの関数をオーバーライドすることで、
    // 画面外でも更新を続けるか指定できるようになる
    virtual bool ShouldUpdateOffScreen() const { return false; }
};
