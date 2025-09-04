#include "project.h"
#include "DxLib.h"
#include <direct.h>
int gTexMario = -1; // 実体はここに置く

void LoadMarioTextures()
{
    // スプライトシートを1枚読み込む
    gTexMario = LoadGraph("Assets/Texturemario.png");

    if (gTexMario == -1) {
        char currentDir[260];
        printfDx("TextureMario.png の読み込みに失敗しました\n");
        // _getcwd の戻り値をチェックしてエラー処理を追加
        if (_getcwd(currentDir, 260) == NULL) {
            printfDx("カレントディレクトリの取得に失敗しました\n");
        } else {
            printfDx("カレントディレクトリ: %s\n", currentDir);
        }
        printfDx("カレントディレクトリ: %s\n", currentDir);
    }
}
