#pragma once
#include "GameState.h"
class Label;
class Game;
class EndState : public GameState
{
public:
	EndState(Game*,bool);
	~EndState();
private:
	bool lose;
};
