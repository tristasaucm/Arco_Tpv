#pragma once
#include"GameObject.h"
#include "texture.h"
#include "Rectangle.h"
class Label : public GameObject
{
public:
	Label(Rectangle Pos, Texture* Texture) : position(Pos), texture(Texture) {};
	~Label();

private:
	Texture* texture;
	Rectangle position;
};

