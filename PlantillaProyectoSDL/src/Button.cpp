#include "Button.h"
Button::Button(Rectangle Pos, Texture* Texture,GameState*gamestate) :Label(Pos,Texture,gamestate){
}
Button:: ~Button() {

}
void Button::connect(Button::Callback) 
{

}
