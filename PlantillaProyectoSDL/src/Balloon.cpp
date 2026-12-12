#include "Balloon.h"
#include "game.h"
#include "PlayState.h"
#include "Reward.h"
#include "rectangle.h"
#include "vector2D.h"
using namespace std;

Balloon::Balloon(Rectangle posAndDim, Vector2D<> speed, int color, Texture* texture,PlayState* playState) : color(color),MobileObject(speed, posAndDim, texture, playState)
{
	this->texture = texture;
	this->posAndDim = posAndDim;
	this->speed = speed;
	this->color = color;
}

void Balloon::avanzaFrame()
{
	frame++;
}
void Balloon::render() const
{
	// Si aún no ha sido explotado
	if (!animacion)
	{
		texture->renderFrame(posAndDim.to_sdl(), color, 0);
	}
	// Animación de explosión
	else
	{
		texture->renderFrame(posAndDim.to_sdl(), color, frame);
	}
}

// Devuelve true si se sale de la pantalla
bool Balloon::update(float dt)
{
	bool ret = MobileObject::update(dt);
	if (ret) getState()->reduceNumGlobos();
	if (animacion && (SDL_GetTicks() - frameAnterior) > 100)
	{
		if (speed.getY() < 0) speed = speed * -1;
		frame++;
		frameAnterior = (float)SDL_GetTicks();
	}
	if (frame > texture->getNumColumns())
	{
		getState()->random_rng(1, 10);
		if (getState()->random_rng(1, 11) < 3) {
			Reward* reward;
			if (getState()->random_rng(1, 3)==1) {
				 reward = new Reward(Rectangle(Point2D<>(posAndDim.getTopLeftCorner().getX(), posAndDim.getTopLeftCorner().getY() + posAndDim.getHeight() / 2), 40, 20), Vector2D<float>(0.0f, 3), gameState->getGame()->getTextures(gameState->getGame()->REWARDS), Reward::EXTRA_ARROWS, playState);
			}
			else {
				 reward = new Reward(Rectangle(Point2D<>(posAndDim.getTopLeftCorner().getX(), posAndDim.getTopLeftCorner().getY() + posAndDim.getHeight() / 2), 40, 20), Vector2D<float>(0.0f, 3), gameState->getGame()->getTextures(gameState->getGame()->REWARDS), Reward::LEVEL_UP, playState);
			}
			getState()->addObject(reward);
		}
		getState()->reduceNumGlobos();
		getState()->removeSceneObject(itScene);
		return false;
	}

	return ret;
}
bool Balloon::hit(const Rectangle& obj)
{
	if (!animacion)
	{
		animacion = posAndDim.hasIntersection(obj);
		if (animacion) {
			getState()->aumentaPuntuacion(getState()->getBalPoints());
			return true;
		}
	}
	return false;
}

void Balloon::save(ostream& archivo) const 
{
	archivo << "Balloon ";
	archivo << posAndDim.getTopLeftCorner().getX() << " " << posAndDim.getTopLeftCorner().getY() << " ";
	archivo << speed.getX() << " " << speed.getY() << " " << color << endl;
}
