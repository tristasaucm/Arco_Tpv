#pragma once
#include "SceneObject.h"
#include "EventHandeler.h"
class Bow : public SceneObject , public EventHandler
{
public:
	Bow(Rectangle, float, int, Texture*, PlayState*);
	~Bow();
	void render() const override;
	bool update(float dt) override;
	void handleEvent(const SDL_Event& event) override;
	int getNumArrows() const;
	void AumentaNumArrows(int cant);
	// Cambia el numero de flechas
	void setNumArrows(int);
	void setCharged(bool);
	void setPos(Point2D<> punto);
	void setSpeed(float);
	void save(std::ostream& os) const override;
private:
	PlayState* state;
	Rectangle posDim;
	Texture* texture;
	Vector2D<> moveDir;
	float speed;
	int numArrows;
	bool charged = false;
	bool mouseMoved = false;
	// Momento en el que se ha cargado la flecha
	float cargaArco = 0;
	float mouseY = 0;
	// Devuelve la posicion del centro del arco en el eje y
	float getYPos() const;
	// Devuelve si el arco esta cargado o no
	bool isCharged() const;
	// Devuelve el multiplicador de velocidad de la flecha
	float getArrowSpeedM() const;
};
