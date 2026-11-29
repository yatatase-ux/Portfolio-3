#pragma once
#include "SceneBase.h"

class SceneTitle : public SceneBase
{
private:

	int image;
	int stsImage;

	int count;

public:

	~SceneTitle();
	SCENE_CLASS(SceneTitle);

};

