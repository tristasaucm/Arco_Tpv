#include "PlayState.h"
#include "Bow.h"
void PlayState::checkCollision(Rectangle& rect) {
	for (auto obj = sceneObjects.begin(); obj != sceneObjects.end();)
	{
		if ((*obj)->hit(rect))
		{
			delete* obj;
			obj = sceneObjects.erase(obj);
		}
		else
		{
			++obj;
		}
	}
}
