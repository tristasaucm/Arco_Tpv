#include "SceneObject.h"
#include "PlayState.h"
SceneObject::SceneObject(PlayState* playstate) :GameObject(playstate)
{
	
	this->playState = playstate;
}
SceneObject::~SceneObject() {

}
void SceneObject::render() const {

}
bool SceneObject::update(float delta) 
{
	return false;
}
bool SceneObject::hit(const Rectangle& Rect) {

	return false;
}
PlayState* SceneObject::getState() {
	return static_cast<PlayState*>(gameState);
}
void SceneObject::setListIterator(std::list<SceneObject*>::iterator it) {
	itScene = it;
}
