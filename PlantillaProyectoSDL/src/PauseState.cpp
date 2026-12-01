#include "PauseState.h"
#include "PlayState.h"
#include "game.h"
#include "MainMenuState.h"
PauseState::PauseState(Game* game) {
	this->game = game;
	// TODO: Poner una instantanea de fondo
	// Crear los botones
	Button* continueBtn = new Button(Rectangle(Point2D<>(300.0f, 50.0f), 170, 80), game->getTextures(game->TEXTOCONTINUAR), this);
	continueBtn->connect([game]() {
		game->popState();
		});
	addObject(continueBtn);
	addEventListener(continueBtn);
	Button* cargarBtn = new Button(Rectangle(Point2D<>(280.0f, 170.0f), 220, 100), game->getTextures(game->TEXTOCARGARPARTIDA), this);
	cargarBtn->connect([game]() {
		game->popState();
		});
	addObject(cargarBtn);
	addEventListener(cargarBtn);
	Button* GuardarBtn = new Button(Rectangle(Point2D<>(280.0f, 270.0f), 220, 100), game->getTextures(game->TEXTOGUARDARPARTIDA), this);
	GuardarBtn->connect([game]() {
		game->popState();
		});
	addObject(GuardarBtn);
	addEventListener(GuardarBtn);
	Button* menuBtn = new Button(Rectangle(Point2D<>(280.0f, 400.0f), 220, 100), game->getTextures(game->TEXTOVOLVERMENU), this);
	menuBtn->connect([game]() {
		game->replaceState(new MainMenuState(game));
		});
	addObject(menuBtn);
	addEventListener(menuBtn);
	Button* exitBtn = new Button(Rectangle(Point2D<>(300.0f, 500.0f), 120, 80), game->getTextures(game->TEXTOSALIR), this);
	exitBtn->connect([game]() {
		game->exitGame();
		});
	addObject(exitBtn);
	addEventListener(exitBtn);
}
PauseState::~PauseState() {
	
}
