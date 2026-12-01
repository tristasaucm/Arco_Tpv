#pragma once
#include "GameState.h"
#include "Button.h"
class Game;
class MainMenuState : public GameState
{
public:
	static constexpr int WINDOW_WIDTH = 800;
	static constexpr int WINDOW_HEIGHT = 600;

	MainMenuState(Game*);
	~MainMenuState();
	

private:
	// Indica cuando se termino el juego
};
