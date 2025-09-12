#pragma once
class Timer
{
private:
	int Graph;
	float Width;
	float Height;
	float ScrX;
	float ScrY;

	int time;      ///< 残り時間（秒）
	int hundred;
	int ten;
	int one;

	bool isRunning = false;      ///< タイマーが動作中かどうかのフラグ
	int lastTimeUpdate = 0;   ///< 最後に時間を更新した時刻
	int startTime = 0;        ///< スタート時の時間
	int totalFrames; // ← この変数を追加

public:
	float x;
	float y;

	Timer();
	~Timer() {};

	void OnCreate();
	void OnUpdate();
	void OnDraw();

	void Start(int seconds);   ///< 指定した秒数でタイマーを開始する
	void Stop();               ///< タイマーを一時停止する
	void Reset();              ///< タイマーを初期時間に戻す
	bool IsTimeUp() const;     ///< 時間切れになったか調べる
	int GetTotalFrames() const { return totalFrames; } // ← この関数を追加
};