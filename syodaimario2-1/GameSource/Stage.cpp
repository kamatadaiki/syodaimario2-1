#include "Stage.h"
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <vector> // erase_if のために追加 (C++20)

//------------------------------------
// 初期化処理
//------------------------------------
void Stage::OnCreate()
{
    reset = false;
    GameOver = false;
    deathTimer = 0;
    cameraX = 0;

    player.OnCreate();
    ReadMap();
    timer.OnCreate();
    timer.Start(START_TIME_SEC);

    for (auto& obj : VecObj)
    {
        obj->OnCreate();
    }
}

//------------------------------------
// 更新処理
//------------------------------------
void Stage::OnUpdate()
{
    if (GameOver) return;

    if (CheckHitKey(KEY_INPUT_TAB) == 1 && CheckHitKey(KEY_INPUT_RETURN) == 1)
    {
        reset = true;
        return;
    }

    // --- カメラ座標の更新 ---
    if (!player.died && !player.GetGoal())
    {
        cameraX = player.transform.pos.x - CAMERA_OFFSET_X;
        if (cameraX < 0) cameraX = 0;
    }

    // --- オブジェクトの更新 (画面範囲内で) ---
    const float updateLeft = cameraX - UPDATE_BUFFER;
    const float updateRight = cameraX + SCREEN_WIDTH + UPDATE_BUFFER;

    for (auto& obj : VecObj)
    {
        if (obj->active)
        {
            if (obj->ShouldUpdateOffScreen())
            {
                obj->OnUpdate();
            }
            else // それ以外のオブジェクトは、従来通り画面範囲で更新を制御
            {
                float objLeft = obj->transform.pos.x - obj->collider.halfWidth;
                float objRight = obj->transform.pos.x + obj->collider.halfWidth;

                if (objRight >= updateLeft && objLeft <= updateRight) {
                    obj->OnUpdate();
                }
            }
        }
    }

    // --- プレイヤーの状態に応じたメインフロー ---
    if (player.died || player.GetGoal())
    {
        // プレイヤー死亡時・ゴール時の処理
        deathTimer++;
        player.OnUpdate();
        if (deathTimer > 180)
        {
            reset = true;
            deathTimer = 0;
        }
    }
    else
    {
        // 通常プレイ時の処理
        PlayerItemCollision();
        PlayerBlockCollision();
        PlayerEnemyCollision();
        EnemyBlockCollision();
        ItemBlockCollision();
        GoalEvent();
        player.OnUpdate();

        // タイマーの重複呼び出しを修正
        timer.OnUpdate();
        if (timer.IsTimeUp())
        {
            player.Dead();
        }
    }

    // 非アクティブなオブジェクトを一括削除 (C++20 の erase_if を使用)
    std::erase_if(VecObj, [](const auto& obj) {
        return !obj->active;
        });
}

//------------------------------------
// 描画処理
//------------------------------------
void Stage::OnDraw()
{
    if (GameOver) return;

    float drawLeft = cameraX;
    float drawRight = cameraX + SCREEN_WIDTH;

    for (auto& obj : VecObj)
    {
        if (obj->visible)
        {
            float objLeft = obj->transform.pos.x - obj->collider.halfWidth;
            float objRight = obj->transform.pos.x + obj->collider.halfWidth;

            if (objRight >= drawLeft && objLeft <= drawRight) {
                obj->OnDraw(cameraX);
            }
        }
    }
    player.OnDraw(cameraX);
    timer.OnDraw();
}

//------------------------------------
// マップ読み込み
//------------------------------------
void Stage::ReadMap()
{
    std::ifstream file("Assets/StageCsv/Map_full_with_coins.csv");
    if (!file) {
        printfDx("Map_full_with_coins.csv が開けません\n");
        return;
    }

    std::string line;
    for (int i = 0; i <= MAP_HEIGHT && std::getline(file, line); i++)
    {
        std::stringstream ss(line);
        std::string cell;
        int j = 0;

        while (std::getline(ss, cell, ',') && j <= MAP_WIDTH)
        {
            int val = std::stoi(cell);
            m_Map[i][j] = val;

            int x = j * 16; // X座標は「列番号 j」で計算
            int y = i * 16; // Y座標は「行番号 i」で計算

            switch (val)
            {
            case 1: VecObj.push_back(std::make_unique<FloorBlock>(Vec2{ (float)x,(float)y })); break;
            case 2: VecObj.push_back(std::make_unique<BrickBlock>(Vec2{ (float)x,(float)y })); break;
            case 3: VecObj.push_back(std::make_unique<BrickBlock>(Vec2{ (float)x,(float)y })); break;
            case 4: VecObj.push_back(std::make_unique<ItemBlock>(Vec2{ (float)x,(float)y }, ItemBlock::ItemType::MUSH)); break;
            case 5: VecObj.push_back(std::make_unique<ItemBlock>(Vec2{ (float)x,(float)y }, ItemBlock::ItemType::STAR)); break;
            case 6: VecObj.push_back(std::make_unique<ItemBlock>(Vec2{ (float)x,(float)y }, ItemBlock::ItemType::COIN)); break;
            case 7: {
                float range = 14.0f * 16.0f;
                float speed = 1.0f;
                VecObj.push_back(std::make_unique<LiftBlock>(Vec2{ (float)x,(float)y }, range, speed));
            } break;
            case 8: { // クリボー
                auto e = std::make_unique<Goomba>();
                e->transform.pos = Vec2{ (float)x, (float)y };
                VecObj.push_back(std::move(e));
            } break;
            case 9: { // ノコノコ
                auto e = std::make_unique<Koopa>();
                e->transform.pos = Vec2{ (float)x, (float)y };
                VecObj.push_back(std::move(e));
            } break;
            case 10: VecObj.push_back(std::make_unique<SoilPipe>(Vec2{ (float)x, (float)y }, SoilPipe::Orientation::Vertical)); break;
            case 11: VecObj.push_back(std::make_unique<SoilPipe>(Vec2{ (float)x, (float)y }, SoilPipe::Orientation::Horizontal)); break;
            case 20: VecObj.push_back(std::make_unique<SoilPipeLine>(Vec2{ (float)x, (float)y }, SoilPipeLine::Orientation::Vertical)); break;
            case 21: VecObj.push_back(std::make_unique<SoilPipeLine>(Vec2{ (float)x, (float)y }, SoilPipeLine::Orientation::Horizontal)); break;
            case 41: VecObj.push_back(std::make_unique<Mush>(Vec2{ (float)x,(float)y })); break;
            case 42: VecObj.push_back(std::make_unique<Star>(Vec2{ (float)x,(float)y })); break;
            case 43: VecObj.push_back(std::make_unique<Coin>(Vec2{ (float)x,(float)y })); break;
            default: break;
            }
            j++;
        }
    }
}

//------------------------------------
// ゲームオブジェクト取得
//------------------------------------
const std::vector<std::unique_ptr<GameObject>>& Stage::GetVecObj() const
{
    return VecObj;
}

//------------------------------------
// ゴールイベント
//------------------------------------
void Stage::GoalEvent()
{
    for (auto& obj : VecObj) {
        if (auto pipe = dynamic_cast<SoilPipe*>(obj.get())) {
            if (pipe->isGoal && player.collider.Intersects(pipe->collider)) {
                if (pipe->orientation == SoilPipe::Orientation::Horizontal && CheckHitKey(KEY_INPUT_RIGHT)) {
                    player.Goal = true;
                }
            }
        }
    }
    if (player.died)
    {
        Debug = DrawFormatString(0, 0, GetColor(255, 255, 255), "Died");
    }
    else if (player.GetGoal())
    {
        Debug = DrawFormatString(0, 0, GetColor(255, 255, 255), "Goal");
    }
}

//------------------------------------
// スクロール量取得
//------------------------------------
float Stage::GetScroll()
{
    return player.transform.pos.x / 16.0f + 128.0f / 16.0f;
}

//------------------------------------
// リセット判定
//------------------------------------
bool Stage::GameReset()
{
    return reset;
}

//------------------------------------
// オブジェクト追加
//------------------------------------
void Stage::AddObject(std::unique_ptr<GameObject> obj)
{
    VecObj.push_back(std::move(obj));
}

//------------------------------------
// リセット処理
//------------------------------------
void Stage::Reset() {
    VecObj.clear();
    reset = false;
    GameOver = false;
    player = Player();
    timer = Timer();
}

//--------------------------------
// プレイヤーとアイテムの衝突処理
//--------------------------------
void Stage::PlayerItemCollision()
{
    for (auto& obj : VecObj)
    {
        if (!obj->active) continue;

        if (auto mush = dynamic_cast<Mush*>(obj.get()))
        {
            if (player.collider.Intersects(mush->collider))
            {
                mush->active = false;
                player.PowerUp();
            }
        }
        else if (auto star = dynamic_cast<Star*>(obj.get()))
        {
            if (player.collider.Intersects(star->collider))
            {
                star->active = false;
                player.SetInvincible(600);
            }
        }
        else if (auto coin = dynamic_cast<Coin*>(obj.get()))
        {
            if (player.collider.Intersects(coin->collider))
            {
                coin->Collect();
                player.AddCoin();
            }
        }
    }
}

//--------------------------------
// プレイヤーとブロックの衝突処理
//--------------------------------
void Stage::PlayerBlockCollision()
{
    bool onGround = false;

    CollisionDir bestDir = CollisionDir::None;
    GameObject* bestBlock = nullptr;
    float maxOverlap = 0.0f;
    Vec2 bestPush{ 0,0 };

    for (auto& obj : VecObj)
    {
        if (!obj->active) continue;
        Block* block = dynamic_cast<Block*>(obj.get());
        if (!block) continue;

        CollisionDir dir = collsion.CollisionRectDir(*block, player.collider);
        if (dir == CollisionDir::None) continue;

        Vec2 pushVec = collsion.CollisionRectVec(*block, player.collider, dir);

        if (dir == CollisionDir::Bottom) {
            pushVec.x = 0;
            player.transform.pos += pushVec;
            player.UpdateCollider();
            onGround = true;

            if (LiftBlock* lift = dynamic_cast<LiftBlock*>(block)) {
                player.transform.pos.y += lift->GetDeltaY();
                player.UpdateCollider();
            }
            else {
                player.OnCollisionWithBlock(dir, block);
            }
        }
        else {
            float overlap = fabs(pushVec.x) + fabs(pushVec.y);
            if (overlap > maxOverlap) {
                maxOverlap = overlap;
                bestDir = dir;
                bestBlock = block;
                bestPush = pushVec;
            }
        }
    }

    if (bestBlock) {
        player.transform.pos += bestPush;
        player.UpdateCollider();
        player.OnCollisionWithBlock(bestDir, bestBlock);

        if (bestDir == CollisionDir::Top) {
            if (auto brick = dynamic_cast<BrickBlock*>(bestBlock)) {
                brick->OnHitFromBelow(player.IsBig());
            }
        }
    }

    player.HitFloor = onGround;
}

//--------------------------------
// アイテムとブロックの衝突処理
//--------------------------------
void Stage::ItemBlockCollision()
{
    for (auto& itemObj : VecObj)
    {
        if (!itemObj->active) continue;

        auto item = dynamic_cast<ItemBase*>(itemObj.get());
        if (!item) continue;

        bool onGround = false;

        for (auto& blockObj : VecObj)
        {
            if (!blockObj->active) continue;
            auto block = dynamic_cast<Block*>(blockObj.get());
            if (!block) continue;
            if (itemObj.get() == blockObj.get()) continue; // 自分自身とは衝突しない
            CollisionDir dir = collsion.CollisionRectDir(*block, item->collider);
            if (dir == CollisionDir::None) continue;

            Vec2 pushVec = collsion.CollisionRectVec(*block, item->collider, dir);
            item->transform.pos += pushVec;
            item->UpdateCollider();

            if (dir == CollisionDir::Bottom)
            {
                onGround = true;
                item->transform.velocity.y = 0;
            }

            if (dir == CollisionDir::Left || dir == CollisionDir::Right)
            {
                if (auto mush = dynamic_cast<Mush*>(item))
                {
                    mush->transform.velocity.x *= -1.0f;
                }
            }
        }

        if (onGround)
        {
            item->transform.velocity.y = 0.0f;
        }
    }
}

//--------------------------------
// プレイヤーと敵の衝突処理
//--------------------------------
void Stage::PlayerEnemyCollision()
{
    if (player.GetInvincibleTimer() != 0) return;

    for (auto& obj : VecObj)
    {
        if (!obj->active) continue;

        auto enemy = dynamic_cast<Enemy*>(obj.get());
        if (!enemy) continue;

        if (!player.collider.Intersects(enemy->collider)) continue;

        CollisionDir dir = collsion.CollisionRectDir(*enemy, player.collider, player.transform.velocity.y);
        Vec2 pushVec = collsion.CollisionRectVec(*enemy, player.collider, dir);

        switch (dir)
        {
        case CollisionDir::Bottom: // === 上から踏んだ ===
            enemy->OnStepped(player.transform.pos);
            if (enemy->GetState() == Enemy::State::Move) {
                player.transform.velocity.y = -5.0f;
                player.HitFloor = false;
            }
            else {
                player.transform.velocity.y = -2.0f;
            }
            player.transform.pos.y += pushVec.y;
            break;

        case CollisionDir::Top: // === 下から当たった ===
            player.TakeDamage();
            player.transform.pos.y += pushVec.y;
            break;

        case CollisionDir::Left:
        case CollisionDir::Right: // === 横から衝突 ===
            if (auto koopa = dynamic_cast<Koopa*>(enemy))
            {
                if (koopa->GetKoopaState() == Koopa::KoopaState::Vase)
                {
                    int kickDir = (player.transform.pos.x < enemy->transform.pos.x) ? 1 : -1;
                    koopa->OnKicked(kickDir);
                }
                else if (koopa->GetKoopaState() == Koopa::KoopaState::VaseMove)
                {
                    player.TakeDamage();
                }
                else
                {
                    player.TakeDamage();
                }
            }
            else
            {
                player.TakeDamage();
            }
            player.transform.pos.x += pushVec.x;
            break;

        default: break;
        }
    }
}
//--------------------------------
// 敵とブロックの衝突処理
//--------------------------------
void Stage::EnemyBlockCollision()
{
    for (auto& enemyObj : VecObj)
    {
        if (!enemyObj || !enemyObj->active) continue;

        auto enemy = dynamic_cast<Enemy*>(enemyObj.get());
        if (!enemy) continue;

        bool onGround = false;

        for (auto& blockObj : VecObj)
        {
            if (!blockObj->active) continue;
            auto block = dynamic_cast<Block*>(blockObj.get());
            if (!block) continue;
            if (enemyObj.get() == blockObj.get()) continue;

            CollisionDir dir = collsion.CollisionRectDir(*block, enemy->collider, enemy->transform.velocity.y);
            if (dir == CollisionDir::None) continue;

            Vec2 pushVec = collsion.CollisionRectVec(*block, enemy->collider, dir);

            if (dir == CollisionDir::Bottom)
            {
                enemy->transform.pos.y += pushVec.y;
                enemy->transform.velocity.y = 0;
                onGround = true;
            }
            else if (dir == CollisionDir::Top)
            {
                enemy->transform.pos.y += pushVec.y;
                enemy->transform.velocity.y = 0;
            }
            else if (dir == CollisionDir::Left || dir == CollisionDir::Right)
            {
                bool blockDestroyed = false;

                auto koopa = dynamic_cast<Koopa*>(enemy);
                if (koopa && koopa->GetKoopaState() == Koopa::KoopaState::VaseMove)
                {
                    auto brickBlock = dynamic_cast<BrickBlock*>(block);
                    if (brickBlock)
                    {
                        brickBlock->OnHitFromBelow(true);
                        blockDestroyed = true;
                    }
                }

                if (!blockDestroyed)
                {
                    enemy->transform.pos.x += pushVec.x * 1.5f;
                    enemy->SetDirection(enemy->GetDirection() * -1);
                }
            }
            enemy->UpdateCollider();
        }

        enemy->HitFloor = onGround;
    }
}