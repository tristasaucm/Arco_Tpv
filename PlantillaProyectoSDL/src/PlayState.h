#pragma once
#include "GameState.h"
#include "SceneObject.h"
#include "Bow.h"

class PlayState : public GameState
{
public:

	PlayState();
	~PlayState();
	void checkCollision();
private:

protected:
	Bow* bow;
	list<SceneObject*> sceneObjects;
};
