#pragma once
#include"GameObject.h"
#include "texture.h"
#include "Rectangle.h"
class Label : public GameObject
{
public:
	Label(Rectangle Pos, Texture* Texture,GameState* gamestate);
	virtual ~Label();

private:
	Texture* texture;
	Rectangle position;
};

