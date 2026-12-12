#include "MainMenuState.h"
#include "game.h"
#include "GameState.h"
#include "PlayState.h"
using namespace std;

MainMenuState::MainMenuState(Game* game)
{
	this->game = game;
	fileDialog = new FileDialog(this, "../assets/");
	fileDialog->addFilter("Partidas guardadas", "txt");
	addObject(fileDialog);
	// Crear los botones
	Label* bg = new Label(Rectangle(Point2D<>(0.0f, 0.0f), WINDOW_WIDTH, WINDOW_HEIGHT), game->getTextures(game->MENUBACKGROUND), this);
	addObject(bg);
	Button* exitBtn = new Button(Rectangle(Point2D<>(400.0f, 450.0f), 100, 60), game->getTextures(game->TEXTOSALIR),this );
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
	Button* cargarBtn = new Button(Rectangle(Point2D<>(400.0f, 350.0f), 260, 60), game->getTextures(game->TEXTOCARGARPARTIDA), this);
	cargarBtn->connect([this,game]() {
		fileDialog->openFile([game](std::string path) {
			PlayState* loadedGame = new PlayState(game);
			loadedGame->openSavedGame(path);
			game->replaceState(loadedGame);
			});
		});
	addObject(cargarBtn);
	addEventListener(cargarBtn);
}
MainMenuState::~MainMenuState()
{
}
