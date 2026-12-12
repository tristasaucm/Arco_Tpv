#pragma once
#include <list>
#include "GameObject.h"
#include "EventHandeler.h"
#include <SDL3_image/SDL_image.h>
#include <string>
using namespace std;
class Game;
class GameState
{
public:
	virtual ~GameState();
	virtual bool update(float dt);
	virtual void render() const;
	virtual void handleEvent(const SDL_Event& event);
	void guardaPartida(string);
	void cargaPartida(string);
	void addEventListener(EventHandler* event);
	void addObject(GameObject* object);
	Game* getGame() const;

	
protected:
	list<GameObject*> gameObjects;
	list<EventHandler*> eventHandlers;
	Game* game;
};
