#pragma once
#include "rectangle.h"
#include "GameObject.h"
#include "texture.h"
#include <list>
#include <fstream>
class PlayState;
class SceneObject : public GameObject
{
protected:
	PlayState* getState();
	std::list<SceneObject*>::iterator itScene;
	void render() const override;
	bool update(float delta)override;
	PlayState* playState;
public:
	SceneObject(PlayState*);
	~SceneObject();
	void setListIterator(std::list<SceneObject*>::iterator it);
	virtual bool hit(const Rectangle&);
	virtual void save(std::ostream& os) const = 0;
};

