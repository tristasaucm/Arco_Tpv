#include "EndState.h"
#include "game.h"
#include "Button.h"
#include "PlayState.h"
EndState::EndState(Game* game, bool lose) {
	this->game = game;
	this->lose = lose;
	//Escribimos una cosa o otra dependiendo si hemos perdido
	Button* exitBtn = new Button(Rectangle(Point2D<>(400.0f, 450.0f), 100, 60), game->getTextures(game->TEXTOSALIR), this);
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
