#include "PauseState.h"
#include "PlayState.h"
#include "game.h"

PauseState::PauseState(Game* game) {
	this->game = game;
	// TODO: Poner una instantanea de fondo
	// Crear los botones
	Button* continueBtn = new Button(Rectangle(Point2D<>(300.0f, 200.0f), 100, 50), game->getTextures(game->TEXTOCONTINUAR), this);
	continueBtn->connect([game]() {
		game->replaceState(new PlayState(game));
		});
	botones.push_back(continueBtn);
	addObject(continueBtn);
	addEventListener(continueBtn);
	
	Button* exitBtn = new Button(Rectangle(Point2D<>(330.0f, 250.0f), 70, 50), game->getTextures(game->TEXTOSALIR), this);
	exitBtn->connect([game]() {
		game->exitGame();
		});
	botones.push_back(exitBtn);
	addObject(exitBtn);
	addEventListener(exitBtn);
}
PauseState::~PauseState() {
	for (Button* b : botones) {
		delete b;
	}
}
