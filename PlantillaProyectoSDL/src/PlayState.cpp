#include "PlayState.h"
#include "Bow.h"
#include "Label.h"
#include "game.h"
PlayState::PlayState(Game* game) {
	this->game = game;
	Label* bg = new Label(Rectangle(Point2D<>(0.0f, 0.0f), game->WINDOW_WIDTH, game->WINDOW_HEIGHT), game->getTextures(game->BALLOON), this);
	addObject(bg);
}
PlayState::~PlayState() {

}
void PlayState::checkCollision(Rectangle& rect) {
	for (auto obj = sceneObjects.begin(); obj != sceneObjects.end();)
	{
		if ((*obj)->hit(rect))
		{
			delete* obj;
			obj = sceneObjects.erase(obj);
		}
		else
		{
			++obj;
		}
	}
}
