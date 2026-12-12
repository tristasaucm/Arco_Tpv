#include "Butterfly.h"
#include "game.h"
#include "PlayState.h"
using namespace std;

static constexpr int WINDOW_WIDTH = 800;
static constexpr int WINDOW_HEIGHT = 600;
Butterfly::Butterfly(Rectangle posAndDim, Vector2D<> speed, Texture* texture,PlayState* playState):MobileObject(speed,posAndDim,texture,playState)
{
	this->texture = texture;
	this->posAndDim = posAndDim;
	this->speed = speed;
	//this->game = game;
}
bool Butterfly::update(float dt)
{
	if (dead)
	{
		getState()->removeSceneObject(itScene); 
		getState()->reduceNumButterflys();
		return false; 
	}
	posAndDim.move(speed);
	// Si se sale de la pantalla
	bool saleDrch = posAndDim.getTopLeftCorner().getX() > WINDOW_WIDTH - posAndDim.getWidth();
	bool saleIzq = posAndDim.getTopLeftCorner().getX() < 0;
	bool saleAbajo = posAndDim.getTopLeftCorner().getY() > WINDOW_HEIGHT - posAndDim.getHeight();
	bool saleArriba = posAndDim.getTopLeftCorner().getY() < 0;
	//Cambiamos la velocidad si se sale de la pantalla
	if (saleDrch && speed.getX() > 0) {
		animation = 2;
		frameAnimation = 0;
		speed = Point2D<>(-getState()->random_rng(2,4), getState()->random_rng(-4, 4));
	}
	else if (saleIzq && speed.getX() < 0) {
		animation = 3;
		frameAnimation = 0;
		speed = Point2D<>(getState()->random_rng(2, 4), getState()->random_rng(-4, 4));
	}
	if (saleArriba && speed.getY() < 0) {
		float newSpeedX = getState()->random_rng(-4, 4);
		if (speed.getX() < 0 && newSpeedX > 0) {
			animation = 3;
			frameAnimation = 0;
		}
		else if (speed.getX() > 0 && newSpeedX < 0) {
			animation = 2;
			frameAnimation = 0;
		}
		speed = Point2D<>(newSpeedX, getState()->random_rng(2, 4));
	}
	else if (saleAbajo && speed.getY() > 0) {
		float newSpeedX = getState()->random_rng(-4, 4);
		if (speed.getX() < 0 && newSpeedX > 0) {
			animation = 3;
			frameAnimation = 0;
		}
		else if (speed.getX() > 0 && newSpeedX < 0) {
			animation = 2;
			frameAnimation = 0;
		}
		speed = Point2D<>(newSpeedX, -getState()->random_rng(2, 4));
	}
	// Animacion
	if (animation != 2 && animation != 3) {
		if (speed.getX() > 0) animation = 1;
		else animation = 0;
	}
	if (frameAnimation < texture->getNumColumns() - 1) frameAnimation++;
	else {
		if (animation == 2) animation = 0;
		else if (animation = 3) animation = 1;
		frameAnimation = 0;
	}
	return true;
}
void Butterfly::render() const
{
	texture->renderFrame(posAndDim.to_sdl(), animation, frameAnimation);
}
bool Butterfly::hit(const Rectangle& obj) {
	bool hit = posAndDim.hasIntersection(obj);
	if (hit && !dead) {
		dead = true;
		getState()->reducePuntuacion(10);
		//game->reduceNumButterflys();
		return true;
	}
	return hit;
}

void Butterfly::save(ostream& archivo) const 
{
	archivo << "Butterfly ";
	archivo << posAndDim.getTopLeftCorner().getX() << " " << posAndDim.getTopLeftCorner().getY() << " ";
	archivo << speed.getX() << " " << speed.getY() << endl;
}
