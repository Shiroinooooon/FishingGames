#pragma once

//クラスの宣言
GameSystem System;
GameOver over;
GameTitle title;
MAP map;

//最低限必要なクラス宣言をグローバルで行うようにする
Player player;
BATTLE battle;
FISH fish[11];

//GameSystemクラスのプロトコル宣言の中身を記述
GameSystem::GameSystem()
{
	//プレイヤーのレベル上限を設定するための関数
	void LevelSetting();
	//ゲームを実行したときに、一番初めのプレイヤーの座標を代入する
	System.FishingSavePos.x = player.pos.x;
	System.FishingSavePos.y = player.pos.y;
}

//プレイヤーのレベル上限を設定するための関数
void GameSystem::LevelSetting()
{
	//レベルごとの経験値上限を設定し、代入する
	for (int i = 1; i < 100; i++)
	{
		experience[i] = i - 1 * 20;
	}

}

//使用する音楽のPathを使用して、ロードする関数
void GameSystem::AudioLoadMesod()
{
	//BGMのデータをロードする
	for (int i = 0; i < AudioCount; i++)
	{
		LoadAudioBGM[i] = LoadSoundMem(BGM[i].c_str());
		//音量を調整する関数
		SetVolumeSoundMem(8000, LoadAudioBGM[i]);
	}

	//SEデータをロード
	for (int i = 0; i < SECount; i++)
	{
		//SEをロードする
		LoadSE[i] = LoadSoundMem(SE[i].c_str());
	}
}

void GameSystem::AudioStartMesod(int audio)
{
	//すべての音楽を一旦一時停止状態にする
	for (int i = 0; i < AudioCount; i++)
	{
		
		StopSoundMem(LoadAudioBGM[i]);
	}

	//すべての音楽のパスをループさせて、指定の数字になったらそこだけPlay状態にする
	for (int i = 0; i < AudioCount; i++)
	{
		if (audio == i)
		{
			PlaySoundMem(LoadAudioBGM[i], DX_PLAYTYPE_LOOP);
		}
	}
}


//BGMと同様の仕様
//一旦すべて止める→指定した場所だけPlay状態にする
void GameSystem::SEStartMesod(int SE)
{
	for (int i = 0; i < SECount; i++)
	{
		StopSoundMem(LoadSE[i]);
	}

	for (int i = 0; i < SECount; i++)
	{
		if (SE == i)
		{
			PlaySoundMem(LoadSE[i], DX_PLAYTYPE_BACK);
		}
	}
}

//釣りのシーンに戻るときにはフェードイン
//そうでないときにはステータスの画面の状態を維持し続けるように設定する
void GameSystem::StateManagerMesod()
{
	//釣りが完了したときにフェードインを開始する
	if (isGoFishingScene)
	{
		fade.FadeIn();
	}
	else
	{
		//フェードインが完了したときにステータスの表示を開始する
		DrawRotaGraph(player.pos.x, player.pos.y, player.ScaleRate, 0, player.AnimLoadGraph[0][3], true, false, false);
		player.StateWriteMesod();
	}

	if (!isStateOnesFlag)
	{
		//ステータス画面専用のBGMをスタートさせる
		AudioStartMesod((int)STATE);
		isStateOnesFlag = true;
	}

}

//釣りのメインシーンがスタートしたきに一度だけ実行される関数
void GameSystem::FishingStartMesod()
{
	if (!isFishingStartFlag)
	{
		//釣りシーン専用のBGMを再生する
		AudioStartMesod((int)FISHING);
		for (int i = 0; i < 20; i++)
		{
			//自身が持っているスキル個数を記録する
			if (player.skillList[i] != "")
			{
				SkillHaveCount++;
			}
		}

		player.pos = FishingSavePos;
		isFishingStartFlag = true;
	}
}


void GameSystem::HomeFadeInMesod()
{
	if (isFadeInLongFlag)
	{
		fade.FadeIn();
	}
}
//家とキャラクターの接触を管理する
void GameSystem::HomeOnCollisionMesod()
{
	//現在のプレイヤーの中心座標を求める
	int NowPlayerCenterX = (player.pos.x + 85);
	int NowPlayerCenterY = (player.pos.y + 62);

	//プレイヤーの中心Xからの距離を求める
	int PlayerCenterX = ((player.pos.x + 95) - (player.pos.x + 75)) / 2;
	//プレイヤーの中心Yからの距離を求める
	int PlayerCenterY = ((player.pos.y + 80) - (player.pos.y + 45)) / 2;

	//現在の家の中心地を求める
	int NowHomeCenterX = 100;
	int NowHomeCenterY = 446;

	//家の中心地からの距離を求める
	int NowHomeCenterDistanceX = 50;
	int NowHomeCenterDistanceY = 54;

	if (NowPlayerCenterX - NowHomeCenterX < NowHomeCenterDistanceX + PlayerCenterX)
	{
		isNowCollisionHome = true;
		DrawFormatString(NowHomeCenterX - 60, NowHomeCenterY - 80, GetColor(0, 0, 0), "Enterキーで入ろう！");
		//家にぶつかっている間にエンターキーが押されるとSTATEシーンに切り替えるようにする
		if (CheckHitKey(KEY_INPUT_RETURN) && oldkey == 0)
		{
			isFadeInLongFlag = true;
			player.hp = ((player.level - 1) * 7) + 20;
		}

		oldkey = CheckHitKey(KEY_INPUT_RETURN);
	}
	else isNowCollisionHome = false;
}

//戦闘状態を完全に初期化する
void GameSystem::BattleInitMesod()
{
	//フェードインに入る時のすべてのフラグ、値を初期化する
	isFadeGoTimer = 0;
	battle.nextFadeTimer = 0;
	fade.FadeEndTimer = 0;
	fade.isFadeEnd = false;
	battle.turn = (int)PLAYER;
	battle.isStartBattleFlag = false;

	//バトルの敗北を初期化する
	battle.isPlayerDethFlag = false;
	//敵の死のフラグを初期化
	battle.isEnemyDethFlag = false;
	//フェードするときに初めて描画されるタイミングのフラグを初期化
	fade.isFirstFade = false;
	//背景の描画を中止するかどうかを初期化する
	fade.isBGDrawEnd = false;
	//釣りシーンの一度きりのフラグを初期化
	isFishingStartFlag = false;
	//魚が釣れたときのフラグを初期化
	isFishingPerfect = false;
	//攻撃を一度選択した後に戻れなくするように設定するフラグを設定する
	battle.isNotBackAttack = false;
	//プレイヤーが逃げるを選択したときのフラグを初期化
	battle.isPlayerRunFlag = false;

	//コマンドの選択関連のフラグの初期化
	battle.isSelCommand = false;
	battle.isSelCommandStart = false;
	battle.isCommandDecide = false;

	//スキルを確定させるフラグを初期化
	battle.isDecideSkill = false;
	//現在の画像の座標を初期化
	battle.NowSelPos = 0;
	//スキルコマンド関連を初期化
	battle.isSkillCommandNULL = false;
	battle.isSkillTextActive = false;
	battle.SkillCountUp = 0;

	//ターン交代時の初期化
	battle.isEnemyBattleStartFlag = false;
	battle.isChangeTurnFlag = false;
	battle.CountUp = 0;

	//バトルの中で一度きり実行されるフラグ初期化
	battle.isBattleFirstFlag = false;
	//バトルが始まったときに立つフラグを初期化
	battle.isBattleStartFlag = false;
	//ダメージの合計数を初期化
	battle.AllDamageCount = 0;
}

//釣りのシーンを初期化する
void GameSystem::FishingInitMesod()
{
	//背景の描画を中止するかどうかを初期化する
	fade.isBGDrawEnd = false;
	//魚が釣れた時に立つフラグを初期化
	isFishingPerfect = false;
	//釣りのシーンに行くためのフラグを初期化
	isGoFishingScene = false;
	isFishingStartFlag = false;

	//フェードインに関するフラグ
	isFadeGoTimer = 0;
	fade.isFirstFade = false;
	fade.isFadeEnd = false;
	fade.FadeEndTimer = 0;
	isFadeInLongFlag = false;

	//タイトルシーンに行ったときに一度だけ立つフラグ
	title.isTitleOnesFlag = false;
	//説明シーンに行ったときに一度だけ立つフラグ
	isInfoOnesFlag = false;
	//セーブポジションを初期化
	FishingSavePos = player.pos;
}

//次のシーンへの状態遷移を行う関数
void GameSystem::NextSceneMesod()
{
	if (fade.isFadeEnd)
	{

		switch (NowScene)
		{
		case (int)STATE:
			//戦闘、釣りシーンの初期化同様にステータスシーンの移行でも初期化を行うようにする
			isFadeGoTimer = 0;
			fade.isFirstFade = false;
			fade.isBGDrawEnd = false;
			fade.isFadeEnd = false;
			fade.FadeEndTimer = 0;
			isStateOnesFlag = false;
			isFishingStartFlag = false;
			isFishingPerfect = false;
			isGoFishingScene = false;
			NowScene = (int)FISHING;
			break;
		case (int)FISHING:

			//フラグの選択によって遷移するためのシーンを変更する
			if (isNowCollisionHome)
			{
				NowScene = (int)STATE;

			}
			if (isFishingPerfect)
			{
				FishNum = (rand() % 11);
				NowScene = (int)S_BATTLE;
				
			}

			if (isBackTitle)
			{
				NowScene = (int)TITLE;
				isBackTitle = false;
			}

			if (isGoInfoFlag)
			{
				NowScene = (int)INFO;
				isGoInfoFlag = false;
			}

			if (isLastBossGo)
			{
				NowScene = (int)BOSS;
				isLastBossGo = false;
			}

			FishingInitMesod();
			break;
		case (int)S_BATTLE:

			BattleInitMesod();

			if (battle.isWinFlag && battle.isGoFadeIn)
			{
				NowScene = (int)FISHING;
				player.experience += fish[FishNum].level * 5;
				//レベルアップの処理
				for (int i = 0; i < 100; i++)
				{
					if ((player.level + 1) == i && player.experience >= experience[i])
					{
						player.level++;
						player.power++;
						player.hp += 7;
						player.experience = 0;
						break;
					}
				}
				battle.isGoFadeIn = false;
				battle.isWinFlag = false;
			}
			else if (battle.isGoFadeIn && !battle.isWinFlag)
			{
				battle.isGoFadeIn = false;
				NowScene = (int)GAMEOVER;
			}
			break;
		case (int)TITLE:
			if (title.isStartGame)
			{
				NowScene = (int)FISHING;
				isBackTitle = false;
				title.isStartGame = false;
				FishingInitMesod();
			}

			if (title.isInformation)
			{
				NowScene = (int)INFO;
				title.isInformation = false;
				FishingInitMesod();
			}
			break;
		case (int)INFO:
			if (isBackTitleScene)
			{
				NowScene = AgeSceneSave;
				isGoInfoFlag = false;
				isBackTitleScene = false;
				FishingInitMesod();
			}
			break;
		case (int)GAMEOVER:
			if (over.isRetry)
			{
				NowScene = (int)FISHING;
				FishingInitMesod();
				over.isRetry = false;
				player.hp = battle.BattleAgeHp;
			}

			if (over.isTitle)
			{
				NowScene = (int)TITLE;
				over.isTitle = false;
			}
			break;
		case (int)BOSS:
			BattleInitMesod();


			if (battle.isGoFadeIn)
			{
				if (battle.isWinFlag)
				{
					NowScene = (int)CLEAR;
				}
				else
				{
					NowScene = (int)GAMEOVER;
				}

			}
			break;
		case (int)CLEAR:
			NowScene = (int)TITLE;
			isClearFadeIn = false;
			fade.isBGDrawEnd = false;
			isClearOnesFlag = false;
			break;
		}

	}
}

//釣りと水面の当たり判定がtrue担った一瞬だけ実行される関数
void GameSystem::FishingColliderEnterMesod()
{
	if (!isFishingColliderEnterOnesFlag)
	{
		FishingTimer = 2 + rand() % 7;
		SEStartMesod(2);
		isFishingColliderEnterOnesFlag = true;
	}
}

//釣りと水面が離れた瞬間に一回だけ実行される関数
void GameSystem::FishingColliderExitMesod()
{
	isFishingCollider = false;
	isFishingColliderEnterOnesFlag = false;
	HitTimerCount = 0;
}

//現在のシーンによっての描画を管理するための関数
void GameSystem::SceneTransManagerMesod()
{
	switch (NowScene)
	{
	case (int)STATE:
		player.ScaleRate = 15.0f;

		player.pos.x = W_WIDTH / 2 + 150;
		player.pos.y = W_HEIGHT / 2;

		StateManagerMesod();


		break;
	case (int)FISHING:


		FishingStartMesod();
		player.ScaleRate = 2.0f;    //プレイヤーの大きさを固定させる
		//マップを描画する関数
		if (!fade.isBGDrawEnd) map.DrawMapMesod(true);

		//プレイヤー全体をまとめる関数
		player.PlayerManagerMesod(System);

		if (isBackTitle || isGoInfoFlag || isLastBossGo)
		{
			fade.FadeIn();
		}

		if (SkillHaveCount >= 10 && player.level >= 60)
		{
			SetFontSize(30);
			DrawFormatString((W_HEIGHT / 2) + 150, 0, GetColor(0, 0, 0), "Bボタンで最終ボスへ！");
			SetFontSize(16);
		}

		break;
	case (int)S_BATTLE:
		battle.BattleStartMesod(System, fish[FishNum], player, FishNum, false);
		map.BattleStageDraw(W_WIDTH, W_HEIGHT);
		battle.EnemyGraphDrawMesod(FishLoadPath, W_WIDTH, W_HEIGHT);
		battle.EnemyHpBarDrawMesod(W_WIDTH, W_HEIGHT, fish[FishNum]);
		battle.PlayerHpDrawMesod(W_WIDTH, W_HEIGHT, player);
		battle.BattleSystem(player, fish[FishNum], false);

		if (battle.isGoFadeIn)
		{
			fade.FadeIn();
		}

		break;
	case (int)TITLE:
		title.TitleSceneManagerMesod(System, player, W_WIDTH, W_HEIGHT);
		if (CheckHitKey(KEY_INPUT_I) && BackTitleInfoChar == 0)
		{
			title.isInformation = true;
			AgeSceneSave = NowScene;
		}

		BackTitleInfoChar = CheckHitKey(KEY_INPUT_I);
		break;
	case (int)INFO:
		InfoSceneManagerMesod(W_WIDTH, W_HEIGHT);
		break;
	case (int)GAMEOVER:
		over.GameOverSceneManager(W_WIDTH, W_HEIGHT);
		break;
	case (int)BOSS:
		battle.BattleStartMesod(System, LastBossFish, player, FishNum, true);
		map.BattleStageDraw(W_WIDTH, W_HEIGHT);
		battle.EnemyGraphDrawMesod(FishLoadPath, W_WIDTH, W_HEIGHT);
		battle.EnemyHpBarDrawMesod(W_WIDTH, W_HEIGHT, LastBossFish);
		battle.PlayerHpDrawMesod(W_WIDTH, W_HEIGHT, player);
		battle.BattleSystem(player, LastBossFish, true);

		if (battle.isGoFadeIn)
		{
			fade.FadeIn();
		}
		break;
	case (int)CLEAR:
		GameClearSceneManager(System, player, W_WIDTH, W_HEIGHT);
		break;
	default:
		NowScene = 10;
		break;
	}
}