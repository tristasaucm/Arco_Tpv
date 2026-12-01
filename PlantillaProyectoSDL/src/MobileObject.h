#pragma once
#include "SceneObject.h"
class MobileObject : public SceneObject
{
protected:
	Vector2D<> speed;
	Rectangle posAndDim;
	Texture* texture;


public:
	MobileObject(Vector2D<> speed,Rectangle posAndDim,Texture* texture, PlayState* PlayState);
	// Devuelve true si se sale de la pantalla
	bool update(float dt) override;
};
