#include "Stage.h"
#include <fstream>      // 追加: std::ifstream の完全な型を利用するため
#include <sstream>      // 追加: std::stringstream
#include <string>       // 追加: std::string
#include <algorithm>    // 追加: std::remove
#define MAP_SIZE 16
#define MAP_WIDTH 192
#define MAP_HEIGHT 14

int m_Map[MAP_HEIGHT][MAP_WIDTH];

//------------------------------------
// 初期化処理
//------------------------------------
void Stage::OnCreate()
{
    reset = false;
    GameOver = false;

    player.OnCreate();
    ReadMap();
    timer.OnCreate();
    timer.Start(startTime); // 400秒でタイマーを開始するだけ！
    lastFrameTime = GetNowCount(); // ← 現在の時刻で初期化
    for (auto& obj : VecObj)
    {
        obj->OnCreate();;
    }
}

//------------------------------------
// 更新処理
//------------------------------------
void Stage::OnUpdate()
{
    if (!GameOver)
    {
        // 各オブジェクト更新
        for (auto it = VecObj.begin(); it != VecObj.end(); )
        {
            if ((*it)->active)
            {
                (*it)->OnUpdate();
                ++it;
            }
            else
            {
                // --- 敵なら Obj からも削除 ---
                GameObject* raw = it->get();
                Obj.erase(std::remove(Obj.begin(), Obj.end(), raw), Obj.end());

                it = VecObj.erase(it);
            }
        }
        if (player.died || player.GetGoal())
        {
            deathTimer++;
            player.OnUpdate();
            if (deathTimer > 180)  // 約3秒後にリセット
            {
                reset = true;
                deathTimer = 0;
            }
        }
        else
        {
            // 衝突判定
            PlayerItemCollision();
            PlayerBlockCollision();
            PlayerEnemyCollision();
            EnemyBlockCollision();
            ItemBlockCollision();
            GoalEvent();
            timer.OnUpdate();
            player.OnUpdate();
            // プレイヤーに追従
            cameraX = player.transform.pos.x - 128.0f;
            if (cameraX < 0) cameraX = 0;
            // 1. 毎フレームの経過時間(デルタタイム)を計算
            timer.OnUpdate(); // タイマー自身に更新させる

            // 時間切れかタイマーに問い合わせる
            if (timer.IsTimeUp())
            {
                player.Dead();
            }
        }
    }

    if (CheckHitKey(KEY_INPUT_TAB) == 1 && CheckHitKey(KEY_INPUT_RETURN) == 1)
    {
        reset = true;
    }
}

//------------------------------------
// 描画処理
//------------------------------------
void Stage::OnDraw()
{
    if (!GameOver)
    {
        float left = cameraX;
        float right = cameraX + screenWidth;

        // オブジェクトを描画するか判定
        for (auto& obj : VecObj)
        {
            if (!obj->visible) continue;

            float objLeft = obj->transform.pos.x - obj->collider.halfWidth;
            float objRight = obj->transform.pos.x + obj->collider.halfWidth;

            if (objRight >= left && objLeft <= right) {
                obj->OnDraw(cameraX);
            }
        }

        // プレイヤーは常に描画
        player.OnDraw(cameraX);
        timer.OnDraw();
    }
}

//------------------------------------
// マップ読み込み
//------------------------------------
void Stage::ReadMap()
{
    std::ifstream file("Assets/StageCsv/Map_full_with_coins.csv");
    if (!file) {
        printfDx("Map_full.csv が開けません\n");
        return;
    }

    std::string line;
    for (int i = 0; i < MAP_HEIGHT && std::getline(file, line); i++)
    {
        std::stringstream ss(line);
        std::string cell;
        int j = 0;

        while (std::getline(ss, cell, ',') && j < MAP_WIDTH)
        {
            int val = std::stoi(cell);
            m_Map[i][j] = val;

            int x = j * MAP_SIZE;
            int y = i * MAP_SIZE;

            switch (val)
            {
            case 1: VecObj.push_back(std::make_unique<FloorBlock>(Vec2{ x,y })); break;
            case 2: VecObj.push_back(std::make_unique<BrickBlock>(Vec2{ x,y })); break;
            case 3: VecObj.push_back(std::make_unique<BrickBlock>(Vec2{ x,y })); break;
            case 4: VecObj.push_back(std::make_unique<ItemBlock>(Vec2{ x,y },ItemBlock::ItemType::MUSH)); break;
            case 5: VecObj.push_back(std::make_unique<ItemBlock>(Vec2{ x,y }, ItemBlock::ItemType::STAR)); break;
            case 6: VecObj.push_back(std::make_unique<ItemBlock>(Vec2{ x,y }, ItemBlock::ItemType::COIN)); break;
            case 7: {
                float range = 14.0f * 16.0f;
                float speed = 1.0f;
                VecObj.push_back(std::make_unique<LiftBlock>(Vec2{ x,y }, range, speed));
            } break;
            case 10: // 静的な縦土管
                VecObj.push_back(std::make_unique<SoilPipe>(
                    Vec2{ x, y },
                    SoilPipe::Orientation::Vertical
                ));
                break;
            case 11: // 静的な横土管
                VecObj.push_back(std::make_unique<SoilPipe>(
                    Vec2{ x, y },
                    SoilPipe::Orientation::Horizontal
                ));
                break;
            case 20: // 縦方向のパイプライン
                VecObj.push_back(std::make_unique<SoilPipeLine>(
                    Vec2{ (float)x, (float)y },
                    SoilPipeLine::Orientation::Vertical
                ));
                break;
            case 21: // 横方向のパイプライン
                VecObj.push_back(std::make_unique<SoilPipeLine>(
                    Vec2{ (float)x, (float)y },
                    SoilPipeLine::Orientation::Horizontal
                ));
                break;
            case 41: VecObj.push_back(std::make_unique<Mush>(Vec2{ x,y })); break;
            case 42: VecObj.push_back(std::make_unique<Star>(Vec2{ x,y })); break;
            case 43: VecObj.push_back(std::make_unique<Coin>(Vec2{ x,y })); break;
            case 8: {
                auto e = std::make_unique<Enemy>();
                Obj.push_back(e.get());
                VecObj.push_back(std::move(e));
            } break;
            default: break; // 0など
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
    return player.transform.pos.x / MAP_SIZE + 128 / MAP_SIZE;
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
                player.SetInvincible(600); // 例: 600フレーム無敵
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
            pushVec.x = 0; // 横押しを無視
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
            // Top / Left / Right は「一番重なりが大きいもの」だけ後で処理
            float overlap = fabs(pushVec.x) + fabs(pushVec.y);
            if (overlap > maxOverlap) {
                maxOverlap = overlap;
                bestDir = dir;
                bestBlock = block;
                bestPush = pushVec;
            }
        }
    }

    // Top / 横 衝突は 1 つだけ採用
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
    for (auto& obj : VecObj)
    {
        if (!obj->active) continue;

        // ItemBase 継承のアイテムのみ対象
        auto item = dynamic_cast<ItemBase*>(obj.get());
        if (!item) continue;

        bool onGround = false;

        for (auto& blockObj : VecObj)
        {
            if (!blockObj->active) continue;
            auto block = dynamic_cast<Block*>(blockObj.get());
            if (!block) continue;

            // 衝突方向を取得
            CollisionDir dir = collsion.CollisionRectDir(*block, item->collider);
            if (dir == CollisionDir::None) continue;

            // 押し出しベクトルで位置補正
            Vec2 pushVec = collsion.CollisionRectVec(*block, item->collider, dir);
            item->transform.pos += pushVec;
            item->UpdateCollider();

            // 下方向に当たった場合は接地フラグON
            if (dir == CollisionDir::Bottom)
            {
                onGround = true;
                item->transform.velocity.y = 0;
            }

            // 左右に当たった場合は反転（Mushなど）
            if (dir == CollisionDir::Left || dir == CollisionDir::Right)
            {
                // Mush のみ左右反転
                if (auto mush = dynamic_cast<Mush*>(item))
                {
                    mush->transform.velocity.x *= -1.0f;
                }
            }
        }

        // Star など床に接地したら止まる処理（必要に応じて）
        if (onGround)
        {
            item->transform.velocity.y = 0.0f;
        }
    }
}

//--------------------------------
// プレイヤーと敵の衝突処理（ノコノコ対応 改善版）
//--------------------------------
void Stage::PlayerEnemyCollision()
{
	if (player.GetInvincibleTimer() != 0) return; // 無敵中は衝突無効
    for (auto* obj : Obj)
    {
        if (!obj || !obj->active) continue;

        auto enemy = dynamic_cast<Enemy*>(obj);
        if (!enemy) continue;

        // AABB判定（まずは重なり確認）
        if (!player.collider.Intersects(enemy->collider)) continue;

        // 衝突方向を取得
        CollisionDir dir = collsion.CollisionRectDir(*enemy, player.collider, player.transform.velocity.y);

        // 押し出しベクトルを計算（位置補正用）
        Vec2 pushVec = collsion.CollisionRectVec(*enemy, player.collider, dir);

        if (dir == CollisionDir::Bottom) // === 上から踏んだ ===
        {
            if (enemy->GetState() == Enemy::State::Move)
            {
                // 通常ノコノコを踏むと甲羅になる
                enemy->OnStepped(player.transform.pos);
            }
            else if (enemy->GetState() == Enemy::State::VaseMove)
            {
                // 動いている甲羅を踏む → 静止
                enemy->OnStepped(player.transform.pos);
            }

            player.transform.velocity.y = -5.0f; // 踏みつけ反発
            player.HitFloor = false;

            // 位置補正で敵にめり込まないように
            player.transform.pos.y += pushVec.y;
        }
        else if (dir == CollisionDir::Top) // === 下から当たった ===
        {
            player.TakeDamage();
            player.transform.pos.y += pushVec.y; // めり込み防止
        }
        else if (dir == CollisionDir::Left || dir == CollisionDir::Right) // 横から衝突
        {
            if (enemy->GetState() == Enemy::State::Vase)
            {
                // 静止甲羅をキック
                int kickDir = (player.transform.pos.x < enemy->transform.pos.x) ? 1 : -1;
                enemy->OnKicked(kickDir);
            }
            else if (enemy->GetState() == Enemy::State::VaseMove)
            {
                // 動いている甲羅に当たったらダメージ
                player.TakeDamage();
            }
            else
            {
                // 通常敵に横から衝突 → ダメージ
                player.TakeDamage();
            }

            // 横方向の位置補正を追加
            player.transform.pos.x += pushVec.x;
        }
    }
}

//--------------------------------
// 敵とブロックの衝突処理（改善版）
//--------------------------------
void Stage::EnemyBlockCollision()
{
    for (auto* obj : Obj)
    {
        if (!obj || !obj->active) continue;

        auto enemy = dynamic_cast<Enemy*>(obj);
        if (!enemy) continue;

        bool onGround = false;

        for (auto& blockObj : VecObj)
        {
            if (!blockObj->active) continue;
            if (dynamic_cast<Block*>(blockObj.get()) == nullptr) continue;

            // 衝突方向を取得
            CollisionDir dir = collsion.CollisionRectDir(*blockObj, enemy->collider, enemy->transform.velocity.y);
            if (dir == CollisionDir::None) continue;

            // 押し出しベクトル
            Vec2 pushVec = collsion.CollisionRectVec(*blockObj, enemy->collider, dir);

            // === 縦優先 ===
            if (dir == CollisionDir::Bottom)
            {
                // 足場に乗った
                enemy->transform.pos.y += pushVec.y;
                enemy->transform.velocity.y = 0;
                onGround = true;
            }
            else if (dir == CollisionDir::Top)
            {
                // 下から当たった → 頭ぶつけ
                enemy->transform.pos.y += pushVec.y;
                enemy->transform.velocity.y = 0;
            }
            else if (dir == CollisionDir::Left || dir == CollisionDir::Right)
            {
                // 横から衝突 → 押し戻す
                enemy->transform.pos.x += pushVec.x * 1.5f;

                // 反転処理（壁に当たったら方向転換）
                enemy->direction *= -1;
            }

            enemy->UpdateCollider();
        }

        enemy->HitFloor = onGround;
    }
}