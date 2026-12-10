#pragma once
#include "MobileObject.h"
class Reward : public MobileObject
{
public:
	enum Type
	{
		LEVEL_UP,
		EXTRA_ARROWS
	};
	Reward(Rectangle, Vector2D<>, Texture*,Type, Game*, PlayState*);
	void render() const override;
	// Devuelve true si se sale de la pantalla
	bool update(float dt) override;
	bool hit(const Rectangle&) override;

private:
	Type tipo;
	bool destroy;
};
