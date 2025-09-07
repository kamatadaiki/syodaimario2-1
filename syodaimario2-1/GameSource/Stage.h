#pragma once
#include <memory>
#include <vector>
#include "GameObject.h"
#include "Player.h"
#include "Collision.h"
#include "project.h"

class Stage
{
    Timer timer;
    int Debug = 0;
    bool GameOver = false;

    std::vector<std::unique_ptr<GameObject>> VecObj; ///< すべてのゲームオブジェクト
    std::vector<GameObject*> Obj;                    ///< 敵など一部参照保持
    const int startTime = 180; ///< スタート時の時間（秒）
    int lastTimeUpdate = 0;
    float timerAccumulator = 0.0f; ///< 時間を蓄積する変数（秒単位）
    int lastFrameTime = 0;         ///< 前のフレームの時刻（ミリ秒）
    int stageTime = 0;         ///< ステージの残り時間（秒）
    Player player;  ///< プレイヤー本体
    Collision collsion;

    float cameraX = 0.0f;      ///< カメラの左端座標
    float screenWidth = 640.0f; ///< 画面幅（例：640px）    float cameraX = 0.0f; ///< 横スクロール用のカメラ位置
    float deathTimer = 0.0f; 
public:
    bool reset = false;

	// シングルトンインスタンス取得
    static Stage& Instance() {
        static Stage instance; // 1度だけ生成される
        return instance;
    }

    // コピー禁止
    Stage(const Stage&) = delete;
    Stage& operator=(const Stage&) = delete;

    Stage() = default;
    ~Stage() = default;

    void OnCreate(); ///< 初期化処理
    void OnUpdate(); ///< 更新処理
    void OnDraw();   ///< 描画処理

    void ReadMap(); ///< マップの読み込み

    const std::vector<std::unique_ptr<GameObject>>& GetVecObj() const;

    void GoalEvent();
    float GetScroll();
    bool GameReset();
    void AddObject(std::unique_ptr<GameObject> obj);
    void PlayerItemCollision();
    void PlayerBlockCollision();
    void ItemBlockCollision();
    void PlayerEnemyCollision();
    void EnemyBlockCollision();
    void Reset() {
        VecObj.clear();
        Obj.clear();
        reset = false;
        GameOver = false;
        player = Player();
        timer = Timer();
    }
};
