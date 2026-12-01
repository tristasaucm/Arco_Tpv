#include "MainMenuState.h"
#include "game.h"
using namespace std;

MainMenuState::MainMenuState(Game* game) 
{
	this->game = game;
	// Crear los botones
}
MainMenuState::~MainMenuState()
{
	for (Button* b:Botones) {
		delete b;
	}
}
void MainMenuState::render() const
{
	game->getTextures(game->MENUBACKGROUND)->render();
}
bool MainMenuState::update(float dt) 
{
	return false;
}
void MainMenuState::handleEvent(const SDL_Event& event) 
{

}
