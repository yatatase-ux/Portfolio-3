#include "SceneEnd.h"
#include "SceneInclude.h"
#include "SceneTitle.h"
#include "SceneMainMenu.h"

SceneEnd::SceneEnd(PlayerState r)
	:result(r)
{

}

SCENE_ENTER(SceneEnd)
{
	switch (result)
	{
	case PlayerState::Clear:
		image = LoadGraph("Data/image/BG/clear.jpg");
		break;

	case PlayerState::Dead:
		image = LoadGraph("Data/image/BG/failed.jpg");
		break;
	}
}

SCENE_UPDATE(SceneEnd)
{
	if (key->Push(SPACE))
	{
		manager->ChangeState(std::make_unique<SceneMainMenu>());
	}
}

SCENE_DRAW(SceneEnd)
{
	DrawExtendGraphF(0.0f, 0.0f, SCREEN_W, SCREEN_H, image, TRUE);
}

SCENE_EXIT(SceneEnd)
{

}
