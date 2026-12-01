#include "MainMenuState.h"
#include "game.h"
#include "PlayState.h"
using namespace std;

MainMenuState::MainMenuState(Game* game) 
{
	this->game = game;
	// Crear los botones
	Label* bg = new Label(Rectangle(Point2D<>(0.0f, 0.0f), game->WINDOW_WIDTH, game->WINDOW_HEIGHT), game->getTextures(game->MENUBACKGROUND), this);
	addObject(bg);
	this->bg = bg;
	Button* exitBtn = new Button(Rectangle(Point2D<>(350.0f, 350.0f), 100, 80), game->getTextures(game->TEXTOSALIR),this );
	exitBtn->connect([game]() {
		game->exitGame();
	});
	addObject(exitBtn);
	addEventListener(exitBtn);
	Botones.push_back(exitBtn);
	Button* playBtn = new Button(Rectangle(Point2D<>(350.0f, 200.0f), 120, 100), game->getTextures(game->TEXTONUEVAPARTIDA), this);
	playBtn->connect([game]() {
		game->replaceState(new PlayState(game));
		});
	addObject(playBtn);
	addEventListener(playBtn);
	Botones.push_back(playBtn);
}
MainMenuState::~MainMenuState()
{
	for (Button* b:Botones) {
		delete b;
	}
	delete bg;

}
