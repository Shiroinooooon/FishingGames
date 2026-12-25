#pragma once

//釣りのシーンの移動キーを列挙する
enum K_KIND
{
	LEFT_KEY,
	RIGHT_KEY
};


//アニメーションの種類
enum P_ANIM_KIND
{
	IDLE,
	I_FISHING,
	W_FISHING,
	O_FISHING,
	WALK,

	ALL,
};

//スキルの番号を列挙する
enum S_KIND
{
	S_1,
	S_2,
	S_3,
	S_K_ALL
};

class CHARA
{
public:
	//プレイヤーの名前
	std::string name = "あなた";

	//バトルステータス
	int hp = 20;
	int power = 4;
	int shield = 2;
	int level =1;
	int experience;
};

//プレイヤーのステータスを設定する


//待機状態のアニメーションのパス
extern std::string IdleAnim[8] = { "Image/IdleFolder/idle_1.png", "Image/IdleFolder/idle_2.png", "Image/IdleFolder/idle_3.png", "Image/IdleFolder/idle_4.png",
								 "Image/IdleFolder/idle_5.png", "Image/IdleFolder/idle_6.png", "Image/IdleFolder/idle_7.png", "Image/IdleFolder/idle_8.png" };
//３つの釣りのアニメーション画像のうちの一つ目→ウキを投げるアニメーションの画像
extern std::string FishingInAnim[15] = { "Image/FishingInFolder/I_fising_1.png","Image/FishingInFolder/I_fising_2.png", "Image/FishingInFolder/I_fising_3.png", "Image/FishingInFolder/I_fising_4.png",
									 "Image/FishingInFolder/I_fising_5.png", "Image/FishingInFolder/I_fising_6.png", "Image/FishingInFolder/I_fising_7.png", "Image/FishingInFolder/I_fising_8.png",
									 "Image/FishingInFolder/I_fising_9.png", "Image/FishingInFolder/I_fising_10.png", "Image/FishingInFolder/I_fising_11.png", "Image/FishingInFolder/I_fising_12.png",
									 "Image/FishingInFolder/I_fising_13.png", "Image/FishingInFolder/I_fising_14.png", "Image/FishingInFolder/I_fising_15.png", };
//２つ目→釣り状態の待機アニメーション
extern std::string FishingWaitAnim[9] = { "Image/FishingWaitFolder/W_fishing_1.png","Image/FishingWaitFolder/W_fishing_2.png", "Image/FishingWaitFolder/W_fishing_3.png", "Image/FishingWaitFolder/W_fishing_4.png",
									 "Image/FishingWaitFolder/W_fishing_5.png", "Image/FishingWaitFolder/W_fishing_6.png", "Image/FishingWaitFolder/W_fishing_7.png", "Image/FishingWaitFolder/W_fishing_8.png",
									 "Image/FishingWaitFolder/W_fishing_9.png" };
//３つ目→釣りを引き上げるアニメーション
extern std::string FishingOutAnim[10] = { "Image/FishingOutFolder/O_fishing_1.png","Image/FishingOutFolder/O_fishing_2.png", "Image/FishingOutFolder/O_fishing_3.png", "Image/FishingOutFolder/O_fishing_4.png",
									 "Image/FishingOutFolder/O_fishing_5.png", "Image/FishingOutFolder/O_fishing_6.png", "Image/FishingOutFolder/O_fishing_7.png", "Image/FishingOutFolder/O_fishing_8.png",
									 "Image/FishingOutFolder/O_fishing_9.png", "Image/FishingOutFolder/O_fishing_10.png" };

//歩きのアニメーションの画像
extern std::string WalkAnim[8] = { "Image/WalkingFolder/wait_1.png","Image/WalkingFolder/wait_2.png", "Image/WalkingFolder/wait_3.png", "Image/WalkingFolder/wait_4.png",
									 "Image/WalkingFolder/wait_5.png", "Image/WalkingFolder/wait_6.png", "Image/WalkingFolder/wait_7.png","Image/WalkingFolder/wait_8.png" };
//ステータス画面で使う→の画像
extern std::string ArrowGraphAnim = { "Image/Arrow/ArrowImage.png" };

extern int ArrowLoadGraph;	//矢印の画像をロードする

//プレイヤーのクラス：CHARAを継承している
class Player : public CHARA
{
private:
	const int WHITE = GetColor(255, 255, 255);	//白色のカラーを保存

	const int ArrowPosY_Length = 14;	//矢印のＹ座標の配列の場所を初期値として宣言
	const int ArrowPosX_Length = 2;	//矢印のＸ座標の配列の場所を初期値として宣言
	const int SkillArrowLength = 3;	//矢印のスキルの座標の配列の場所を初期値として宣言
protected:
	//それぞれのアニメーションの画像の数
	const int AnimPageCount[5] = { 8, 15,  9, 10, 8 };
	//次のアニメーション画像に移るクールタイム
	const float AnimCoolTime = 4.0f;
	//ステータス画面の→画像のY座標
	const float ArrowPosY[15] = { 89, 119, 149, 179, 300, 330, 360, 390, 420, 450, 480, 510, 540, 570, 600 };
	//ステータス画面の→画像のX座標
	const float ArrowPosX[2] = { 30, 230 };
	//ステータス画面のスキル選択時の→画像の位置
	const float SkillPosX[3] = { 195, 215, 235 };
	//キャラクターの移動速度
	const float PlayerWalkSpeed = 1.0f;
	int AnimCount = 0;	//現在のアニメーションの数
	float IdleCoolTime = 0;	//次のアニメーションに行くクールタイム
	

	
	
	int NowArrowPosY = 0;	//矢印の画像のＹ座標を変数として宣言
	int NowArrowPosX = 0;	//矢印の画像のＸ座標を変数として宣言
	int NowSkillArrowPosY = 0;	//スキルを選択したときの矢印のＹ座標を宣言
	char StateOldArrowKey;	//ステータスの矢印キーを一時的に保存するための変数

	

	bool isSkillSelect = false;	//現在スキルを選択中であるかどうかをフラグで検知する

	//決定したスキルがすでに当てはまっている場合に立つフラグ
	bool isSkillSameFlag = false;
	//ポインターが示したスキル欄の座標を一時的に保存しておくための変数
	int SkillPosSave;
	
	//待機状態のアニメーションのパス
	std::string IdleAnimPath[8];
	//３つの釣りのアニメーション画像のうちの一つ目→ウキを投げるアニメーションの画像
	std::string FishingInAnimPath[15];
	//２つ目→釣り状態の待機アニメーション
	std::string FishingWaitAnimPath[9];
	//３つ目→釣りを引き上げるアニメーション
	std::string FishingOutAnimPath[10];
	//歩きのアニメーションの画像
	std::string WalkAnimPath[8];
	//ステータス画面で使う→の画像
	std::string ArrowGraphPath;

	
	
	
public:
	//現在のプレイヤーの座標
	VECTOR pos;
	//プレイヤーの拡大率を宣言する
	float ScaleRate = 2.0f;
	//プレイヤーの回転率を宣言する
	float RotateRate = 0;
	//プレイヤーのそれぞれのアニメーションが終わったときに立つフラグ
	bool isAnimEnd = false;
	//現在のプレイヤーの状態
	int state;
	//現在装備しているスキル
	std::string skill[3] = { "噛みつき", "体当たり", "超振動"};

	int AnimLoadGraph[(int)ALL][20];	//アニメーションのロード変数を配列化

	
	//現在持っているスキル
	std::string skillList[20];

	//スキルが持てる最大数を宣言する
	int skillListLength = 20;
	//プレイヤーの画像をロードするための関数
	void GetAnimLoadGraph(float SCREEN_X, float SCREEN_Y);
	//釣りのシーンで使われる関数を宣言する場所
	void PlayerManagerMesod(GameSystem &System);
	//プレイヤーのキーボードを管理する関数
	void PlayerKeyMesod(GameSystem &System);
	//プレイヤーの状態を管理する関数
	void PlayerStateMesod(GameSystem& System);
	//プレイヤーの当たり判定を管理する関数
	void PlayerOnCollisionMesod(GameSystem& System);
	//プレイヤーの重力を管理している関数
	void PlayerRigidbodyMesod(GameSystem& System);
	//ウキと水面の当たり判定を管理する関数
	void FishingColliderMesod(GameSystem& System);
	//ウキに魚が食いついたときを管理する関数
	void FishingHitMesod(GameSystem& System);
	//うまく釣りあげたときに実行される関数
	void FishingPerfectMesod(GameSystem& System);

	//プレイヤーのアニメーション全体を担う関数
	void PlayerAnim(int state, bool isLoop, bool isActive, bool isInversion);

	//シーンによっての操作を管理する関数
	void StateSceneOperation(GameSystem &System);
	//ステータス画面の一覧を表示するための関数
	void StateWriteMesod();

	//キャラクターの状態を管理する関数
	void StateManagerMesod();


	//プレイヤーのパスを代入するためのコンストラクタ
	Player();
};


Player::Player()
{
	//変数の初期化を行う
	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 20; j++)
		{
			AnimLoadGraph[i][j] = NULL;
		}
	}
	//アニメーションのデータを代入し、初期化する
	for (int i = 0; i < AnimPageCount[0]; i++) IdleAnimPath[i] = IdleAnim[i];
	for (int i = 0; i < AnimPageCount[1]; i++) FishingInAnimPath[i] = FishingInAnim[i];
	for (int i = 0; i < AnimPageCount[2]; i++) FishingWaitAnimPath[i] = FishingWaitAnim[i];
	for (int i = 0; i < AnimPageCount[3]; i++) FishingOutAnimPath[i] = FishingOutAnim[i];
	for (int i = 0; i < AnimPageCount[4]; i++) WalkAnimPath[i] = WalkAnim[i];

	ArrowGraphPath = ArrowGraphAnim;
}

//externを指定子において、二つ目の.cppを配置したときに変数の重複によるエラーを防ぐ
extern Player player;  //今回のゲーム全体の担うプレイヤーデータ

