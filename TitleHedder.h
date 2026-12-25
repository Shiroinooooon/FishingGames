#pragma once

# include "MapHedder.h"

Fade fade;

class GameTitle
{
public:
	//タイトル画面に入ったときに一度きり実行されるフラグ
	bool isTitleOnesFlag = false;
	//スタートキーが押されたときに立つフラグ
	bool isStartGame = false;

	//説明画面を開くときのフラグ
	bool isInformation = false;

	//前回のキー入力を一時的に保存するための変数
	char T_OldKey = 0;

	//タイトルの文字描画を行うための関数
	void TitleStringDrawMesod(int width, int height);

	//タイトルシーンのキーボード入力を担う関数
	void TitleKeyMesod();

	//タイトルシーン全体を担う関数
	void TitleSceneManagerMesod(GameSystem& System,  Player& player, int width, int height);
};


//タイトルの文字描画を行うための関数
void GameTitle::TitleStringDrawMesod(int width, int height)
{
	SetFontSize(80);
	DrawFormatString((width / 2) - 250, (height / 2) - 250, GetColor(0, 0, 0), "釣り師の日常");
	DrawFormatString((width / 2) - 247, (height / 2) - 247, GetColor(50, 50, 50), "釣り師の日常");


	SetFontSize(25);

	DrawFormatString((width / 2) - 200, (height / 2) - 100, GetColor(0, 0, 0), "スタート：Enterキー");
	DrawFormatString((width / 2) - 200, (height / 2) - 50, GetColor(0, 0, 0), "ゲーム説明：Iキー");


	SetFontSize(16);
}

//タイトルシーンのキーボード入力を担う関数
void GameTitle::TitleKeyMesod()
{
	if (CheckHitKey(KEY_INPUT_RETURN) && T_OldKey == 0)
	{
		isStartGame = true;
	}

	T_OldKey = CheckHitKey(KEY_INPUT_RETURN);

	
}

//タイトルシーン全体を担う関数
void GameTitle::TitleSceneManagerMesod(GameSystem &System,  Player &player, int width, int height)
{
	if (!isTitleOnesFlag)
	{
		System.AudioStartMesod(1);
		isTitleOnesFlag = true;
	}

	if (!fade.isBGDrawEnd)
	{
		map.DrawMapMesod(false);
		player.PlayerAnim(0, true, false, false);
		TitleStringDrawMesod(width, height);
		TitleKeyMesod();
	}

	if (isStartGame || isInformation)
	{
		fade.FadeIn();
	}
	
	//DrawRotaGraph2(player.pos.x, player.pos.y, 0.5f, 0.5f, player.ScaleRate, 0, AnimLoadGraph[0][3], true, false, false);

	
}

extern GameTitle title;