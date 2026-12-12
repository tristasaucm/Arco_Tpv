#pragma once
#include "GameState.h"
class Label;
class Game;
class EndState : public GameState
{
public:
	EndState(Game*,bool, int, int);
	~EndState();
	void render() const;
private:
	void renderEnteros(int, float, float)const;
	bool lose;
	int level;
	int points;
};
