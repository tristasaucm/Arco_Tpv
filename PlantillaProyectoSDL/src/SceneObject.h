#pragma once
#include "rectangle.h"
#include "GameObject.h"
#include "texture.h"
#include "PlayState.h"
class SceneObject : public GameObject
{
protected:
	PlayState* getState();
	void render() const override;
	bool update(float delta)override;
	
public:
	SceneObject(PlayState*);
	~SceneObject();
	virtual bool hit(const Rectangle&);
	PlayState* playState;
};
PlayState* SceneObject::getState() {
	return playState;
}
