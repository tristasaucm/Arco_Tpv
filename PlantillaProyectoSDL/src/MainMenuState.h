#pragma once
#include "gameState.h"
#include "Button.h"
class Game;
class MainMenuState : public GameState
{
public:
	MainMenuState(Game*);
	~MainMenuState();
	

private:
	list<Button*> Botones;
	Label* bg;
	// Indica cuando se termino el juego
	bool exit;
};
