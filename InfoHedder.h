#pragma once

//以前のキー入力を一時的に保存する変数
char I_OldKey;

//タイトルシーンに戻るためのフラグ
bool isBackTitleScene = false;

//説明のシーンに入ったときに一度だけ実行されるフラグ
bool isInfoOnesFlag = false;

//ルール説明のテキストを管理するための関数
void InfoTextMesod(int width, int height)
{
	//フォントサイズを変更する
	SetFontSize(30);
	DrawFormatString((width / 2) - 150, (height / 2) - 250, GetColor(0, 0, 0), "--- ルール説明 ---");

	SetFontSize(24);
	DrawFormatString((width / 2) - 350, (height / 2) - 200, GetColor(0, 0, 0), "操作説明");
	DrawFormatString((width / 2) - 350, (height / 2) - 170, GetColor(0, 0, 0), "釣りをするシーン：");
	DrawFormatString((width / 2) - 350, (height / 2) - 140, GetColor(0, 0, 0), "左右キー、Enterキーで釣る、釣りあげる");

	DrawFormatString((width / 2) - 350, (height / 2) - 80, GetColor(0, 0, 0), "戦闘シーンのコマンド選択");
	DrawFormatString((width / 2) - 350, (height / 2) - 50, GetColor(0, 0, 0), "攻撃手段→選択：上下キー, 決定：Enterキー");
	DrawFormatString((width / 2) - 350, (height / 2) - 20, GetColor(0, 0, 0), "スキル→選択：左右キー、決定：Enterキー、戻る：Bキー");

	DrawFormatString((width / 2) - 350, (height / 2) + 30, GetColor(0, 0, 0), "ステータスシーン");
	DrawFormatString((width / 2) - 350, (height / 2) + 70, GetColor(0, 0, 0), "決定：Enterキー、選択：上下左右キー、戻る：Bキー");

	DrawFormatString((width / 2) - 300, (height / 2) + 130, GetColor(0, 0, 0), "目標：自身を強化して、ラスボスとなる「サメ」を倒せ！！");

	DrawFormatString((width / 2) - 350, (height / 2) + 200, GetColor(0, 0, 0), "Bキー:戻る");
	//フォントのサイズを元に戻す
	SetFontSize(16);

}

//説明シーンのキーボード管理を担う関数
void InfoKeyMesod()
{
	//キーボードの入力を行う　B
	if (CheckHitKey(KEY_INPUT_B) && I_OldKey == 0)
	{
		//ひとつ前のシーンに戻るようにする
		isBackTitleScene = true;
	}

	//現在のキー入力の状態を代入
	I_OldKey = CheckHitKey(KEY_INPUT_B);

	//キーが押されたときにフェードインを実行する
	if (isBackTitleScene)
	{
		fade.FadeIn();
	}
}

//説明シーンに入ってから一度だけ実行される関数
void InfoOnesMesod(GameSystem &System)
{
	//一度きりしか立たないフラグを条件に入れる
	if (!isInfoOnesFlag)
	{
		//SEを一度きり流すようにする
		System.AudioStartMesod(0);
		isInfoOnesFlag = true;
	}
}

//説明シーン全体を担う関数
void InfoSceneManagerMesod(int width, int height)
{
	DrawBox(0, 0, 900, 900, GetColor(255, 165, 0), true);

	if (!fade.isBGDrawEnd)
	{
		InfoTextMesod(width, height);
	}

	InfoKeyMesod();
	InfoOnesMesod(System);
	
}