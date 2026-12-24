#pragma once


//アニメーション画像をロードするための関数
void Player::GetAnimLoadGraph(float SCREEN_X, float SCREEN_Y)
{

	//プレイヤーの初期値
	pos.x = SCREEN_X / 2;
	pos.y = 420;


	//テスト用データ
	for (int i = 0; i < (int)ALL; i++)
	{
		switch (i)
		{
		case (int)IDLE:
			for (int k = 0; k < AnimPageCount[i]; k++)
			{
				AnimLoadGraph[i][k] = LoadGraph(IdleAnimPath[k].c_str());
			}
			break;
		case (int)I_FISHING:
			for (int k = 0; k < AnimPageCount[i]; k++)
			{
				AnimLoadGraph[i][k] = LoadGraph(FishingInAnimPath[k].c_str());
			}
			break;
		case (int)W_FISHING:
			for (int k = 0; k < AnimPageCount[i]; k++)
			{
				AnimLoadGraph[i][k] = LoadGraph(FishingWaitAnimPath[k].c_str());
			}
			break;
		case (int)O_FISHING:
			for (int k = 0; k < AnimPageCount[i]; k++)
			{
				AnimLoadGraph[i][k] = LoadGraph(FishingOutAnimPath[k].c_str());
			}
			break;
		case (int)WALK:
			for (int k = 0; k < AnimPageCount[i]; k++)
			{
				AnimLoadGraph[i][k] = LoadGraph(WalkAnimPath[k].c_str());
			}
			break;
		}
	}

	ArrowLoadGraph = LoadGraph(ArrowGraphPath.c_str());

}

//引数：state		アニメーションの状態 
//　　　isLoop		アニメーションをループさせる
//		isActive	プレイヤーを動かすのか
void Player::PlayerAnim(int state, bool isLoop, bool isActive, bool isInversion)
{
	DrawRotaGraph2(pos.x, pos.y, 0.5f, 0.5f, ScaleRate, 0, AnimLoadGraph[state][AnimCount], true, isInversion, false);


	IdleCoolTime++;
	if (IdleCoolTime >= AnimCoolTime)
	{
		//カウントしているアニメーションをリセットする
		IdleCoolTime = 0;
		AnimCount++;
		if (!isLoop && AnimCount > AnimPageCount[state] - 1)
		{
			AnimCount = AnimPageCount[state] - 1;
			isAnimEnd = true;
		}

	}

	if (isLoop) AnimCount = (AnimCount + AnimPageCount[state]) % AnimPageCount[state];


}

//ステータスシーンのキー入力操作を担う関数
void Player::StateSceneOperation(GameSystem &System)
{
	if (CheckHitKey(KEY_INPUT_DOWN) && StateOldArrowKey == 0)
	{
		if (!isSkillSelect)
		{
			if (NowArrowPosY <= 3) NowArrowPosX = 0;
			NowArrowPosY++;
		}
		else
		{
			NowSkillArrowPosY++;
		}
	}
	if (CheckHitKey(KEY_INPUT_UP) && StateOldArrowKey == 0)
	{
		if (!isSkillSelect)
		{
			if (NowArrowPosY <= 4) NowArrowPosX = 0;
			NowArrowPosY--;
		}
		else
		{
			NowSkillArrowPosY--;
		}
	}
	if (CheckHitKey(KEY_INPUT_LEFT) && StateOldArrowKey == 0 && NowArrowPosY >= 4 && !isSkillSelect)
	{

		NowArrowPosX--;

	}
	if (CheckHitKey(KEY_INPUT_RIGHT) && StateOldArrowKey == 0 && NowArrowPosY >= 4 && !isSkillSelect)
	{
		NowArrowPosX++;
	}
	if (CheckHitKey(KEY_INPUT_RETURN) && StateOldArrowKey == 0 && ((!isSkillSelect && NowArrowPosY >= 4) || (isSkillSelect)))
	{
		System.SEStartMesod(1);
		if (!isSkillSelect)
		{
			SkillPosSave = (NowArrowPosX * 10) + (NowArrowPosY - 4);
			NowSkillArrowPosY = 0;
			NowArrowPosX = 0;
			isSkillSelect = true;

		}
		else
		{
			//選択したスキルを代入する
			for (int i = 0; i < 3; i++)
			{
				if (skillList[SkillPosSave] == skill[i])
				{
					isSkillSameFlag = true;
					break;
				}
				else isSkillSameFlag = false;
			}

			if (!isSkillSameFlag)
			{
				skill[NowSkillArrowPosY] = skillList[SkillPosSave];
				isSkillSelect = false;
				isSkillSameFlag = false;
			}
		}

	}
	if (CheckHitKey(KEY_INPUT_B) && StateOldArrowKey == 0)
	{
		if (isSkillSelect)
		{
			isSkillSelect = false;
			isSkillSameFlag = false;
		}
		else
		{
			System.isGoFishingScene = true;
		}
	}
	if (!isSkillSelect)
	{
		NowArrowPosY = (NowArrowPosY + ArrowPosY_Length) % ArrowPosY_Length;
		NowArrowPosX = (NowArrowPosX + ArrowPosX_Length) % ArrowPosX_Length;
	}
	else
	{
		NowSkillArrowPosY = (NowSkillArrowPosY + SkillArrowLength) % SkillArrowLength;
	}

	StateOldArrowKey =
		CheckHitKey(KEY_INPUT_DOWN) || CheckHitKey(KEY_INPUT_LEFT) || CheckHitKey(KEY_INPUT_UP) ||
		CheckHitKey(KEY_INPUT_RIGHT) || CheckHitKey(KEY_INPUT_RETURN) || CheckHitKey(KEY_INPUT_B);
}

//ステータスシーンのステータス情報を描画するための関数
void Player::StateWriteMesod()
{
	StateSceneOperation(System);

	DrawRotaGraph(ArrowPosX[NowArrowPosX], isSkillSelect ? SkillPosX[NowSkillArrowPosY] : ArrowPosY[NowArrowPosY], 2, 0, ArrowLoadGraph, true, false, false);
	DrawFormatString(30, 50, WHITE, "---バトルステータス---");
	DrawFormatString(60, 80, WHITE, "レベル：%d", level);
	DrawFormatString(60, 110, WHITE, "攻撃力：%d", power);
	DrawFormatString(60, 140, WHITE, "防御力：%d", shield);
	DrawFormatString(60, 170, WHITE, "現在のスキル：\n1, %s  \n2, %s  \n3, %s",
		skill[(int)S_1] == "" ? "無し" : skill[(int)S_1].c_str(),
		skill[(int)S_2] == "" ? "無し" : skill[(int)S_2].c_str(),
		skill[(int)S_3] == "" ? "無し" : skill[(int)S_3].c_str());

	DrawFormatString(30, 260, WHITE, "---スキルブック---");
	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < skillListLength / 2; j++)
		{
			DrawFormatString(60 + (i * 200), 290 + (j * 30), WHITE, "%d, %s", (i * 10) + (j + 1), skillList[(i * 10) + j] == "" ? "無し" : skillList[(i * 10) + j].c_str());
		}
	}
}

//釣りのシーンの時の移動をすべて管理する関数
void Player::PlayerManagerMesod(GameSystem& System)
{
	PlayerKeyMesod(System);
	PlayerStateMesod(System);
	PlayerOnCollisionMesod(System);
	PlayerRigidbodyMesod(System);
	FishingColliderMesod(System);
	FishingHitMesod(System);
	FishingPerfectMesod(System);

	//家とプレイヤーの当たり判定を管理するための関数
	System.HomeOnCollisionMesod();
	//家に当たってかつエンターキーが押されるとフェードインが始まるようにするための関数
	System.HomeFadeInMesod();

}


//魚が釣れた時に実行される関数
void Player::FishingPerfectMesod(GameSystem& System)
{
	//isFishingPerfect→しばらく魚が表示されたらシーン遷移が入り直前にフラグをfalseにリセットする
	if (System.isFishingPerfect)
	{
		//DrawGraph(player.pos.x + 85, player.pos.y + 40, FishLoadPath, true);
		DrawRotaGraph(pos.x + 80, pos.y + 30, 4, 0, FishLoadPath, true, false, false);
		System.isFadeGoTimer += 0.01f;
		if (System.isFadeGoTimer > System.FadeInTimer)
		{
			System.isFadeGoTimer = System.FadeInTimer;
			fade.FadeIn();
		}

	}
}

//魚がヒットしたときに実行する関数
void Player::FishingHitMesod(GameSystem& System)
{
	if (System.isHitFlag)
	{
		System.HitTimerCount += 0.01f;
		if (System.HitTimerCount < System.HitTime && System.isFishingEnd)
		{
			System.isFishingPerfect = true;
		}
		else if (System.HitTimerCount >= System.HitTime && !System.isFishingEnd)
		{
			System.isFishingEnd = false;
			System.isHitFlag = false;
			System.HitTimerCount = 0;
			System.isFishingColliderEnterOnesFlag = false;
			System.FishingTimer = 0;
		}
	}

	if (!System.isHitFlag && System.isFishingEnd)
	{
		System.isFishingEnd = false;
	}
}

//釣りのウキと水面の当たり判定を管理するための関数
void Player::FishingColliderMesod(GameSystem& System)
{
	if (!System.isFishingWaiting) return;
	//丸形と矩形の当たり判定を行う

	//現在の釣り針の中心座標
	int FishingCenterX = System.isInversion ? pos.x + 20 : pos.x + 144;
	int FishingCenterY = System.isInversion ? pos.x + 20 : pos.x + 144;

	//現在の当たり判定の範囲ボックスの中心座標
	int ColliderRangeCenterX = 566;
	int ColliderRangeCenterY = 533;

	//釣り針の中心地からの半径
	int FishingCenterLength = 5;

	//当たり判定のボックスの中心からの距離
	int ColliderRangeCenterLengthX = 70;
	int ColliderRangeCenterLengthY = 37;

	//釣り針と当たり判定の合計距離
	int FishingBoxDistanceX = ColliderRangeCenterLengthX + FishingCenterLength;
	int FishingBoxDistanceY = ColliderRangeCenterLengthY + FishingCenterLength;

	//現在の釣り針と当たり判定のボックスの距離
	int NowFishingBoxDistanceX = ColliderRangeCenterX - FishingCenterX;
	int NowFishingBoxDestanceY = ColliderRangeCenterY - FishingCenterY;

	//釣り針が当たり判定のボックスの内側に入っていたときにtrueにするような条件分を記述する
	if (NowFishingBoxDistanceX < FishingBoxDistanceX && NowFishingBoxDestanceY < FishingBoxDistanceY)
	{
		System.isFishingCollider = true;
		System.FishingColliderEnterMesod();

		if (System.isFishingCollider)
		{
			System.FishingTimer -= 0.01f;
			if (System.FishingTimer <= 0)
			{
				System.FishingTimer = 0;
				//経過時間が過ぎればhitの文字を記述する
				DrawFormatString(pos.x + 85, pos.y + 40, GetColor(255, 255, 0), "Hit!");
				System.isHitFlag = true;
			}
		}
	}
	else System.isFishingCollider = false;
}

//プレイヤーの重力操作を担う関数
void Player::PlayerRigidbodyMesod(GameSystem& System)
{
	if (!System.isColliderFlag)
	{
		System.AddRigid += 0.1f;
		pos.y += 0.8f * System.AddRigid;
	}
}


//プレイヤーと地面の当たり判定を管理するための関数
void Player::PlayerOnCollisionMesod(GameSystem& System)
{
	//Y方向の判定範囲を計算する
	//地面の中心X座標を求める
	int TerrainCenterX = (480 - 0) / 2;
	//地面の中心Y座標を求める
	int TerrainCenterY = (512 - 496) / 2;

	//現在のプレイヤーの中心座標を求める
	int NowPlayerCenterX = (pos.x + 85);
	int NowPlayerCenterY = (pos.y + 62);

	//現在の地面の中心座標を求める
	int NowTerrainCenterX = 240;
	int NowTerrainCenterY = 504;

	//プレイヤーの中心Xからの距離を求める
	int PlayerCenterX = ((pos.x + 95) - (pos.x + 75)) / 2;
	//プレイヤーの中心Yからの距離を求める
	int PlayerCenterY = ((pos.y + 80) - (pos.y + 45)) / 2;

	//当たり判定の範囲内の最大数のYの値を算出する
	int MaxColliderRangeY = TerrainCenterY + PlayerCenterY;
	//当たり判定の範囲内の最大数のXの値を算出する
	int MaxColliderRangeX = TerrainCenterX + PlayerCenterX;

	//現在のプレイヤーと地面の当たり判定のY距離
	int NowPlayerTerrainDistanceY = NowTerrainCenterY - NowPlayerCenterY;
	//現在のプレイヤーと地面の当たり判定のX距離
	int NowPlayerTerrainDistanceX = NowPlayerCenterX - NowTerrainCenterX;

	//Y座標が最大数の範囲よりも小さくなる、かつ、X座標が最大範囲よりも小さくなると当たり判定をtrueにする
	if (NowPlayerTerrainDistanceY < MaxColliderRangeY && NowPlayerTerrainDistanceX < MaxColliderRangeX)
	{
		System.isColliderFlag = true;
	}
	else System.isColliderFlag = false;

}


//釣りのシーンのときのプレイヤーの行動を管理する関数
void Player::PlayerKeyMesod(GameSystem& System)
{
	if (CheckHitKey(KEY_INPUT_RIGHT) && System.isActivePlayer && !fade.isStopPlayer && !System.isFishingPerfect)
	{
		System.isInversion = false;
		System.isNowActiveKey[(int)LEFT_KEY] = true;
		if (pos.x >= 387.0) pos.x = 387.0;
		else pos.x += PlayerWalkSpeed;
	}
	else if (CheckHitKey(KEY_INPUT_RIGHT) == 0)
	{
		System.isNowActiveKey[(int)LEFT_KEY] = false;
	}

	if (CheckHitKey(KEY_INPUT_LEFT) && System.isActivePlayer && !fade.isStopPlayer && !System.isFishingPerfect)
	{
		System.isInversion = true;
		System.isNowActiveKey[(int)RIGHT_KEY] = true;
		RotateRate = 90;
		if (pos.x <= 0) pos.x = 0;
		else pos.x -= PlayerWalkSpeed;


	}
	else if (CheckHitKey(KEY_INPUT_LEFT) == 0)
	{
		System.isNowActiveKey[(int)RIGHT_KEY] = false;
	}

	if (CheckHitKey(KEY_INPUT_RETURN) && System.oldEnterKey == 0 && !System.isNowFishingFlag && !fade.isStopPlayer && !System.isFishingPerfect && !System.isNowCollisionHome)
	{
		System.EnterKeyCount++;
		if (System.EnterKeyCount == 1)
		{
			System.isFishingFlag = true;
			state = (int)I_FISHING;
		}
		else if (System.EnterKeyCount == 2)
		{
			isAnimEnd = false;
			state = (int)O_FISHING;
		}
	}

	if (CheckHitKey(KEY_INPUT_T) && System.BackTitleInfoChar == 0)
	{
		System.isBackTitle = true;
	}

	if (CheckHitKey(KEY_INPUT_I) && System.BackTitleInfoChar == 0)
	{
		System.isGoInfoFlag = true;
		System.AgeSceneSave = NowScene;
	}
	if (CheckHitKey(KEY_INPUT_B) && System.SkillHaveCount >= 10 && level >= 60)
	{
		System.isLastBossGo = true;
	}
	System.oldEnterKey = fade.isStopPlayer ? 0 : CheckHitKey(KEY_INPUT_RETURN);

	System.BackTitleInfoChar = CheckHitKey(KEY_INPUT_T) && CheckHitKey(KEY_INPUT_I);



	for (int i = 0; i < System.NowActiveKeyLength; i++)
	{
		if (System.isNowActiveKey[i])
		{
			System.isAllKeyActive = true;
			break;
		}
		else System.isAllKeyActive = false;
	}

	if (System.isAllKeyActive && !System.isFishingFlag) state = (int)WALK;
	else if (!System.isAllKeyActive && !System.isFishingFlag) state = (int)IDLE;

}

//釣りのシーンのときのプレイヤーの状態を管理するための関数
void Player::PlayerStateMesod(GameSystem& System)
{
	//今の状態に応じて、アニメーションの状態を変化させる
	switch (state)
	{
	case (int)IDLE:

		System.isLoop = true;
		System.isActivePlayer = true;
		PlayerAnim(state, System.isLoop, System.isActivePlayer, System.isInversion);
		break;
	case (int)WALK:

		System.isLoop = true;
		System.isActivePlayer = true;
		PlayerAnim(state, System.isLoop, System.isActivePlayer, System.isInversion);
		break;
	case (int)I_FISHING:

		if (isAnimEnd)
		{
			//釣りのアニメーションから待機状態までの座標ずれを防ぐために微調整する
			//座標を直接動かす理由：画像自体の立ち位置がずれているから
			if (!System.isFishingWaitOnesFlag)
			{
				if (!System.isInversion)pos.x -= 45;
				//else player.pos.x += 45;
				System.isFishingWaitOnesFlag = true;
			}
			System.isFishingWaiting = true;
			System.isNowFishingFlag = false;
			pos.y = 420;
			System.isLoop = true;
			System.isActivePlayer = false;
			PlayerAnim((int)W_FISHING, System.isLoop, System.isActivePlayer, System.isInversion);

		}
		else
		{
			//釣りのアニメーションときの座標ずれを防ぐ
			if (!System.isFishingOnesFlag)
			{
				if (!System.isInversion) pos.x += 45;
				else pos.x += 5;
				System.isFishingOnesFlag = true;
			}
			System.isNowFishingFlag = true;
			System.isLoop = false;
			System.isActivePlayer = false;
			pos.y = 430;
			PlayerAnim(state, System.isLoop, System.isActivePlayer, System.isInversion);
		}
		break;
	case (int)O_FISHING:
		System.isFishingEnd = true;
		System.FishingColliderExitMesod();
		System.isFishingOnesFlag = false;
		System.isFishingWaitOnesFlag = false;
		System.isFishingWaiting = false;
		System.isLoop = false;
		System.isActivePlayer = false;
		PlayerAnim(state, System.isLoop, System.isActivePlayer, System.isInversion);

		//釣りの終わりのアニメーションを終了したときにisAnimEndを初期化する
		if (isAnimEnd)
		{
			isAnimEnd = false;
			System.isFishingFlag = false;
			System.EnterKeyCount = 0;
			System.isHitFlag = false;
		}
		break;
	}
}
