#pragma once
#include "gameState.h"
#include "Button.h"
class Game;
class MainMenuState : public GameState
{
public:
	MainMenuState(Game*);
	~MainMenuState();
	void render() const override;
	bool update(float dt) override;
	void handleEvent(const SDL_Event& event) override;

private:
	list<Button*> Botones;
};
