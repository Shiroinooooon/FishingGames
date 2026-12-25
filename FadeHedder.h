#pragma once

class Fade
{
public:
	//フェードインが終わって次のシーンに移行するクールタイム
	const float FadeEndMaxTimer = 0.5f;

	//フェードインに必要な黒色のボックスの数
	int FadeBoxCount = 6;
	//ボックスのサイズ
	int FadeBoxSize = 160;

	//画面のサイズ
	int ScreenWidth = 850;
	int ScreenHeight = 640;

	bool isFirstFade = false;	//今回初めてフェードが実行されたかどうかを判断するフラグ
	bool isStopPlayer = false;	//フェード中にプレイヤーが動かないように制御するフラグ

	bool isFadeEnd = false;//フェードが終わった瞬間に立つフラグ

	float FadeEndTimer = 0;	//フェードが完了してから少しクールタイムを持たせる

	bool isBGDrawEnd = false;	//フェードが完了したら描画の点滅を防ぐために後ろに描かれている物を消すようにする

	void WaitNextFade();
	void FadeIn();
};

extern Fade fade;


//次の描画に移る前のクールタイムを挟む
void Fade::WaitNextFade()
{
	if (!isFirstFade)	//１回目のフェード中はクールタイムを設けるが、それ以降は無しで描画する
	{
		WaitTimer(30);
	}
	else return;
}

//フェードイン全体を担う関数
void Fade::FadeIn()
{
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < FadeBoxCount; j++)
		{
			DrawBox(ScreenWidth - (FadeBoxSize * (j + 1)), FadeBoxSize * i,
				ScreenWidth - (FadeBoxSize * j), FadeBoxSize * (i + 1),
				GetColor(255, 255, 0), TRUE, 0);

			WaitNextFade();
			
		}
		WaitNextFade();//行を変更するときもクールタイムを設ける
	}
	isBGDrawEnd = true;	//今回の背景の描画を終了させて、点滅状態を防ぐ
	isFirstFade = true;

	if (isFirstFade)
	{
		FadeEndTimer += 0.01f;
		if (FadeEndTimer > FadeEndMaxTimer)
		{
			FadeEndTimer = FadeEndMaxTimer;
			isFadeEnd = true;	//すべての描画が完了し、次のシーンへ移る
		}
	}
}