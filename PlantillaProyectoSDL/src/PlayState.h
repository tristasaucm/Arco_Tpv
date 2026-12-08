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
	bool checkCollision(Rectangle&);
	void addObject(SceneObject* obj);
	void handleEvent(const SDL_Event& event) override;
	void removeSceneObject(list<SceneObject*>::iterator);
private:

protected:

	//Bow* bow;
	list<SceneObject*>::iterator itScene;
	list<SceneObject*> sceneObjects;
};
