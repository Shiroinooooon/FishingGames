#pragma once

# include "FishHedder.h"
# include "BattleClass.h"

//コマンドの種類
enum COMMAND
{
	ATTACK,
	SKILL,
	RUN
};

//SEの種類
enum SE_KIND
{
	DAMAGE
};

int ArrowLoadGraph;

//バトルシーンに入ったら一度だけ実行される関数
void BATTLE::BattleStartMesod(GameSystem &System, FISH &fish, Player &player, int fishNum, bool isBoss)
{
	if (!isStartBattleFlag)
	{
		BattleAgeHp = player.hp;
		
		if (!isBoss)
		{
			fish.level = player.level;
			RandGetSkillNum = rand() % 2;
			
		}
		else
		{
			fish.level = L_level;
		}

		fish.hp = isBoss ? L_hp + ((player.level - 1) * 2) : fhp[fishNum] + ((player.level - 1) * 2);
		fish.power = isBoss ? L_power + ((player.level - 1) * 1) : fp[fishNum] + ((player.level - 1) * 1);

		MaxFishHp = fish.hp;
		System.AudioStartMesod(BattleNumber);
		for (int i = 0; i < 3; i++)
		{
			if (player.skill[i].c_str() != NULL) MaxSkillCount++;
		}
		isStartBattleFlag = true;

	}
}

void BATTLE::EnemyHpBarDrawMesod(int width, int height,FISH &fish)
{
	//ここから割合で減らすように計算する
	//HPを割合で減らすようにするために比例式をたて、計算する

	if (!fade.isBGDrawEnd)
	{
		int NowHpRatio = (AllDamageCount * 100) / MaxFishHp;
		int HpBarRatio = ((MaxHpPos * 2) * NowHpRatio) / 100;



		DrawBox((width / 2) - 200, (height / 2) - 200, (width / 2) + 200, (height / 2) - 170, GetColor(255, 255, 255), true);
		DrawBox((width / 2) - 195, (height / 2) - 195, ((width / 2) + MaxHpPos) - (HpBarRatio >= 390 ? 390 : HpBarRatio), (height / 2) - 175, GetColor(255, 0, 0), true);
	}

	

	
	
}

void BATTLE::PlayerHpDrawMesod(int width, int height, Player &player)
{
	if (!fade.isBGDrawEnd)
	{
		DrawBox((width / 2) + 200, (height / 2), (width / 2) + 380, (height / 2) + 120, GetColor(255, 255, 255), true);
		DrawBox((width / 2) + 210, (height / 2) + 10, (width / 2) + 370, (height / 2) + 110, GetColor(0, 0, 0), true);

		SetFontSize(25);
		BattleDrawText((width / 2) + 240, (height / 2) + 50, "HP : %d", player.hp);
		SetFontSize(16);
	}
	
}



//クールタイムをカウントしてくれる関数
bool BATTLE::WaitTimerMesod(int MaxSecond, bool isWaitEnd)
{
	CountUp += 0.01f;
	if (CountUp > MaxSecond)
	{
		CountUp = 0;

		//クールタイムが過ぎたときに一度きり立たないフラグはここで立たせておいてfalseにしないようにする
		isWaitEndFlag = true;
		isBattleStartFlag = true;
		isBattleFirstFlag = true;

		return true;
	}
	else 
	{
		isWaitEndFlag = false;
		return false;
	}
	
}

void BATTLE::SkillKindTextActive(std::string Skill)
{
	//スキルによって表示されるテキストを違くする
	if (Skill == SkillName[0])			BattleDrawText(180, 515, "スキル：%sを発射した！", Skill);
	else if (Skill == SkillName[1])		BattleDrawText(180, 515, "スキル：%sを発動した！", Skill);
	else if (Skill == SkillName[2])		BattleDrawText(180, 515, "スキル：%sで敵を攻撃した！", Skill);
	else if (Skill == SkillName[3])		BattleDrawText(180, 515, "スキル：%sを使った！", Skill);
	else if (Skill == SkillName[4])		BattleDrawText(180, 515, "スキル：%sを発動した！", Skill);
	else if (Skill == SkillName[5])		BattleDrawText(180, 515, "スキル：%sで敵にかみついた！", Skill);
	else if (Skill == SkillName[6])		BattleDrawText(180, 515, "スキル：%sで敵にとびついた！", Skill);
	else if (Skill == SkillName[7])		BattleDrawText(180, 515, "スキル：%sを使って敵をだました！", Skill);
	else if (Skill == SkillName[8])		BattleDrawText(180, 515, "スキル：%sで敵に思い切りぶつかった！", Skill);
	else if (Skill == SkillName[9])		BattleDrawText(180, 515, "スキル：%sで思い切り敵にかみついた！", Skill);
	else if (Skill == SkillName[10])	BattleDrawText(180, 515, "スキル：%sを敵に挑んだ！", Skill);
	else if (Skill == SkillName[11])	BattleDrawText(180, 515, "スキル：%sで相手に毒をかけた！", Skill);
	else if (Skill == SkillName[12])	BattleDrawText(180, 515, "スキル：%sで周囲に振動をおこした！", Skill);
	else if (Skill == SkillName[13])	BattleDrawText(180, 515, "スキル：%sで相手をだまし、攻撃した！", Skill);
	else if (Skill == SkillName[14])	BattleDrawText(180, 515, "スキル：%sで敵に水を吹きかけた！", Skill);
	else if (Skill == SkillName[15])	BattleDrawText(180, 515, "スキル：%sを使い敵を引きずった！", Skill);
	else if (Skill == SkillName[16])	BattleDrawText(180, 515, "スキル：%sを使い敵を押しつぶした！", Skill);
	else if (Skill == SkillName[17])	BattleDrawText(180, 515, "スキル：%sを使い敵を思い切りたたいた！", Skill);
	else if (Skill == SkillName[18])	BattleDrawText(180, 515, "スキル：%sで棘を突き出した！", Skill);
	else if (Skill == SkillName[19])	BattleDrawText(180, 515, "スキル：%sでしっぽを使って何度もたたいた！", Skill);
}

int BATTLE::SkillActiveMesod(std::string Skill, Player &player, FISH &fish, int turn)
{
	//スキルによってのダメージ量を
	if (Skill == SkillName[0])			return turn == (int)PLAYER ? player.power * 1.5f : fish.power * 1.5f;
	else if (Skill == SkillName[1])		return turn == (int)PLAYER ? player.power * 1.3f : fish.power * 1.3f;
	else if (Skill == SkillName[2])		return turn == (int)PLAYER ? player.power * 1.4f : fish.power * 1.4f;
	else if (Skill == SkillName[3])		return turn == (int)PLAYER ? player.power * 1.6f : fish.power * 1.6f;
	else if (Skill == SkillName[4])		return turn == (int)PLAYER ? player.power : fish.power;
	else if (Skill == SkillName[5])		return turn == (int)PLAYER ? player.power * 1.4f : fish.power * 1.4f;
	else if (Skill == SkillName[6])		return turn == (int)PLAYER ? player.power * 1.2f : fish.power * 1.2f;
	else if (Skill == SkillName[7])		return turn == (int)PLAYER ? player.power * 1.1f : fish.power * 1.1f;
	else if (Skill == SkillName[8])		return turn == (int)PLAYER ? player.power * 1.3f : fish.power * 1.3f;
	else if (Skill == SkillName[9])		return turn == (int)PLAYER ? player.power * 1.5f : fish.power * 1.5f;
	else if (Skill == SkillName[10])	return turn == (int)PLAYER ? player.power * 1.2f : fish.power * 1.2f;
	else if (Skill == SkillName[11])	return turn == (int)PLAYER ? player.power * 1.2f : fish.power * 1.2f;
	else if (Skill == SkillName[12])	return turn == (int)PLAYER ? player.power * 1.6f : fish.power * 1.6f;
	else if (Skill == SkillName[13])	return turn == (int)PLAYER ? player.power * 1.1f : fish.power * 1.1f;
	else if (Skill == SkillName[14])	return turn == (int)PLAYER ? player.power * 1.3f : fish.power * 1.3f;
	else if (Skill == SkillName[15])	return turn == (int)PLAYER ? player.power * 1.2f : fish.power * 1.2f;
	else if (Skill == SkillName[16])	return turn == (int)PLAYER ? player.power * 1.4f : fish.power * 1.4f;
	else if (Skill == SkillName[17])	return turn == (int)PLAYER ? player.power : fish.power;
	else if (Skill == SkillName[18])	return turn == (int)PLAYER ? player.power * 1.2f : fish.power * 1.2f;
	else if (Skill == SkillName[19])	return turn == (int)PLAYER ? player.power * 1.5f : fish.power * 1.5f;
}



void BATTLE::SkillGetMesod(Player &player, std::string GetSkillName)
{
	for (int i = 0; i < 20; i++)
	{
		if (player.skillList[i] == GetSkillName) break;
		else if (player.skillList[i].c_str() == NULL)
		{
			player.skillList[i] = GetSkillName.c_str();
			break;
		}
		
	}
}

void BATTLE::ChangeTurnCount(FISH& fish,Player &player , bool isSkillUse)
{
	if (!isChangeTurnFlag)
	{
		TurnChangeCountUp += 0.01f;
		if (TurnChangeCountUp > 0.7f)
		{
			TurnChangeCountUp = 0;
			CountUp = 0;
			turn = (int)ENEMY;
			isChangeTurnFlag = true;
			isNotBackAttack = false;

			//ダメージ音を一度きり行う
			if (!isDamageGiveFlag)
			{
				
				//敵のHPを減らす
				fish.hp -= isSkillUse ? SkillActiveMesod(player.skill[NowSkillNum], player, fish, turn) : player.power;
				AllDamageCount += isSkillUse ? SkillActiveMesod(player.skill[NowSkillNum], player,fish, turn) : player.power;
				if (fish.hp <= 0) isEnemyDethFlag = true;
				isDamageGiveFlag = true;
			}
		}

	}
}

void BATTLE::BattleFadeIn()
{
	fade.isBGDrawEnd = true;
	nextFadeTimer += 0.01f;
	if (nextFadeTimer >= nextMaxFadeTimer)
	{
		nextFadeTimer = nextMaxFadeTimer;
		isGoFadeIn = true;
	}
}

//戦闘についてのテキストをまとめて管理するための関数
void BATTLE::TextActiveMesod(GameSystem &System, Player& player, FISH& fish, bool isBoss)
{
	if (!isPlayerDethFlag && !isEnemyDethFlag && !fade.isBGDrawEnd)
	{
		switch (turn)
		{
		case (int)PLAYER:


			if (!isSelCommand && !WaitTimerMesod(1, isWaitEndFlag = false) && !isSelCommandStart)
			{
				SetFontSize(25);
				BattleDrawText(180, 515, "%sのターン！", player.name);
				SetFontSize(16);
			}
			else if (isCommandDecide && !isDecideSkill)
			{
				switch (NowSelPos)
				{
				case (int)ATTACK:
					isNotBackAttack = true;
					SetFontSize(25);
					BattleDrawText(180, 515, "%sは%sに通常攻撃で%dダメージ与えた！", player.name, fish.name, player.power);
					SetFontSize(16);
					if (!isPlayerPlaySE)
					{
						System.SEStartMesod((int)DAMAGE);
						isPlayerPlaySE = true;
					}
					ChangeTurnCount(fish, player, false);
					
					break;
				case (int)SKILL:
					if (player.skill[0].c_str() == NULL &&
						player.skill[1].c_str() == NULL &&
						player.skill[2].c_str() == NULL) isSkillCommandNULL = true;

					if (isSkillCommandNULL)
					{
						SetFontSize(25);
						BattleDrawText(260, 515, "使えるスキルがないよ！");
						SetFontSize(16);
					}
					else
					{
						DrawRotaGraph(SkillSelGraphPosX[NowSkillNum], 528, 2, 0, ArrowLoadGraph, true, false, false);
						for (int i = 0; i < 3; i++)
						{
							SetFontSize(25);
							BattleDrawText(SkillSelPosX[i], 515, "%s", player.skill[i]);
							SetFontSize(16);
						}
					}
					break;
				case (int)RUN:
					isPlayerRunFlag = true;
					SetFontSize(25);
					BattleDrawText(180, 515, "%sは%sを海に投げ込んだ！", player.name, fish.name);
					SetFontSize(16);

					isGoFadeIn = true;
					break;
				}
			}
			else if (isDecideSkill)
			{
				SetFontSize(25);
				//BattleDrawText(180, 515, "%sは%sに%sをつかった！", player.c.name, fish.c.name, player.skill[NowSkillNum]);

				if (!isSkillTextActive)
				{
					SkillCountUp += 0.01f;
					if (SkillCountUp > 3.0f)
					{
						SkillCountUp = 0;
						isSkillTextActive = true;
					}
				}

				if (NowSelPos == (int)SKILL && !isSkillTextActive)
				{
					SkillKindTextActive(player.skill[NowSkillNum]);
				}
				else if (NowSelPos == (int)SKILL && isSkillTextActive)
				{
					BattleDrawText(140, 525, "%sは%sに%dダメージ与えた！", player.name.c_str(), fish.name.c_str(), SkillActiveMesod(player.skill[NowSkillNum].c_str(), player, fish, turn));
					if (!isPlayerPlaySE)
					{
						System.SEStartMesod((int)DAMAGE);
						isPlayerPlaySE = true;
					}
					//関数追加
					ChangeTurnCount(fish, player, true);
				}

				SetFontSize(16);
			}
			else if (isSelCommand)
			{
				BattleDrawText(140, 525, "%sは%sに%dダメージ与えた！", player.name, fish.name, player.power);
			}

			break;
		case (int)ENEMY:

			if (isWaitEndFlag) isEnemyBattleStartFlag = true;

			if (!WaitTimerMesod(1, isWaitEndFlag = false) && !isEnemyBattleStartFlag)
			{
				SetFontSize(25);
				BattleDrawText(180, 515, "%sのターン！", fish.name);
				SetFontSize(16);

			}
			else if (isEnemyBattleStartFlag)
			{
				SetFontSize(25);
				BattleDrawText(180, 515, "%sは「%s」で%dダメージ与えた！", fish.name, fish.Skill[EnemySkillNum], SkillActiveMesod(fish.Skill[EnemySkillNum], player, fish, turn));
				SetFontSize(16);
				if (!isEnemyPlaySE)
				{
					System.SEStartMesod((int)DAMAGE);
					isEnemyPlaySE = true;
				}
				if (!isChangeTurnFlag)
				{
					TurnChangeCountUp += 0.01f;
					if (TurnChangeCountUp > 2.0f)
					{
						TurnChangeCountUp = 0;
						CountUp = 0;
						turn = (int)PLAYER;
						isChangeTurnFlag = true;
						
						player.hp -= SkillActiveMesod(fish.Skill[EnemySkillNum].c_str(), player, fish, turn);
					}

				}
			}
			break;
		}
	}
	else
	{
		//プレイヤーが死んだときの処理
		if (isPlayerDethFlag)
		{
			SetFontSize(25);
			BattleDrawText(180, 515, "%sは死んでしまった！", player.name.c_str());
			SetFontSize(16);

			BattleFadeIn();
		}
		else if (isEnemyDethFlag)
		{
			if (!isBoss)
			{
				SetFontSize(25);
				BattleDrawText(180, 515, "%sを倒した！\nスキル：「%s」を獲得した！", fish.name.c_str(), fish.Skill[RandGetSkillNum].c_str());
				SetFontSize(16);

				SkillGetMesod(player, fish.Skill[RandGetSkillNum].c_str());
			}

			isWinFlag = true;

			BattleFadeIn();
			
		}
	}
	
}


void BATTLE::CommandSelTextDraw()
{
	SetFontSize(20);
	BattleDrawText(150, 280, "こうげき");
	BattleDrawText(150, 330, "スキル");
	BattleDrawText(150, 380, "にがす");
	SetFontSize(16);
}

void BATTLE::CommnadSelectSystemMesod()
{
	DrawRotaGraph(130, SelPosY[NowSelPos], 2, 0, ArrowLoadGraph, true, false, false);

	if (!isCommandDecide)
	{
		if (CheckHitKey(KEY_INPUT_DOWN) && OldKey == 0)
		{
			NowSelPos++;
		}

		if (CheckHitKey(KEY_INPUT_UP) && OldKey == 0)
		{
			NowSelPos--;
		}

		if (CheckHitKey(KEY_INPUT_RETURN) && OldKey == 0 && !isCommandDecide)
		{
			isCommandDecide = true;
			SelCommand = NowSelPos;
		}

		NowSelPos = (NowSelPos + 3) % 3;
		OldKey = CheckHitKey(KEY_INPUT_DOWN) || CheckHitKey(KEY_INPUT_UP) || CheckHitKey(KEY_INPUT_RETURN);
	}
}



void BATTLE::CommandSelectResultMesod()
{
	if (isCommandDecide)
	{
		if (CheckHitKey(KEY_INPUT_B) && OldKey == 0 && !isNotBackAttack)
		{
			isCommandDecide = false;
		}

		if (NowSelPos == (int)SKILL)
		{
			if (CheckHitKey(KEY_INPUT_RIGHT) && OldKey == 0)
			{
				NowSkillNum++;
			}

			if (CheckHitKey(KEY_INPUT_LEFT) && OldKey == 0)
			{
				NowSkillNum--;
			}

			if (CheckHitKey(KEY_INPUT_RETURN) && OldKey == 0 && !isSkillCommandNULL)
			{
				isDecideSkill = true;
			}

			if (MaxSkillCount != 0)
			{
				NowSkillNum = (NowSkillNum + MaxSkillCount) % MaxSkillCount;
			}
			

			
		}

		OldKey =
			CheckHitKey(KEY_INPUT_B) || CheckHitKey(KEY_INPUT_RIGHT) || CheckHitKey(KEY_INPUT_LEFT) || CheckHitKey(KEY_INPUT_RETURN);
		
	}
}

void BATTLE::DrawCommandMesod(Player &player)
{
	if (!isPlayerRunFlag)
	{
		CommandBackGroundDraw();
		CommandSelTextDraw();
		CommnadSelectSystemMesod();
	}
	
	CommandSelectResultMesod();
	
}

void BATTLE::BattleSystem(Player &player, FISH &fish, bool isBoss)
{
	BattleSystemGraphDraw();

	if (player.hp >= 0 && fish.hp >= 0)
	{
		if (isBattleStartFlag)
		{
			switch (turn)
			{
				//プレイヤーのターン
			case (int)PLAYER:
				isEnemyBattleStartFlag = false;
				isChangeTurnFlag = false;
				isEnemyTurnOnesFlag = false;
				isEnemyPlaySE = false;
				TextActiveMesod(System, player, fish, isBoss);
				if (!isSelCommand && isWaitEndFlag) isSelCommandStart = true;

				if (isSelCommandStart)
				{
					DrawCommandMesod(player);
				}
			
				break;
				//エネミーのターン
			case (int)ENEMY:
				if (!isEnemyTurnOnesFlag)
				{
					EnemySkillNum = rand() % 2;

					isEnemyTurnOnesFlag = true;
				}
				//ここのフラグの初期化は関数化したい
				isSelCommandStart = false;
				SkillCountUp = 0;
				isPlayerPlaySE = false;
				isSelCommand = false;
				isSkillTextActive = false;
				isCommandDecide = false;
				isDamageGiveFlag = false;
				isChangeTurnFlag = false;
				isSkillCommandNULL = false;
				isDecideSkill = false;
				TextActiveMesod(System, player,fish, isBoss);

				break;
			}
		}
	}
	else
	{
		TextActiveMesod(System, player, fish, isBoss);
		if (player.hp <= 0)
		{
			isPlayerDethFlag = true;
		}
		else if (fish.hp <= 0)
		{
			isEnemyDethFlag = true;
		}
	}

	if (!isBattleFirstFlag && !WaitTimerMesod(1, isWaitEndFlag = false))
	{
		SetFontSize(25);
		BattleDrawText(180, 515, "%sが現れた！", fish.name);
		SetFontSize(16);
	}
}