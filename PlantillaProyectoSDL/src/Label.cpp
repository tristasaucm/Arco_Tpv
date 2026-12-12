#include "Label.h"
Label::Label(Rectangle Pos, Texture* Texture,GameState* gamestate):GameObject(gameState) {
	this->position = Pos;
	this->texture = Texture;
	this->color = SDL_Color(255, 255, 255);
}
Label::~Label() {

}
bool Label::update(float dt) {
	return true;
}
void Label::render() const
{
	texture->render(position.to_sdl(), color);
}
Rectangle Label::Getpos() const{
	return position;
}
void Label::changeColor(int red, int green, int blue) {
	color.r = red;
	color.g = green;
	color.b = blue;
}
