#pragma once


class GameOver
{
public:
	//現在の色の移り変わり
	float AlphaAmout = 0.0f;

	//リトライする
	bool isRetry = false;
	//タイトルに戻る
	bool isTitle = false;

	//文字の色の移り変わりを表現する
	void TextAlphaMesod();

	//ゲームオーバーのテキスト全体を担う関数
	void GameOverText(int width, int height);

	//ゲームオーバーのキーを管理するための関数
	void GameOverKey();

	//ゲームオーバー全体を担う関数
	void GameOverSceneManager(int width, int height);
};



//文字の色の移り変わりを表現する
void GameOver::TextAlphaMesod()
{
	AlphaAmout += 0.9f;
	if (AlphaAmout >= 255)
	{
		AlphaAmout = 255;
	}
}

//ゲームオーバーのテキスト全体を担う関数
void GameOver::GameOverText(int width, int height)
{
	TextAlphaMesod();
	SetFontSize(60);
	DrawFormatString((width / 2) - 150, (height / 2) - 150, GetColor(255, 0, 0), "GAME OVER");
	
	SetFontSize(30);
	DrawFormatString((width / 2) - 70, (height / 2) + 50, GetColor(0, 0, AlphaAmout), "リトライ:R");

	DrawFormatString((width / 2) -120, (height / 2) + 100, GetColor(0, 0, AlphaAmout), "タイトルに戻る:T");
	SetFontSize(16);
}

//ゲームオーバーのキーを管理するための関数
void GameOver::GameOverKey()
{
	if (CheckHitKey(KEY_INPUT_R))
	{
		isRetry = true;
	}

	if (CheckHitKey(KEY_INPUT_T))
	{
		isTitle = true;
	}
}

//ゲームオーバー全体を担う関数
void GameOver::GameOverSceneManager(int width, int height)
{
	if (!fade.isBGDrawEnd) GameOverText(width, height);
	GameOverKey();

	if (isRetry || isTitle)
	{
		fade.FadeIn();
	}
}

extern GameOver gameover;