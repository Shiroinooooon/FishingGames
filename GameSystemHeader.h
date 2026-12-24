#pragma once

//シーンの状態を列挙する
enum S_NUM
{
	STATE,
	FISHING,
	S_BATTLE,
	TITLE,
	INFO,
	GAMEOVER,
	BOSS,
	CLEAR,
	S_ALL
};

//ほかの.cppで定義されたときの重複を避けるためにexternを置く
extern int NowScene;    //現在のシーン


class GameSystem
{
private:
	//音楽の総合計数
	int AudioCount = 4;
	int SECount = 3;

protected:
	
	int experience[100];	//一つのレベルでどのくらいの経験値が必要なのかを計算するための配列
	
	int mouseX, mouseY;
	
	
	
	//フェードインが一時的にずっと流れ続けるように専用のフラグを作成する
	bool isFadeInLongFlag = false;//SEを流すときに一度きり立たせるフラグ

	//前回のキー状態を一時的に記録する
	char oldkey;

	

	//釣った魚のナンバーをランダムで指定する変数
	int FishNum;

	//音楽データをロードするための変数
	int LoadAudioBGM[3];

	//メインシーンで流すBGMのパスを取得する
	std::string BGM[4] = { "BGM/MENU_BGM.mp3", "BGM/FISHING_BGM.mp3", "BGM/BATTLE_BGM.mp3", "BGM/ClearBGM.mp3" };

	//SEデータをロードするための変数
	int LoadSE[3];
	std::string SE[3] = { "BGM/Damage.mp3", "BGM/Decide.mp3", "BGM/Fishing.mp3" };
	
	

	

	//釣りのシーンに戻るときにはフェードイン


	void FishingStartMesod();
	

	

	//戦闘状態を完全に初期化する
	void BattleInitMesod();

	//釣りのシーンを初期化する
	void FishingInitMesod();

	
	void StateManagerMesod();
	//プレイヤーのレベル上限を設定するための関数
	void LevelSetting();
	
	

public:
	const float W_WIDTH = 850;  //画面の横幅
	const float W_HEIGHT = 640; //画面の縦幅
	const float FadeInTimer = 2.0f; //釣りあげてフェードインに入るまでの時間

	const float HitTime = 5.0f; //釣りがヒット状態になる間の時間（５秒間）

	//ステータス画面を開いたときに一度だけ実行されるときに立つフラグ
	bool isStateOnesFlag = false;
	bool isFishingColliderEnterOnesFlag = false;	//釣り針が当たり判定のボックス判定内に入ったときに一度だけ立つフラグ

	//ステータスシーンから釣りのシーンに移るときに立つフラグ
	bool isGoFishingScene = false;
	//魚の数
	int fishKind = 10;

	bool isFishingPerfect = false;   //魚が釣れたときに立つフラグ

	float isFadeGoTimer = 0;    //釣りあげてからフェードに入るまでカウントアップしていく

	bool isHitFlag = false; //釣りで魚がヒットした文字が出たときにフラグが立つ

	float HitTimerCount = 0;    //釣りがヒット状態になったらカウントが開始される変数→釣りアニメーションが終わったときに同時にfalseに戻す

	bool isFishingEnd = false;  //ウキが上がったときに立つフラグ

	float FishingTimer = 0; //魚が釣れるタイミングをカウントする

	bool isFishingWaiting = false, isFishingWaitOnesFlag = false;   //現在釣りの待機状態になっているか

	bool isInversion = false;   //キャラを反転させるかどうか

	bool isFishingCollider = false; //釣り針と当たり判定のボックスが当たったときにtrueになる

	bool isColliderFlag = false;    //接触している場合にtrueになる当たり判定専用のフラグ

	float AddRigid = 0.0f; //だんだん重力の影響を得て、早くなるようにする

	bool isActivePlayer = true; //プレイヤーが動ける状態にるかどうか

	bool isNowActiveKey[2] = { false, false };   //キーがアクティブ状態になっているか

	char oldEnterKey;   //キー入力を一時的に保存する

	//現在、プレイヤーが家にぶつかったときにtrueになるようにする
	bool isNowCollisionHome = false;
	int EnterKeyCount = 0;  //エンターキーを何回押したのか

	//タイトルに戻る専用の変数
	char BackTitleInfoChar = 0;

	//タイトルに戻るを押したときに立つフラグ
	bool isBackTitle = false;
	//説明画面に行くためのフラグ
	bool isGoInfoFlag = false;

	//説明画面に行くときにひとつ前のシーンの状態を一時的に保存するための変数
	int AgeSceneSave;

	//現在持っているスキルの数
	int SkillHaveCount = 0;

	//ラスボスに行くためのフラグ
	bool isLastBossGo = false;

	int NowActiveKeyLength = 2; //キーボードの押せる数

	bool isAllKeyActive = false;    //すべてのキー状態をフラグで取得する　true→何かしらキーを押している false→何も押されていない

	bool isLoop = true; //アニメーションをループさせるかどうか

	bool isNowFishingFlag = false;  //現在釣りの状態にあるかどうか

	bool isFishingStartFlag = false;    //釣りのシーンに移ったときに一度だけ実行されるフラグ

	bool isFishingFlag = false, isFishingOnesFlag = false;  //釣りのアニメーションのフラグ

	VECTOR FishingSavePos;  //釣りのシーンから別のシーンに移るときに座標をセーブさせる
	//BGM、SEのパスを値に代入させるための関数
	void AudioLoadMesod();
	//シーンの切り替えを担う関数
	void SceneTransManagerMesod();
	
	//次のシーンへの状態遷移を行う関数
	void NextSceneMesod();
	//釣りと水面の当たり判定がtrue担った一瞬だけ実行される関数
	void FishingColliderEnterMesod();
	//釣りと水面が離れた瞬間に一回だけ実行される関数
	void FishingColliderExitMesod();
	void AudioStartMesod(int audio);

	//BGMと同様の仕様
	//一旦すべて止める→指定した場所だけPlay状態にする
	void SEStartMesod(int SE);

	//家とキャラクターが当たったときにフェードインするための関数
	void HomeFadeInMesod();
	//キャラクターと家の当たり判定を管理するための関数
	void HomeOnCollisionMesod();

	//GameSystemのプロトコル宣言をする
	GameSystem();
};



//システム面も2つ目の.cppを作成したときにバグが起きないようにexternを指定子として定義する
extern GameSystem System;
