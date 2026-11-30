#pragma once
#include "rectangle.h"
#include "GameObject.h"
#include "texture.h"
#include "PlayState.h"
class SceneObject : public GameObject
{
protected:
	PlayState* getState();
	SceneObject(PlayState);
	~SceneObject();
public:

};
