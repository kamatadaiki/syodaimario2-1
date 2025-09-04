#include "DxLib.h"
#include "project.h"

Stage stage;

// プログラムは WinMain から始まります
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{

	if (DxLib_Init() == -1)		// ＤＸライブラリ初期化処理
	{
		return -1;			// エラーが起きたら直ちに終了
	}
	SetGraphMode(256, 224, 8, 60);
	SetFullScreenResolutionMode(256*224);
	SetWindowSizeExtendRate(2,2);
	//裏画面に描画する(ダブルバッファリング)
	ChangeWindowMode(1);

	SetDrawScreen(DX_SCREEN_BACK);
	LoadMarioTextures();
	Stage::Instance().OnCreate();
	while (1)
	{
		// 画面に描かれているものをすべて消す
		ClearDrawScreen();
		InputReader::Instance().Update();

		Stage::Instance().OnUpdate();
		Stage::Instance().OnDraw();
		if (Stage::Instance().GameReset())
		{
			Stage::Instance().Reset();
			Stage::Instance().OnCreate();      // 初期化
		}
		// Windows システムからくる情報を処理する
		if (ProcessMessage() == -1) break; 

		// ＥＳＣキーが押されたらループから抜ける
		if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) break;
		// 裏画面の内容を表画面に反映させる
		ScreenFlip();
	}

	// ＤＸライブラリ使用の終了処理
	DxLib_End();

	// ソフトの終了
	return 0;
}