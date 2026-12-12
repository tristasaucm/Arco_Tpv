#pragma once
#include "GameState.h"
#include "rectangle.h"
#include <string>
#include  <random>
class Bow;
class SceneObject;
//class Bow;

class PlayState : public GameState
{
public:

	PlayState(Game* game);
	~PlayState();
	void cargaNivel(int);
	bool checkCollision( const Rectangle&);
	using GameState::addObject;
	int random_rng(int menor, int mayor);
	void addObject(SceneObject* obj);
	void render() const override;
	bool update(float dt) override;
	void handleEvent(const SDL_Event& event) override;
	void removeSceneObject(std::list<SceneObject*>::iterator);
	void reduceNumGlobos();
	void clearLevel();
	int getPoints() const;
	int getBalPoints() const;
	void Finpartida (bool) const;
	// Devuelve el nivel actual
	int getLevel() const;
	// Devuelve si has pasado de nivel
	bool nivelCompletado() const;
	void reduceNumFlechas();
	void AumentaNumFlechas();
	// Reduce la cantidad de mariposas para luego poder ser comprobada en la condicion de derrota
	void reduceNumButterflys();
	void aumentaPuntuacion(int);
	void reducePuntuacion(int);
	void rewardExtraArrows(int);
	void rewardNextLevel();
	void openSavedGame(std::string);
	void saveGame(const std::string n);
private:
	//LLeva el numero de mariposas
	int butterflies = 0;
	// Momento en el que se ha creado el globo anterior
	int creacionGlobo = 0;
	// Tiempo en ms entre la generación de un globo y el otro
	int baldelay = 0;
	// Velocidad base de los globos
	float balSpeed = 0;
	// Puntos que da cada globo
	int balPoints = 0;
	//Numero de globos que se han generado
	int numGlobosGenerados = 0;
	// Puntuación del nivel (Se reinicia al cambiar de nivel)
	int points = 0;
	// Meta de puntos
	int goal = 0;
	// Nivel actual
	int level = 0;
	// Colores del fondo
	int bg_r = 0, bg_g = 0, bg_b = 0;
	// Indica si has pasado de nivel
	bool pasaNivel = false;
	//
	int numFlechasActivas = 0;
	Bow* bow;
	GameObject* Hud;
	std::random_device rd;
	std::mt19937_64 gen;
	int random;
	void BalloonGeneration();
	void ButterflyCreation();
protected:

	//Bow* bow;
	std::list<SceneObject*>::iterator itScene;
	std::list<SceneObject*> sceneObjects;
};
