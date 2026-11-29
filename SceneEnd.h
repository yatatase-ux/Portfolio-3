#pragma once
#include "SceneBase.h"
#include "PlayerState.h"
#include "ScreenSize.h"

class SceneEnd :  public SceneBase
{
	PlayerState result;
	int image;

public:
	SceneEnd(PlayerState r);

	SCENE_CLASS(SceneEnd);

};

