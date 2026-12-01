#include "PlayState.h"
#include "Bow.h"
#include "Label.h"
#include "Button.h"
#include "game.h"
#include "PauseState.h"
PlayState::PlayState(Game* game) {
	this->game = game;
	Label* bg = new Label(Rectangle(Point2D<>(0.0f, 0.0f), game->WINDOW_WIDTH, game->WINDOW_HEIGHT), game->getTextures(game->BALLOON), this);
	addObject(bg);
	Button* pauseBtn = new Button(Rectangle(Point2D<>(350.0f, 200.0f), 120, 100), game->getTextures(game->TEXTOVOLVERMENU), this);
	pauseBtn->connect([game]() {
		game->pushState(new PauseState(game));
		});
	addObject(pauseBtn);
	addEventListener(pauseBtn);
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
