#include "PauseState.h"
#include "PlayState.h"
#include "game.h"
#include "MainMenuState.h"

PauseState::PauseState(Game* game,PlayState* playState){
	this->game = game;
	this->playState = playState;
	// TODO: Poner una instantanea de fondo
	fileDialog = new FileDialog(this, "../assets/");
	fileDialog->addFilter("Partidas guardadas", "txt");
	addObject(fileDialog);
	// Crear los botones
	Button* continueBtn = new Button(Rectangle(Point2D<>(400.0f, 100.0f), 200, 60), game->getTextures(game->TEXTOCONTINUAR), this);
	continueBtn->connect([game]() {
		game->popState();
		});
	addObject(continueBtn);
	addEventListener(continueBtn);
	Button* GuardarBtn = new Button(Rectangle(Point2D<>(400.0f, 220.0f), 320, 60), game->getTextures(game->TEXTOGUARDARPARTIDA), this);
	GuardarBtn->connect([this]() {
		fileDialog->saveFile([this](std::string path) {
			this->playState->saveGame(path); 
		});
	});
	addObject(GuardarBtn);
	addEventListener(GuardarBtn);
	Button* cargarBtn = new Button(Rectangle(Point2D<>(400.0f, 300.0f), 280, 60), game->getTextures(game->TEXTOCARGARPARTIDA), this);
	cargarBtn->connect([this]() {
		fileDialog->openFile([this](std::string path) {
		this->playState->openSavedGame(path);
		this->game->popState();
		});
		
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
