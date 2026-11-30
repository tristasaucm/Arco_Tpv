#pragma once
//#include "game.h"
class Game;
class GameState;
class GameObject
{
protected:
	Game* game;
	GameState* gameState;

public:
	virtual ~GameObject();
	GameObject(GameState* gamestate);
	virtual void render() const = 0;
	virtual bool update(float delta)= 0;
	
};

