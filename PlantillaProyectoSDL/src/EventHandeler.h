#pragma once
#include <SDL3_image/SDL_image.h>
class EventHandler
{
public:
	//Metodo que lleva los eventos
	virtual void handleEvent(const SDL_Event& event) = 0;

private:

};
