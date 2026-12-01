#include "PauseState.h"

PauseState::PauseState(Game* game) {
	this->game = game;
	// Crear botones
}
PauseState::~PauseState() {
	for (Button* b : botones) {
		delete b;
	}
}
