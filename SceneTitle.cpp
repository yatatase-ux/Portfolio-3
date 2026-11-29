#include "SceneTitle.h"
#include "SceneInclude.h"
#include "SceneMainMenu.h"

SceneTitle::~SceneTitle()
{
	DeleteGraph(image);
}

SCENE_ENTER(SceneTitle)
{
	image = LoadGraph("Data/image/Title/title1.jpg");
	stsImage = LoadGraph("Data/image/UI/StS.png");
	count = 60;
}

SCENE_UPDATE(SceneTitle)
{
	count--;
	if (count < 0)
	{
		count = 60;
	}

	if (key->Push(SPACE))
	{
		manager->ChangeState(std::make_unique<SceneMainMenu>());
	}
}

SCENE_DRAW(SceneTitle)
{
//	DrawCenterString(200, 200, "Title", GetColor(255, 255, 255), 30);

	DrawExtendGraphF(0.0f, 0.0f, SCREEN_W, SCREEN_H, image, TRUE);

	if(count > 20)
	{
		DrawRotaGraph(400.0f, 600.0f, 0.25, 0.0f, stsImage, TRUE);
	}
}

SCENE_EXIT(SceneTitle)
{

}
