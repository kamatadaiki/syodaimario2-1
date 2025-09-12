#pragma once
#include <memory>
#include <vector>
#include "GameObject.h"
#include "Player.h"
#include "Collision.h"
#include "project.h"

// マップの定数をヘッダーに移動
#define MAP_WIDTH 192
#define MAP_HEIGHT 14

class Stage
{
public:
    // --- Public Methods ---
    // シングルトンインスタンス取得
    static Stage& Instance() {
        static Stage instance;
        return instance;
    }
    Timer timer;

    // コピー禁止
    Stage(const Stage&) = delete;
    Stage& operator=(const Stage&) = delete;

    Stage() = default;
    ~Stage() = default;

    void OnCreate(); ///< 初期化処理
    void OnUpdate(); ///< 更新処理
    void OnDraw();   ///< 描画処理

    void AddObject(std::unique_ptr<GameObject> obj);
    bool GameReset();
    const std::vector<std::unique_ptr<GameObject>>& GetVecObj() const;
    void Reset();

private:
    // --- Private Methods ---
    void ReadMap(); ///< マップの読み込み
    void GoalEvent();
    float GetScroll();
    void PlayerItemCollision();
    void PlayerBlockCollision();
    void ItemBlockCollision();
    void PlayerEnemyCollision();
    void EnemyBlockCollision();

    // --- Member Variables ---
    Player player;
    Collision collsion;

    // グローバルだったマップ配列をメンバー変数に
    int m_Map[MAP_HEIGHT][MAP_WIDTH];

    // すべてのゲームオブジェクト
    std::vector<std::unique_ptr<GameObject>> VecObj; 

    // ハードコーディングされた数値を定数化
    static constexpr int START_TIME_SEC = 180;
    static constexpr float SCREEN_WIDTH = 640.0f;
    static constexpr float CAMERA_OFFSET_X = 128.0f;
    static constexpr float UPDATE_BUFFER = 64.0f;

    bool reset = false;
    bool GameOver = false;
    float cameraX = 0.0f;
    float deathTimer = 0.0f;
    int Debug = 0;
};