#include "Label.h"
Label::Label(Rectangle Pos, Texture* Texture,GameState* gamestate):GameObject(gameState) {
	this->position = Pos;
	this->texture = Texture;

}
Label::~Label() {

}
bool Label::update(float dt) {
	return false;
}
void Label::render() const
{
	texture->renderFrame(position.to_sdl(), 0, 0);
}
Rectangle Label::Getpos() {
	return position;
}
