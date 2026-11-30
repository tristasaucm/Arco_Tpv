#pragma once
#include <SDL3_image/SDL_image.h>
class EventHandler
{
public:
	EventHandler();
	~EventHandler();
	virtual void handleEvent(const SDL_Event& event);

private:

};
