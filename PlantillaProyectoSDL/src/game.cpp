#include "game.h"
Game::Game() {

}
Game::~Game() {

}
Game* Game::getGame() {
	return this;
}
SDL_Window* Game::getWindow() {
	return window;
}
Texture* Game::getTextures(TextureName text) const 
{

	return textures[text];
}
void Game::run() 
{

}
//Expandir los de Game state 
void Game::render() {

}
bool Game::update(float dt) {
	return false;
}
