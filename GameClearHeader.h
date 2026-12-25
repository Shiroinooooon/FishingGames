#pragma once

char c_oldkey = 0;	//クリア時のキーボード入力を一時的に保存する
bool isClearFadeIn = false;	//クリア時のフェードイン
bool isClearOnesFlag = false;	//クリアシーンに入ったときに一度だけ立つフラグ


//ゲームクリアのテキスト全体を担う関数
void GameClearTextMesod(int width, int height)
{
	//フォントサイズの変更
	SetFontSize(60);
	DrawFormatString((width / 2) - 200, (height / 2) - 150, GetColor(255, 255, 0), "GAME CLEAR!!");
	SetFontSize(30);
	DrawFormatString((width / 2) - 150, (height / 2 - 90), GetColor(255, 255, 0), "釣りの名人になった！");

	DrawFormatString((width / 2) - 150, (height / 2) - 50, GetColor(255, 255, 0), "タイトルに戻る：T");
	//フォントサイズを元のサイズに戻す
	SetFontSize(16);
}

//ゲームクリア全体のキーを管理するための関数
void GameClearKeyMesod()
{

	if (CheckHitKey(KEY_INPUT_T) && c_oldkey == 0)
	{
		isClearFadeIn = true;
	}

	c_oldkey = CheckHitKey(KEY_INPUT_T);
}

//ゲームクリア全体を担う関数
void GameClearSceneManager(GameSystem &System, Player &player, int width, int height)
{
	if (!isClearOnesFlag)
	{
		System.AudioStartMesod(3);
		isClearOnesFlag = true;
	}

	if (!fade.isBGDrawEnd)
	{
		map.DrawMapMesod(false);
		player.PlayerAnim(0, true, false, false);
		GameClearTextMesod(width, height);
		GameClearKeyMesod();
	}

	if (isClearFadeIn)
	{
		fade.FadeIn();
	}
}