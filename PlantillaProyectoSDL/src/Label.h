#pragma once
#include"GameObject.h"
#include "texture.h"
#include "rectangle.h"
class Label : public GameObject
{
public:
	Label(Rectangle Pos, Texture* Texture,GameState* gamestate);
	virtual ~Label();
	void render() const override; 
	bool update(float dt) override;
	Rectangle Getpos();

private:
	Texture* texture;
	Rectangle position;
};

