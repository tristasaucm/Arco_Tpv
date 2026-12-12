#pragma once
#include "GameState.h"
#include "Button.h"
#include "fileDialog.h"
class PlayState;
class PauseState : public GameState
{
public:
	PauseState(Game*, PlayState*);
	~PauseState();
private:
	PlayState* playState;
	FileDialog* fileDialog;
};
