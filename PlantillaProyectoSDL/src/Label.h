#pragma once
#include"GameObject.h"
#include "texture.h"
#include "vector2D.h"
class Label : public GameObject
{
public:
	Label();
	~Label();

private:
	Texture texture;
	Point2D<> position;
};

