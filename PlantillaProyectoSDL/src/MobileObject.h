#pragma once
#include "SceneObject.h"
class MobileObject : public SceneObject
{
protected:
	Vector2D<> speed;
	Rectangle posAndDim;
	Texture* texture;


public:
	static constexpr int WINDOW_WIDTH = 800;
	static constexpr int WINDOW_HEIGHT = 600;
	MobileObject(Vector2D<> speed,Rectangle posAndDim,Texture* texture, PlayState* PlayState);
	// Devuelve true si se sale de la pantalla
	bool update(float dt) override;
};
