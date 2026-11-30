#pragma once
#include <list>
#include "GameObject.h";
#include "EventHandeler.h"
#include <SDL3_image/SDL_image.h>
using namespace std;
class GameState
{
public:
	GameState(Game*);
	virtual ~GameState();
	bool update(float dt);
	void render() const;
	void handleEvent(const SDL_Event& event);
	void getGame() const;
	void addEventListener(EventHandler* event);
	void addObject(GameObject* object);
	GameState* getGame();

private:
	list<GameObject*> gameObjects;
	list<EventHandler*> eventHandlers;
protected:
	Game* game;
};
