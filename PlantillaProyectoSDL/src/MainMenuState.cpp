#include "MainMenuState.h"
#include "game.h"
using namespace std;

MainMenuState::MainMenuState(Game* game) 
{
	this->game = game;
	// Crear los botones
	Label* bg = new Label(Rectangle(Point2D<>(0.0f, 0.0f), game->WINDOW_WIDTH, game->WINDOW_HEIGHT), game->getTextures(game->MENUBACKGROUND), this);
	addObject(bg);
	Button* exitBtn = new Button(Rectangle(Point2D<>(200.0f, 250.0f), 70, 100), game->getTextures(game->TEXTOSALIR),this );
	exitBtn->connect([game]() {
		game->exitGame();
	});
	addObject(exitBtn);
	addEventListener(exitBtn);
}
MainMenuState::~MainMenuState()
{
	for (Button* b:Botones) {
		delete b;
	}
}
