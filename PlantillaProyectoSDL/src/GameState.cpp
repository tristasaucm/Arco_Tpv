#include <iostream>
#include <fstream>
#include "GameState.h"
#include "game.h"

GameState::~GameState() 
{
	for (GameObject* b : gameObjects) {
		delete b;
	}
}
//Metodo Update del Game State
bool GameState::update(float dt) {
	for (auto it = gameObjects.begin(); it != gameObjects.end();)
	{
		if (!(*it)->update(dt))
		{
			delete* it;
			it = gameObjects.erase(it);
		}
		else
		{
			++it;
		}
	}
	return false;
	//True cuando se destruye el estado
}
//Metodo Render del Game State
void GameState::render() const {
	for (auto it = gameObjects.begin(); it != gameObjects.end(); ++it)
	{
		(*it)->render();
	}
}
void GameState::handleEvent(const SDL_Event& event) {
	//gestionamos el evento segun lo que sea problema lo destuimos dentro del boton y se rompe
	for (auto it = eventHandlers.begin(); it != eventHandlers.end(); ++it)
	{
		(*it)->handleEvent(event);
	}
}
void GameState::addEventListener(EventHandler* event) {
	eventHandlers.push_back(event);
}
void GameState::addObject(GameObject* object) {
	gameObjects.push_back(object);
}
Game* GameState::getGame() const{
	//TODO
	return game;
}

void GameState::guardaPartida(string name)
{
    try
    {
        ofstream file(name);

        file.exceptions(ios::failbit | ios::badbit);

        // Guardamos el nivel
        // file << nivel << '\n';

        // Guardamos el numero de flechas
        // file << arco.getArrows() << '\n';

        // Guardamos todos los objetos
        for (GameObject* obj : gameObjects)
        {
            // file << Tipo << Rectangulo << velocidad << '\n';
        }

        file.close();
    }
    catch (const ios_base::failure& e)
    {
        cerr << "Error al guardar la partida" << '\n';
    }
}
