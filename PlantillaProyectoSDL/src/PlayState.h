#pragma once
#include "GameState.h"
class SceneObject;
class Bow;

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
