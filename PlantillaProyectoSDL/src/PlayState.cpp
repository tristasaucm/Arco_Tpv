#include "PlayState.h"
#include "Bow.h"
#include "Label.h"
#include "Button.h"
#include "game.h"
#include "PauseState.h"
#include "Balloon.h"
#include "Butterfly.h"
#include <random>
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
	//Creamos el arco
	Bow* bow = new Bow(Rectangle(Point2D<>(0.0f, 250.0f), 70, 100), 10, game->getTextures(game->BOW), game, this);
	addObject(bow);
	addEventListener(bow);
	int col = colorRd(gen);
	float pos = (float)PosRd(gen);

	Rectangle posDim = Rectangle(Point2D<>(pos, 700.0f), 65.0f, 70.0f);
	Vector2D<> speed = Point2D<>(0.0f, 1.0f + velRd(gen));
	Balloon* bal = new Balloon(posDim, speed, col, game->getTextures(game->BALLOON), game,this);
	addObject(bal);
	posDim = Rectangle(Point2D<>(760.0f, 300.0f), 50, 50);
	speed = Point2D<>(2.0f, -3.0f);
	Butterfly* butterfly = new Butterfly(posDim, speed,game->getTextures(game->BUTTERFLY),game, this);
	addObject(butterfly);
}
PlayState::~PlayState() {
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
		game->pushState(new PauseState(game));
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
