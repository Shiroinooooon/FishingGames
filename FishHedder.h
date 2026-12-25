#pragma once

//魚の種類を列挙する
enum F_KIND
{
	MAGURO,
	SABA,
	MADAI,
	HIRAME,
	BURI,
	SAKE,
	TATIUO,
	SUZUKI,
	KATUO,
	IWASI,
};

//スキルの個数
enum SK_NUM
{
	SN_1,
	SN_2,
};

class FISH : public CHARA
{
private:
	std::string FishPath;
	
public:
	
	std::string Skill[2];
	//魚のデータをロードしたり、それぞれの魚のステータスを割り振る
	void FishLoadGraph(int num);
	void LastFishLoadGraph();
	FISH();//コンストラクタ
};

int FishLoadPath;

FISH::FISH()
{
	FishPath = { "Image/Fish/FishImage.png" };
}

//それぞれの魚の名前
std::string FishName[11] =
{ "マグロ", "サバ", "マダイ", "ヒラメ", "ブリ", "サケ",
"タチウオ", "スズキ", "カツオ", "イワシ", "アジ" };
//それぞれの魚が持つスキル

//それぞれの魚のHp
const int fhp[10] = { 25, 10, 15, 12, 15, 10, 16, 19, 20, 15 };
//const int fhp[10] = { 7, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
//それぞれの魚のPOWER
const int fp[10] = { 2, 1, 2, 3, 2, 2, 1, 2, 1, 1 };
//それぞれの魚のSHILED
const int fs[10] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
//それぞれの魚のLEVEL
const int fl[10] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
//それぞれの魚のスキルの名前
std::string SkillName[20] = { "水鉄砲", "電気ショック", "長い尾", "牙＆棘",
"吸い込み", "かみ砕く","飛び出す", "だまし",
"体当たり", "噛みつき", "押し合い", "毒体液",
"超振動", "死んだふり", "吹きかける", "引きずる",
"押しつぶす", "たたく", "突き出す", "たたき割る" };

//２つ目.cppを作るときに変数の重複が起きないようにするためにexternを使用して定義する
extern FISH fish[11];


FISH LastBossFish;//ラスボスのデータは別で宣言する

//魚の画像データをロードする
void FISH::FishLoadGraph(int num)
{
	FishLoadPath = LoadGraph(FishPath.c_str());

	for (int i = 0; i < 10; i++)
	{
		name = FishName[i];
		hp = fhp[i];
		power = fp[i];
		shield = fs[i];
		level = fl[i];
	}


	switch (num)
	{
	case (int)MAGURO:
		Skill[(int)SN_1] = "体当たり";
		Skill[(int)SN_2] = "超振動";
		break;
	case (int)SABA:
		Skill[(int)SN_1] = "押し合い";
		Skill[(int)SN_2] = "電気ショック";
		break;
	case (int)MADAI:
		Skill[(int)SN_1] = "かみ砕く";
		Skill[(int)SN_2] = "突き出す";
		break;
	case (int)HIRAME:
		Skill[(int)SN_1] = "だまし";
		Skill[(int)SN_2] = "引きずる";
		break;
	case (int)BURI:
		Skill[(int)SN_1] = "押しつぶす";
		Skill[(int)SN_2] = "噛みつき";
		break;
	case(int)SAKE:
		Skill[(int)SN_1] = "たたく";
		Skill[(int)SN_2] = "たたき割る";
		break;
	case (int)TATIUO:
		Skill[(int)SN_1] = "長い尾";
		Skill[(int)SN_2] = "牙＆棘";
		break;
	case (int)SUZUKI:
		Skill[(int)SN_1] = "吸い込み";
		Skill[(int)SN_2] = "飛び出す";
		break;
	case (int)KATUO:
		Skill[(int)SN_1] = "水鉄砲";
		Skill[(int)SN_2] = "毒体液";
		break;
	case (int)IWASI:
		Skill[(int)SN_1] = "吹きかける";
		Skill[(int)SN_2] = "死んだふり";
		break;
	}

}

//サメの画像データをロードする
void FISH::LastFishLoadGraph()
{
	LastBossFish.name = "サメ";
	for (int i = 0; i < 2; i++)
	{
		LastBossFish.Skill[i] = SkillName[rand() % 20];
	}
}

//敵の魚の画像をロードさせる
//関数のプロトタイプ宣言を行う
void EnemyFishLoad()
{
	for (int i = 0; i < 11; i++)
	{
		fish[i].FishLoadGraph(i);
	}
}
