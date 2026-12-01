#include "PlayState.h"
#include "Bow.h"
#include "Label.h"
#include "Button.h"
#include "game.h"
#include "PauseState.h"
static constexpr int WINDOW_WIDTH = 800;
static constexpr int WINDOW_HEIGHT = 600;
PlayState::PlayState(Game* game) {
	this->game = game;
	Label* bg = new Label(Rectangle(Point2D<>(0.0f, 0.0f), WINDOW_WIDTH,  WINDOW_HEIGHT), game->getTextures(game->BALLOON), this);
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
void PlayState::handleEvent(const SDL_Event& event) {
	GameState::handleEvent(event);
	if ((event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)) {
		game->pushState(new PauseState(game));
	}
}
