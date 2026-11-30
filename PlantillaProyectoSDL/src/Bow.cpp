#include "Bow.h"
Bow::Bow(Rectangle posDim, int numArrows, Texture* texture, Game* game, PlayState* playstate,GameState* gameState) :SceneObject(playState, gameState) {
	this->game = game;
	this->numArrows = numArrows;
	this->texture = texture;
	this->posDim = posDim;

}
Bow::~Bow() {

}
void Bow::render() const
{
	//Render
	texture->renderFrame(posDim.to_sdl(), 0, 0);
}

bool Bow::update(float dt) 
{
	return false;
}

