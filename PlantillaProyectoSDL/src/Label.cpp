#include "Label.h"
Label::Label(Rectangle Pos, Texture* Texture,GameState* gamestate):GameObject(gameState) {
	this->position = Pos;
	this->texture = Texture;

}
Label::~Label() {

}
