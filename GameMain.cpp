# include "DxLib.h"
//乱数を起こすために必要
# include "time.h"
# include <iostream>


//ゲームの全体のシステムを管理しているヘッダー　→　このヘッダーで主にゲームを動かす
# include "GameSystemHeader.h"
//ゲーム内のプレイヤーを管理しているヘッダー　→　プレイヤー操作は主にこのヘッダーで管理
# include "PlayerClass.h"
//ゲーム内の魚データを管理しているヘッダー
# include "FishHedder.h"

//ゲーム内のフェードインを管理しているヘッダー
# include "FadeHedder.h"
//ゲーム内のバトルを管理しているヘッダー
# include "BattleHedder.h"

//ゲーム内のマップ、ステージ生成を担っているヘッダー
# include "MapHedder.h"
//ゲーム内のゲームオーバー処理を管理しているヘッダー
# include "GameOverHeader.h"

//ゲームの初めにあるタイトルを管理しているヘッダー
# include "TitleHedder.h"
//ゲーム内の説明に関する管理をしているヘッダー
# include "InfoHedder.h"
//ゲームをクリアしたときの管理をしているヘッダー
# include "GameClearHeader.h"

//クラス内でプロトタイプ宣言をした関数の中身を記述するヘッダーを宣言する
# include "GameSystemMesodDeclara.h"
//PlayerClass.hで宣言したプロトタイプ宣言の中身を記述しているヘッダー
# include "PlayerMesodDeclara.h"

//最低限必要なクラス宣言をグローバルで行うようにする
Player player;
BATTLE battle;
FISH fish[11];

//どのクラスでも必要になってくる変数→現在のシーンを管理するための変数
int NowScene = (int)TITLE;

// Windowsプログラムでは、main関数の代わりにWinMain関数を使います。
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    

    //ウィンドウモードに設定
    ChangeWindowMode(true);
    
    //画面サイズを設定する関数
    SetGraphMode(System.W_WIDTH, System.W_HEIGHT, 32);

    //ＤＸライブラリを初期しウィンドウを作る
    int init_check = DxLib_Init();          //trueかfalseではなく0か-1が返ってくるのでbool型にしないように

    //初期化に失敗していた場合は-1が返ってきているのでその場合は強制終了
    if (init_check == -1)return -1;  


    //SetDrawScreen(DX_SCREEN_BACK);
    //魚の画像をロードする
    EnemyFishLoad();

    //マップで使用する画像をロードする
    map.TileLoadGraph();
    //ゲーム中に使うアニメーションをロードする
    player.GetAnimLoadGraph(System.W_HEIGHT, System.W_WIDTH);
    //最初のプレイヤーの状態
    player.state = (int)IDLE;
    //時間ごとに置いたランダム羅列を設定する
    srand((unsigned int)time(NULL));

    //ゲーム内にある音楽すべてをロードする関数
    System.AudioLoadMesod();
    
    //ゲームすべてを実行させるwhile分
    while (ProcessMessage() != -1)
    {
        //画面全体をクリアにする関数
        ClearDrawScreen();

        //現在のシーンを描画するための関数
        System.SceneTransManagerMesod();
        //フェードインが完了した後のシーン繊維を担っている関数
        System.NextSceneMesod();

        ScreenFlip();
        if (CheckHitKey(KEY_INPUT_ESCAPE))
        {
            DxLib_End();
            break;
        }

        
    }
    //Windowは理論上ここで消えます
    
    return 0;
}

































