#pragma once
#include "rectangle.h"
#include "GameObject.h"
#include "texture.h"
#include <list>
using namespace std;
class PlayState;
class SceneObject : public GameObject
{
protected:
	PlayState* getState();
	list<SceneObject*>::iterator itScene;
	void render() const override;
	bool update(float delta)override;
	PlayState* playState;
public:
	SceneObject(PlayState*);
	~SceneObject();
	void setListIterator(list<SceneObject*>::iterator it);
	virtual bool hit(const Rectangle&);
	
};

