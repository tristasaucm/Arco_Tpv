#pragma once
#include <list>
#include "GameObject.h"
#include "EventHandeler.h"
#include <SDL3_image/SDL_image.h>
#include <string>
class Game;
class GameState
{
public:
	virtual ~GameState();
	virtual bool update(float dt);
	virtual void render() const;
	virtual void handleEvent(const SDL_Event& event);
	void addEventListener(EventHandler* event);
	void addObject(GameObject* object);
	Game* getGame() const;

	
protected:
	std::list<GameObject*> gameObjects;
	std::list<EventHandler*> eventHandlers;
	Game* game;
};
