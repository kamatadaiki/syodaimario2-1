#include "Timer.h"
#include "project.h"

Timer::Timer()
{
	// コンストラクタで変数を初期化
	x = 0.0f;
	y = 0.0f;
	Graph = 0;
	time = 0;
	isRunning = false;
	lastTimeUpdate = 0;
	startTime = 0;
}

void Timer::OnCreate()
{
	totalFrames = 0;
	x = 180.0f;
	y = 4.0f;
	Graph = LoadGraph("Assets/Texturemario.png");
}

void Timer::OnUpdate()
{
	// タイマーが動作中でなければ何もしない
	if (!isRunning || time <= 0) return;

	totalFrames++; // ← 毎フレーム加算する処理を追加

	// 最後に更新してから1000ミリ秒(1秒)以上経過していたら
	if (GetNowCount() - lastTimeUpdate >= 1000)
	{
		time--; // 時間を1減らす
		lastTimeUpdate = GetNowCount(); // 最終更新時刻を今の時刻に更新
	}

	// --- ▽▽▽ 桁分解処理（剰余演算子で効率化）▽▽▽ ---
	if (time < 0) time = 0; // 0未満にならないように
	hundred = (time / 100);
	ten = (time / 10) % 10;
	one = time % 10;
}

void Timer::OnDraw()
{
	// (描画処理は変更なし)
	Width = 28.0f;
	Height = 8.0f;
	ScrX = 201.0f;
	ScrY = 0.0f;

	DrawRectGraph(x, y, ScrX, ScrY, Width, Height, Graph, TRUE, 0, 0);
	DrawRectGraph(x + 4.0f + Width, y, ScrX + hundred * 4, 8, 4.0f, 8.0f, Graph, TRUE, 0, 0);
	DrawRectGraph(x + 10.0f + Width, y, ScrX + ten * 4, 8, 4.0f, 8.0f, Graph, TRUE, 0, 0);
	DrawRectGraph(x + 16.0f + Width, y, ScrX + one * 4, 8, 4.0f, 8.0f, Graph, TRUE, 0, 0);
}

// --- ▽▽▽ 新しい関数の実装 ▽▽▽ ---

// タイマーを開始
void Timer::Start(int seconds)
{
	startTime = seconds;
	time = seconds;
	isRunning = true;
	lastTimeUpdate = GetNowCount();
}

// タイマーを停止
void Timer::Stop()
{
	isRunning = false;
}

// タイマーをリセット
void Timer::Reset()
{
	// スタート時の秒数で再度スタートさせる
	Start(startTime);
}

// 時間切れか調べる
bool Timer::IsTimeUp() const
{
	return time <= 0;
}
