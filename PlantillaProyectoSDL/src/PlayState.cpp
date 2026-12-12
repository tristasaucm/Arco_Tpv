#include "PlayState.h"
#include "Bow.h"
#include "Label.h"
#include "Button.h"
#include "game.h"
#include "PauseState.h"
#include "EndState.h"
#include "Balloon.h"
#include "Butterfly.h"
#include "InfoBar.h"
#include "Arrow.h"
#include "Reward.h"
#include "GameError.h"
#include <random>
#include <iostream>
#include <fstream>


constexpr const char* LEVEL_ROOT = "../assets/levels/";
// --- Generacion aleatorios
random_device rd;
mt19937 gen(rd());

// Aqui se encuentran los valores entre los que se varia para el random de los globos
uniform_int_distribution<int> colorRd(0, 6);
uniform_int_distribution<int> PosRd(200, 700);
uniform_real_distribution<float> velRd(-4, -2);

static constexpr int WINDOW_WIDTH = 800;
static constexpr int WINDOW_HEIGHT = 600;
PlayState::PlayState(Game* game) {
	this->game = game;
	this->butterflies = 4;
	//ButterflyCreation();
	BalloonGeneration();
	//Creamos el arco
	Bow* thebow = new Bow(Rectangle(Point2D<>(0.0f, 250.0f), 70, 100), 3.5f, 10, game->getTextures(game->BOW), this);
	bow = thebow;
	addObject(thebow);
	addEventListener(thebow);
	this->level = 1;
	// Cargamos el nivel 1
	cargaNivel(level);

	InfoBar* infoBar = new InfoBar(this, thebow);
	//llama a la clase padre o hija
	addObject(infoBar);
}
PlayState::~PlayState() {
}
void PlayState::cargaNivel(int level)
{
	// Abre el archivo
	ifstream archivo(LEVEL_ROOT + to_string(level) + ".txt");
	if (!archivo.is_open()) throw FileNotFoundError(to_string(level));

	string clave;
	//Creamos el arco
	Bow* thebow = new Bow(Rectangle(Point2D<>(0.0f, 250.0f), 70, 100), 3.5f, 10, game->getTextures(game->BOW), this);
	bow = thebow;
	addObject(thebow);
	addEventListener(thebow);
	//Creamos la barra
	InfoBar* infoBar = new InfoBar(this, thebow);
	addObject(infoBar);
	int Numarrows = 0;
	// Lee el archivo ignorando la primera línea de texto y guardando los datos numéricos
	while (archivo >> clave) {
		if (clave == "bgcolor") {
			archivo >> bg_r >> bg_g >> bg_b;
		}
		else if (clave == "arrows") {
			archivo >> Numarrows;
		}
		else if (clave == "baldelay") {
			archivo >> baldelay;
		}
		else if (clave == "balpoints") {
			archivo >> balPoints;
		}
		else if (clave == "balspeed") {
			archivo >> balSpeed;
		}
		else if (clave == "butterflies") {
			archivo >> butterflies;
		}
		else if (clave == "goal") {
			archivo >> goal;
		}
	}
	archivo.close();// cerramos el archivo

	// TODO: Cambiamos el numero de flechas
	bow->setNumArrows(Numarrows);
	ButterflyCreation();
}
//Expandir los de Game state 
void PlayState::render() const{
	SDL_SetRenderDrawColor(game->getRenderer(), bg_r, bg_g, bg_b, 255);
	GameState::render();
}
bool PlayState::update(float dt) {
	bool  destroy =GameState::update(dt);
	if (pasaNivel) {
		clearLevel();
		rewardNextLevel();
		try {
			cargaNivel(level);
		}
		catch (const FileNotFoundError& e) {
			game->replaceState(new EndState(game, true,level - 1, points));
		}
		pasaNivel = false;
	}
	else {
		BalloonGeneration();
	}
	
	return destroy;
}
bool PlayState::checkCollision(Rectangle& rect) {
	bool collide = false;
	for (auto obj = sceneObjects.begin(); obj != sceneObjects.end();)
	{
		if ((*obj)->hit(rect))
		{
			collide = true;
		}	
			++obj;
	}
	return collide;
}
void PlayState::handleEvent(const SDL_Event& event) {
	GameState::handleEvent(event);
	if ((event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)) {
		game->pushState(new PauseState(game,this));
	}
}
void PlayState::removeSceneObject(std::list<SceneObject*>::iterator it) {
	sceneObjects.erase(it);
}
void PlayState::addObject(SceneObject* obj)
{
	GameState::addObject(obj); 
	sceneObjects.push_back(obj); 
	obj->setListIterator(std::prev(sceneObjects.end()));
}
void PlayState::ButterflyCreation() {


	for (int i = 0; i < butterflies; i++) {
		Rectangle posDim = Rectangle(Point2D<>(760.0f, 300.0f), 50, 50);
		Vector2D<> speed = Point2D<>(2.0f, -3.0f);
		Butterfly* butterfly = new Butterfly(posDim, speed, game->getTextures(game->BUTTERFLY), this);
		addObject(butterfly);
	}
}
void PlayState::BalloonGeneration()
{
	// Genera globos seguidos con delay cuando haya menos de 10
	if (numGlobosGenerados < 10 && SDL_GetTicks() - creacionGlobo > baldelay)
	{
		int col = colorRd(gen);
		float pos = (float)PosRd(gen);

		Rectangle posDim = Rectangle(Point2D<>(pos, 700.0f), 65.0f, 70.0f);
		Vector2D<> speed = Point2D<>(0.0f, balSpeed + velRd(gen));
		Balloon* bal = new Balloon(posDim, speed, col, game->getTextures(game->BALLOON), this);

		addObject(bal);
		creacionGlobo = (int)SDL_GetTicks();
		//guardamos el tiempo de creaccion del ultimo globo
		numGlobosGenerados++;
	}
}
int PlayState::random_rng(int menor, int mayor) {
	//Randzomiza el globo
	gen.seed(rd());
	std::uniform_int_distribution<int> dist(menor, mayor);
	random = dist(gen);
	return random;
}
void PlayState::reduceNumGlobos()
{
	numGlobosGenerados--;
}
int PlayState::getPoints() const
{
	return points;
}
int PlayState::getBalPoints() const {
	return balPoints;
}
void PlayState::Finpartida(bool perder) const
{
	game->pushState(new EndState(game,perder, points, level));
}
int PlayState::getLevel() const
{
	return level;
}
bool PlayState::nivelCompletado() const
{
	return pasaNivel;
}
void PlayState::reduceNumFlechas()
{
	numFlechasActivas--;
	if (bow->getNumArrows() <= 0 && numFlechasActivas <= 0) {
		Finpartida(true);
	}
}
void PlayState::rewardExtraArrows(int cant) {
	bow->AumentaNumArrows(cant);
}
void PlayState::rewardNextLevel() {
	level++;
}
void PlayState::AumentaNumFlechas()
{
	numFlechasActivas++;
}
void PlayState::reduceNumButterflys() {
	butterflies--;
	if (butterflies <= 0) {
		Finpartida(true);
	}
}
void PlayState::aumentaPuntuacion(int puntos)
{
	points += puntos;
	if (points >= goal && goal != 0) pasaNivel = true;
}
void PlayState::reducePuntuacion(int cant) {
	points -= cant;
	if (points < 0) points = 0;
}

void PlayState::openSavedGame(string name)
{
	ifstream archivo(name);

	if (!archivo.is_open()) throw FileNotFoundError(name);

	string etiqueta;

	int linea = 0;
	try {

		clearLevel(); // Limpia y elimina todos los objetos cargados
		points = 0;
		// Antes de nada, crear el arco y la barra de información
		//Crea el arco
		Point2D<> posArco(100.f, 300.f);
		Rectangle Arco(posArco, 64.f, 64.f);

		//Creamos el arco
		Bow* thebow = new Bow(Rectangle(Point2D<>(0.0f, 250.0f), 70, 100), 3.5f, 10, game->getTextures(game->BOW), this);
		bow = thebow;
		addObject(thebow);
		addEventListener(thebow);

		//Crea la infobar
		Hud = new InfoBar(this, bow);

		addObject(Hud);


		while (archivo >> etiqueta) {
			linea++;
			if (etiqueta == "Bow") {
				float x, y, speed;
				int flechas;
				bool armed;
				archivo >> x >> y >> speed >> flechas >> armed;
				if (bow != nullptr) {
					bow->setPos(Point2D<>{x, y});
					bow->setNumArrows(flechas);
					bow->setCharged(armed);
					bow->setSpeed(speed);
				}
			}
			else if (etiqueta == "Arrow") {
				float x, y, velX, velY;
				archivo >> x >> y >> velX >> velY;
				Vector2D<> speed(velX, velY);
				Rectangle pos(Point2D<>{x, y}, 64.f, 16.f);
				addObject(new Arrow (pos, speed, game->getTextures(Game::TextureName::ARROW), this));
				numFlechasActivas++;
			}
			else if (etiqueta == "Balloon") {
				float x, y, velY, velX;
				int color;
				archivo >> x >> y >> velX >> velY >> color;
				Vector2D<> speed(0.f, velY);
				Rectangle pos(Point2D<>{x, y}, 65, 70);
				addObject(new Balloon(pos, speed, color, game->getTextures(Game::TextureName::BALLOON), this));
				numGlobosGenerados++;
			}
			else if (etiqueta == "Butterfly") {
				float x, y, velX, velY;
				archivo >> x >> y >> velX >> velY;
				Vector2D<> speed(velX, velY);
				Rectangle pos(Point2D<>{x, y}, 50, 50);
				addObject(new Butterfly(pos, speed, game->getTextures(Game::TextureName::BUTTERFLY), this));
			}
			else if (etiqueta == "Reward") {
				float x, y, velX, velY;
				int type;
				archivo >> x >> y >> velX >> velY >> type;
				Vector2D<> speed(velX, velY);
				Rectangle pos(Point2D<>{x, y}, 32.f, 32.f);
				switch (type) {
					case 0: 
						addObject(new Reward(pos, speed, game->getTextures(Game::TextureName::REWARDS), Reward::Type::EXTRA_ARROWS, this));
						break;
					case 1:
						addObject(new Reward(pos, speed, game->getTextures(Game::TextureName::REWARDS), Reward::Type::LEVEL_UP, this));
						break;
				}
			}
			else if (etiqueta == "Puntuacion") archivo >> points;
			else if (etiqueta == "Meta") archivo >> goal;
			else if (etiqueta == "BGColor") archivo >> bg_r >> bg_g >> bg_b;
		}
	}
	catch (...) {

		throw new FileFortmarError(name, linea, "");
	}
}
void PlayState::saveGame(const string path) {

	ofstream archivo(path); 
	if (!archivo.is_open()) throw FileNotFoundError(path);

	for (SceneObject* obj: sceneObjects) {
		obj->save(archivo);
	}
	archivo << "Puntuacion " << points << endl;
	archivo << "Meta " << goal << endl;

	archivo << "BGColor " <<bg_r << " " << bg_g << " " << bg_b << endl;
}
void PlayState::clearLevel() {
	eventHandlers.clear();
	sceneObjects.clear();
	while (!gameObjects.empty()) {
		GameObject* obj = gameObjects.front();
		gameObjects.pop_front();
		delete obj;
	}
	bow = nullptr;
	Hud = nullptr;
	// Reiniciamos los valores.
	numGlobosGenerados = 0;
	numFlechasActivas = 0;
	points = 0;
}
