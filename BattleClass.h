#pragma once


//現在のターンを列挙する
enum TURN
{
	PLAYER,
	ENEMY,
	T_ALL
};

//バトルを全体を扱うクラス
class BATTLE
{
protected:
	
	float TurnChangeCountUp = 0.0f;//ターンが変わるときのクールタイムをカウントアップするための変数 * 
	//コマンド選択画面に戻るか、スキルを選択したときにfalseに戻すようにする * 
	bool isSelSkill = false;

	//選択に使う画像がどの座標にいなくてはいけないのかをY軸を中心として配列型で宣言する * 
	float SelPosY[3] = {290.0f, 340.0f, 390.0f};

	//スキルを3つ表示できるX軸を配列型で宣言する *
	float SkillSelPosX[3] = { 150, 350, 550 };

	//スキルの選択画像を３つのX軸座標を配列型で宣言する *
	float SkillSelGraphPosX[3] = { 120, 320, 520 };
	//待機状態が終わったときに立つ特殊なフラグ	*
	bool isWaitEndFlag = false;

	//前回のキーの状態を一時的に保存するための変数 *
	char OldKey;
	//エンターキーで選ばれたコマンドを記録する *
	int SelCommand;
	//現在選んでいるスキルの番号を記録する変数 *
	int NowSkillNum = 0;
	//相手にダメージを与えるためにダメージ判定を一回だけ取得するフラグを立てる * 
	bool isDamageGiveFlag = false;
	//敵のターンになったときに一度だけ実行する * 
	bool isEnemyTurnOnesFlag = false;
	//敵のスキルの番号を確定させる * 
	int EnemySkillNum = 0;
	//スキルの最大個数を変数として持つ *
	int MaxSkillCount;

	
	//バトルが終了した時点で獲得できるスキルを抽選する * 
	int RandGetSkillNum;
	const float nextMaxFadeTimer = 2.0f; //*
	//バトル時の番号 * 
	const int BattleNumber = 2;
	//プレイヤーが側の音楽を再生するためのフラグ * 
	bool isPlayerPlaySE = false;

	//敵側の音楽を再生するためのフラグ * 
	bool isEnemyPlaySE = false;

	//HPバーを割合で減らすために初期値を値化する * 
	int MaxHpPos = 195;
	//今回の敵の最大HPを取得する * 
	int MaxFishHp;
	
	//ラスボスのデータを管理する
	int L_level = 70;
	int L_hp = 1300;
	int L_power = 4;
private:

public:
	//変数の宣言場所

	int turn = (int)PLAYER;//*
	bool isBattleFirstFlag = false;//+
	float CountUp = 0.0f;	//待機状態が来る直前、または、戦闘が終わったときに０に戻る +
	float SkillCountUp = 0.0f;//スキルが発動してからのクールタイム + 
	//敵のターンになったときに初期化する +
	bool isSelCommand = false;
	//バトル開始時に一度だけ立つフラグ * 
	bool isStartBattleFlag = false;
	//ターンが敵へと移ると元に戻る +
	bool isSelCommandStart = false;
	//現在の選択画像がどの位置にいるのかをカウントするための変数 + 
	int NowSelPos = 0;
	//コマンドが仮確定されたときに立つフラグ +
	bool isCommandDecide = false;
	//スキルコマンドがすべてNULLだった時にTrueになるフラグ + 
	bool isSkillCommandNULL = false;
	//スキルを確定させたときに立つフラグ + 
	bool isDecideSkill = false;
	//スキルの攻撃のテキストが表示されてから一定時間後にfalseにするようにする + 
	bool isSkillTextActive = false;
	//自分のターンから相手のターンに変更するときのクールタイムを設定する + 
	bool isChangeTurnFlag = false;
	//戦闘が終わったときにリセットされる +
	bool isBattleStartFlag = false;
	//初回のターン宣言をフラグで立てる + 
	bool isEnemyBattleStartFlag = false;

	//プレイヤーが死んだときのフラグ + 
	bool isPlayerDethFlag = false;
	//敵が死んだときのフラグ + 
	bool isEnemyDethFlag = false;

	//フェードインされるときのクールタイムを設定する + 
	float nextFadeTimer = 0;

	//プレイヤーが戦闘に入ったときに入る前のHPを保存するための変数
	int BattleAgeHp;

	//通常攻撃を確定したときにBボタンで戻れないようにする + 
	bool isNotBackAttack = false;

	//プレイヤーが「逃げる」を選択したときに立つフラグ + 
	bool isPlayerRunFlag = false;

	//今まで受けたダメージ + 
	int AllDamageCount = 0;

	//バトルに勝利したかどうかを判定する + 
	bool isWinFlag = false;

	//フェードインまでのクールタイムが終了したらフェードイン状態に移行させるためのフラグを立てる
	bool isGoFadeIn = false;

	//関数の宣言場所
	

	//バトルシーンに入ったら一度だけ実行される関数
	void BattleStartMesod(GameSystem &System, FISH& fish, Player& player, int fishNum, bool isBoss);

	//テキスト描画のためのオーバーロード関数  バトル専用テキスト関数
	void BattleDrawText(int x, int y, std::string Text)
	{
		DrawFormatString(x, y, GetColor(255, 255, 255), Text.c_str());
	}

	void BattleDrawText(int x, int y, std::string Text, std::string Text2)
	{
		DrawFormatString(x, y, GetColor(255, 255, 255), Text.c_str(), Text2.c_str());
	}

	void BattleDrawText(int x, int y, std::string Text, int Text2)
	{
		DrawFormatString(x, y, GetColor(255, 255, 255), Text.c_str(), Text2);
	}

	void BattleDrawText(int x, int y, std::string Text, std::string Text2, std::string Text3)
	{
		DrawFormatString(x, y, GetColor(255, 255, 255), Text.c_str(), Text2.c_str(), Text3.c_str());
	}

	void BattleDrawText(int x, int y, std::string Text, std::string Text2, int Text3)
	{
		DrawFormatString(x, y, GetColor(255, 255, 255), Text.c_str(), Text2.c_str(), Text3);
	}

	void BattleDrawText(int x, int y, std::string Text, std::string Text2, std::string Text3, int Text4)
	{
		DrawFormatString(x, y, GetColor(255, 255, 255), Text.c_str(), Text2.c_str(), Text3.c_str(), Text4);
	}

	void BattleDrawText(int x, int y, std::string Text, std::string Text2, std::string Text3, std::string Text4)
	{
		DrawFormatString(x, y, GetColor(255, 255, 255), Text.c_str(), Text2.c_str(), Text3.c_str(), Text4.c_str());
	}


	void EnemyGraphDrawMesod(int GraphPath, int width, int height)
	{
		if (!fade.isBGDrawEnd)
		{
			DrawRotaGraph(width / 2, height / 2, 10, 0, GraphPath, true, false, false);
		}
		
	}

	//バトルのテキスト画面の背景を描画する関数
	void BattleSystemGraphDraw()
	{
		if (!fade.isBGDrawEnd)
		{
			DrawBox(50, 450, 800, 600, GetColor(255, 255, 255), true);
			DrawBox(60, 460, 790, 590, GetColor(0, 0, 0), true);
		}
		
	}

	//敵側のHPを表示するための関数
	void EnemyHpBarDrawMesod(int width, int height, FISH& fish);

	//プレイヤーのHPを描画するための関数
	void PlayerHpDrawMesod(int width, int height, Player& player);

	//戦闘の中でのクールタイムを計算する関数
	bool WaitTimerMesod(int MaxSecond, bool isWaitEnd);
	//スキルを使用したときにそれぞれのテキストを流すようにするための関数
	void SkillKindTextActive(std::string Skill);
	//スキルによって与えるダメージ量を変化させるための関数
	int SkillActiveMesod(std::string Skill, Player& player, FISH& fish, int turn);
	//スキルを獲得したときにすでにスキル欄に入っているかどうかを判定し、代入する関数
	void SkillGetMesod(Player& player, std::string GetSkillName);
	//プレイヤーから敵にターンが渡されるときに実行される関数
	void ChangeTurnCount(FISH& fish, Player& player, bool isSkillUse);
	//バトル終了時のフェードイン関数
	void BattleFadeIn();
	//戦闘シーンのテキスト全体を担う関数
	void TextActiveMesod(GameSystem &System, Player& player, FISH& fish, bool isBoss);
	//戦闘のコマンド背景
	void CommandBackGroundDraw()
	{
		if (!fade.isBGDrawEnd)
		{
			DrawBox(50, 250, 250, 430, GetColor(255, 255, 255), true);
			DrawBox(60, 260, 240, 420, GetColor(0, 0, 0), true);
		}
		
	}

	//コマンドを選択するときの行動手段をテキストで描画するための関数
	void CommandSelTextDraw();
	//コマンドを選択する動作を担う関数
	void CommnadSelectSystemMesod();

	//選ばれたコマンドの動作を実行するための関数
	void CommandSelectResultMesod();
	//コマンド全体を担う関数
	void DrawCommandMesod(Player& player);

	//バトル全体を担う関数
	void BattleSystem(Player& player, FISH& fish, bool isBoss);
};

//バトル全体を担うクラスを宣言
extern BATTLE battle;