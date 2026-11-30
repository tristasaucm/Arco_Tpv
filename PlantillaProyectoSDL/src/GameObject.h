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
	GameObject(GameState* gamestate) : gameState(gamestate) {};
	virtual void render() const;
	virtual bool update(float delta);
	
};
