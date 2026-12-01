#pragma once
#include "GameState.h"
#include "rectangle.h"
class SceneObject;
//class Bow;

class PlayState : public GameState
{
public:

	PlayState(Game* game);
	~PlayState();
	void checkCollision(Rectangle&);
	void handleEvent(const SDL_Event& event) override;
private:

protected:

	//Bow* bow;
	list<SceneObject*> sceneObjects;
};
