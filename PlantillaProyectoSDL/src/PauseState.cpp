#include "PauseState.h"
#include "PlayState.h"
#include "game.h"
#include "MainMenuState.h"
PauseState::PauseState(Game* game) {
	this->game = game;
	// TODO: Poner una instantanea de fondo
	// Crear los botones
	Button* continueBtn = new Button(Rectangle(Point2D<>(400.0f, 100.0f), 200, 60), game->getTextures(game->TEXTOCONTINUAR), this);
	continueBtn->connect([game]() {
		game->popState();
		});
	addObject(continueBtn);
	addEventListener(continueBtn);
	Button* GuardarBtn = new Button(Rectangle(Point2D<>(400.0f, 220.0f), 320, 60), game->getTextures(game->TEXTOGUARDARPARTIDA), this);
	GuardarBtn->connect([game]() {
		// game->popState();
		});
	addObject(GuardarBtn);
	addEventListener(GuardarBtn);
	Button* cargarBtn = new Button(Rectangle(Point2D<>(400.0f, 300.0f), 280, 60), game->getTextures(game->TEXTOCARGARPARTIDA), this);
	cargarBtn->connect([game]() {
		// game->popState();
		});
	addObject(cargarBtn);
	addEventListener(cargarBtn);
	Button* menuBtn = new Button(Rectangle(Point2D<>(400.0f, 420.0f), 280, 60), game->getTextures(game->TEXTOVOLVERMENU), this);
	menuBtn->connect([game]() {
		game->replaceState(new MainMenuState(game));
		});
	addObject(menuBtn);
	addEventListener(menuBtn);
	Button* exitBtn = new Button(Rectangle(Point2D<>(400.0f, 500.0f), 100, 60), game->getTextures(game->TEXTOSALIR), this);
	exitBtn->connect([game]() {
		game->exitGame();
		});
	addObject(exitBtn);
	addEventListener(exitBtn);
}
PauseState::~PauseState() {
	
}
