#include "Button.h"
Button::Button(Rectangle Pos, Texture* Texture,GameState*gamestate) :Label(Pos,Texture,gamestate)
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
	//Miramos si ha hecho click
	if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT) {
		callback();
	}
}
