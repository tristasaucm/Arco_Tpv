#include "SceneObject.h"
SceneObject::SceneObject(PlayState* playstate,GameState* game) :GameObject(game)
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
	return playState;
}
