#include "Button.h"
Button::Button(Rectangle Pos, Texture* Texture,GameState*gamestate) :Label(Rectangle(Point2D<>(Pos.getTopLeftCorner().getX() - (Pos.getWidth() / 2), Pos.getTopLeftCorner().getY() - (Pos.getHeight() / 2)), Pos.getWidth(), Pos.getHeight()),Texture,gamestate)
{
	
}
Button:: ~Button() {

}
void Button::connect(Button::Callback cb) 
{
	callback = cb;
}
void Button::handleEvent(const SDL_Event& event)
{
    SDL_FPoint mousePos = { 0, 0 };
	SDL_GetMouseState(&mousePos.x, &mousePos.y);
	SDL_FRect ButtonRect = Getpos().to_sdl();
	// Comprobamos si el raton esta encima del boton
	bool MouseOverButton = SDL_PointInRectFloat(&mousePos, &ButtonRect);
	// Cambiamos al color resaltado
	if (MouseOverButton && !ButtonHighlated)
	{
		// Verde
		changeColor(0, 200, 0);
		ButtonHighlated = true;
	}
	// Cambiamos al color normal
	else if (!MouseOverButton && ButtonHighlated)
	{
		// Blanco
		changeColor(255, 255, 255);
		ButtonHighlated = false;
	}
	//Miramos si ha hecho click
	if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT && MouseOverButton)
	{
		callback();
	}

}
