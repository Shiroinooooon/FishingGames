#pragma once

//タイルの形式を列挙する
enum T_KIND
{
	SKY,
	SEA,
	GRASS,
	DART,
	CLOUD,
	B_GRASS
};

class MAP
{
	//マップ生成のタイルパスを配列にして宣言する
	std::string TilePath[6] =
	{ "Image/map/SkyTile.png" ,"Image/map/SeaTile.png", "Image/map/GrassTile.png",
	"Image/map/DartTile.png", "Image/map/CloudImage.png", "Image/map/B_GrassTile.png" };
	//マップチップと、木の画像を別々に保存する
	//→すべてのチップを設置した後に描画するため
	std::string TreePath = { "Image/map/TreeImage.png" };
	std::string HomePath = { "Image/Home/MyHome.png" };
	std::string ForestPath = { "Image/map/InForest.jpg" };
public:
	//すべてのタイルの合計数
	int TilePathLength = 6;
	//マップ生成に必要なパスをロードするためのint配列
	int LoadTilePath[6];

	//それぞれマップに必要なパスをロードする変数
	int LoadTreePath;
	int LoadHomePath;
	int LoadForest;

	//雲の発生個数を数値化
	int CloudCount = 7;
	//雲のY座標
	int CloudPosY[7];

	double TreeScaleRate = 0.1f;

	//16*16のタイルをX、Yそれぞれ何個ずつ配置するのかを二次元配列、intで表す
	int MapMake[60][60];
	int Map_X = 60;
	int Map_Y = 60;

	//池の描画
	int SeaCount = 0;
	//池と湖の境界：true→池を描画中、false→地上を描画中
	bool isSeaDrawFlag = false;

	//マップに必要なパスをロードする
	void TileLoadGraph();

	//釣りのシーンのマップをすべて描画するための関数
				//雲を描画するかどうか
	void DrawMapMesod(bool isCloudActive);

	//バトルシーンの描画を行う
	void BattleStageDraw(int width, int height);
};



//マップに必要なパスをロードする
void MAP::TileLoadGraph()
{
	for (int i = 0; i < TilePathLength; i++)
	{
		LoadTilePath[i] = LoadGraph(TilePath[i].c_str());
	}

	LoadTreePath = LoadGraph(TreePath.c_str());
	LoadHomePath = LoadGraph(HomePath.c_str());
	LoadForest = LoadGraph(ForestPath.c_str());

	for (int i = 0; i < CloudCount; i++)
	{
		CloudPosY[i] = rand() % 101;
	}
}

//釣りのシーンのマップをすべて描画するための関数
				//雲を描画するかどうか
void MAP::DrawMapMesod(bool isCloudActive)
{
	for (int i = 0; i < Map_Y; i++)
	{
		if (isSeaDrawFlag) SeaCount++;
		for (int j = 0; j < Map_X; j++)
		{
			if (i <= 30) MapMake[i][j] = DrawGraph(j * 16, i * 16, LoadTilePath[(int)SKY], true);
			else if (i <= 31 && j >= 30 && j <= 40) MapMake[i][j] = DrawGraph(j * 16, i * 16, LoadTilePath[(int)SEA], true);
			else if (i <= 31) MapMake[i][j] = DrawGraph(j * 16, i * 16, LoadTilePath[(int)GRASS], true);
			else 
			{
				//池を描画
				if (j >= 30 && j <= 40)
				{
					isSeaDrawFlag = true;
					if (SeaCount == 0 || SeaCount == 1)
					{
						MapMake[i][j] = DrawGraph(j * 16, i * 16, LoadTilePath[(int)SEA], true);
					}
					else if (SeaCount == 2 || SeaCount == 3)
					{
						if (j == 30 || j == 40) MapMake[i][j] = DrawGraph(j * 16, i * 16, LoadTilePath[(int)DART], true);
						else
						{
							MapMake[i][j] = DrawGraph(j * 16, i * 16, LoadTilePath[(int)SEA], true);
						}
					}
					else if (SeaCount == 4)
					{
						if (j <= 32 || j >= 38) MapMake[i][j] = DrawGraph(j * 16, i * 16, LoadTilePath[(int)DART], true);
						else
						{
							MapMake[i][j] = DrawGraph(j * 16, i * 16, LoadTilePath[(int)SEA], true);
						}
					}
					else MapMake[i][j] = DrawGraph(j * 16, i * 16, LoadTilePath[(int)DART], true);
				}
				else MapMake[i][j] = DrawGraph(j * 16, i * 16, LoadTilePath[(int)DART], true);
			}
		}
		
	}

	SeaCount = 0;
	isSeaDrawFlag = false;
	
	//雲の描画
	if (isCloudActive)
	{
		for (int i = 0; i < CloudCount; i++)
		{
			DrawRotaGraph(60 + (i * 120), 190 - CloudPosY[i], 0.1f, 0, LoadTilePath[(int)CLOUD], true, false, false);
		}
	}

	//木の描画を行う
	for (int i = 0; i < 14; i++)
	{
		DrawRotaGraph((30 + (i * 80)), 470, TreeScaleRate, 0, LoadTreePath, true, false, false);
	}

	DrawRotaGraph(100, 442, 0.2f, 0, LoadHomePath, true, false, false);
}

//バトルシーンの描画を行う
void MAP::BattleStageDraw(int width, int height)
{
	if (!fade.isBGDrawEnd)
	{
		DrawRotaGraph(width / 2, height / 2 - 60, 0.3f, 0, LoadForest, true, false, false);
	}
	
}

extern MAP map;