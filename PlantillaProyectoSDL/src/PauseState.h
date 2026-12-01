#pragma once
#include "GameState.h"
#include "Button.h"

class PauseState : public GameState
{
public:
	PauseState(Game* game);
	~PauseState();

private:
	list<Button*> botones;
};
