#include "Reward.h"
#include "game.h"
#include "PlayState.h"
using namespace std;
Reward::Reward(Rectangle posAndDim, Vector2D<> speed,Texture* texture,Type tipo, PlayState* playState): MobileObject(speed, posAndDim, texture, playState)
{
	this->tipo = tipo;
	this->destroy = false;
}
void Reward::render() const {
	if (tipo == LEVEL_UP) {
		texture->renderFrame(posAndDim.to_sdl(), 0, 0);
	}
	else {
		texture->renderFrame(posAndDim.to_sdl(), 1, 0);
	}
	
}
bool Reward::update(float dt) {
	if (destroy) {
		getState()->removeSceneObject(itScene);
		return true;
	}
	bool ret = MobileObject::update(dt);
	return ret;
}
bool Reward::hit(const Rectangle& obj) {
	bool intersect = posAndDim.hasIntersection(obj);
	if (intersect) {
		switch (tipo) {
		case EXTRA_ARROWS:getState()->rewardExtraArrows(3); break;
		case LEVEL_UP:getState()->rewardNextLevel(); break;
		}
		destroy = true;
	}
	return intersect;
}

void Reward::save(ostream& archivo) const {
	archivo << "Reward ";
	archivo << posAndDim.getTopLeftCorner().getX() << " " << posAndDim.getTopLeftCorner().getY() << " ";
	archivo << speed.getX() << " " << speed.getY() << " ";
	if (tipo == Reward::EXTRA_ARROWS) {
		archivo << 0 << endl;
	}
	else {
		archivo << 1 << endl;
	}
}
