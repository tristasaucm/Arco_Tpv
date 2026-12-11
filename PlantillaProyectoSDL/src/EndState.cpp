#include "EndState.h"
#include "game.h"
#include "Button.h"
#include "PlayState.h"
EndState::EndState(Game* game, bool lose) {
	this->game = game;
	this->lose = lose;
	//Escribimos el nivel
	Label* Puntuacion = new Label(Rectangle(Point2D<>(350.0f, 150.0f), 240, 60), game->getTextures(game->TEXTOPUNTUACION), this);
	addObject(Puntuacion);
	Label* Nivel = new Label(Rectangle(Point2D<>(350.0f, 200.0f), 240, 60), game->getTextures(game->TEXTOPUNTUACION), this);
	addObject(Nivel);
	Button* exitBtn = new Button(Rectangle(Point2D<>(400.0f, 350.0f), 100, 60), game->getTextures(game->TEXTOSALIR), this);
	exitBtn->connect([game]() {
		game->exitGame();
		});
	addObject(exitBtn);
	addEventListener(exitBtn);
	Button* playBtn = new Button(Rectangle(Point2D<>(400.0f, 250.0f), 240, 60), game->getTextures(game->TEXTONUEVAPARTIDA), this);
	playBtn->connect([game]() {
		game->pushState(new PlayState(game));
		});
	addObject(playBtn);
	addEventListener(playBtn);
}
EndState::~EndState() {

}
