#pragma once
#include "rectangle.h"
#include "GameObject.h"
#include "texture.h"
class PlayState;
class SceneObject : public GameObject
{
protected:
	PlayState* getState();
	void render() const override;
	bool update(float delta)override;
	PlayState* playState;
public:
	SceneObject(PlayState*,GameState*);
	~SceneObject();
	virtual bool hit(const Rectangle&);
	
};

