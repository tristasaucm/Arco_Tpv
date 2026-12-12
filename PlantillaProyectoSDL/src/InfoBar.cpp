#include"InfoBar.h"
#include "texture.h"
#include "Bow.h"
#include "game.h"
#include "PlayState.h"
using namespace std;

InfoBar::InfoBar(PlayState* gamestate, Bow* bow):GameObject(gamestate)
{
	//this->game = game;
	this->bow = bow;
	this->gamestate = gamestate;
	digitsTexture =	gameState->getGame()->getTextures(gameState->getGame()->DIGITS);
	lettersTexture = gameState->getGame()->getTextures(gameState->getGame()->REWARDS);
	arrow2Texture = gameState->getGame()->getTextures(gameState->getGame()->ARROWSLEFT);
	balloon = gameState->getGame()->getTextures(gameState->getGame()->BALLOON);
}
// Renderiza un entero en la parte superior de la pantalla centrado en la xpos
void InfoBar::RenderEnteros(int num, float xpos)const
{
	// === Render de puntuación ===

	// --- Calculamos el numero de cifras del numero
	int cantidadCifras = 1;

	// - Cada vez que se puede dividir entre diez significa que tiene una cifra mas
	for (int aux = num; aux >= 10; aux = aux / 10) cantidadCifras++;

	// --- Calculamos la posicion de la primera cifra para que el numero siempre este centrado
	float anchoTotal = cantidadCifras * 29.0f;
	float xPrimeraCifra = xpos - anchoTotal / 2.0f - 27.5f;

	int puntuacionAux = num;

	do // --- Colocamos todas las cifras empezando por la última usando do while para que minimo se pinte el primer 0
	{
		int cifra = puntuacionAux % 10;
		digitsTexture->renderFrame(SDL_FRect(xPrimeraCifra + cantidadCifras * 29.0f, 10.0f, 27.5f, 30.0f), 0, cifra);

		puntuacionAux = puntuacionAux / 10;
		cantidadCifras--;

	} while (cantidadCifras > 0);
}
// Renderiza el numero de flechas restantes
void InfoBar::RenderNumFlechas(float posX)const 
{
	float width = 45.0f;
	float height = 8.0f;
	float posPrimeraFlechaX = posX - (bow->getNumArrows() * (height + 10));
	double angle = 270.0;
	for (int i = 0; i < bow->getNumArrows(); i++)
	{
		SDL_FRect target = SDL_FRect(posPrimeraFlechaX + i * (height + 10), width - 15, width, height);
		arrow2Texture->renderFrame(target, 0, 0, angle, nullptr, SDL_FLIP_NONE);
	}
}
// Renderiza un indicador del nivel en el que estás jugando y la puntuación actual
void InfoBar::RenderPointsAndLevel(float xpos)const
{
	// --- Indicador del nivel
	lettersTexture->renderFrame(SDL_FRect(10.0f, 10, 40.0f, 30.0f), 0, frameLetras);
	RenderEnteros(gamestate->getLevel(), 70);
	
	// --- Globo indicador de puntos explotando
	
	// Calculamos el numero de cifras del numero
	int cantidadCifras = 1;
	for (int aux = gamestate->getPoints(); aux >= 10; aux = aux / 10) cantidadCifras++;

	// Calculamos la posicion del globo explotando
	float x = xpos - (cantidadCifras * 29.0f) / 2 - 50.0f;

	balloon->renderFrame(SDL_FRect(x, 5, 50.0f, 50.0f), 1, frameLetras);

	// --- Puntos
	RenderEnteros(gamestate->getPoints(), xpos);
}
void InfoBar::RenderPasoNivel()const
{
	float posX = gamestate->getGame()->WINDOW_WIDTH / 2;
	float posY = gamestate->getGame()->WINDOW_HEIGHT / 2 - 30;

	// === S E T   L E B E L === (No hay V)
	lettersTexture->renderFrame(SDL_FRect(posX - 345, posY, 72, 56), 3, frameLetras);
	lettersTexture->renderFrame(SDL_FRect(posX - 265, posY, 72, 56), 1, frameLetras);
	lettersTexture->renderFrame(SDL_FRect(posX - 185, posY, 72, 56), 8, frameLetras);
	lettersTexture->renderFrame(SDL_FRect(posX - 40, posY, 72, 56), 0, frameLetras);
	lettersTexture->renderFrame(SDL_FRect(posX + 40, posY, 72, 56), 1, frameLetras);
	lettersTexture->renderFrame(SDL_FRect(posX + 120, posY, 72, 56), 7, frameLetras);
	lettersTexture->renderFrame(SDL_FRect(posX + 200, posY, 72, 56), 1, frameLetras);
	lettersTexture->renderFrame(SDL_FRect(posX + 280, posY, 72, 56), 0, frameLetras);
}
void InfoBar::render() const 
{
	// --- Render de puntuación
	RenderPointsAndLevel(gamestate->getGame()->WINDOW_WIDTH / 2);
	// --- Render de Numero de Flechas
	RenderNumFlechas(gameState->getGame()->WINDOW_WIDTH - 30.0f);
	// --- Render paso de nivel
	if (gamestate->nivelCompletado()) RenderPasoNivel();
}

bool InfoBar::update(float dt) 
{
	// Actualizamos el frame de la animacion del globo indicador de puntos explotando
	if (SDL_GetTicks() > frameAnterior + 150)
	{
		frameAnterior = (float) SDL_GetTicks();
		frameLetras++;
	}
	// Volver al primer frame de la animación
	if (frameLetras > lettersTexture->getNumColumns() - 1) frameLetras = 0;
	return true;
}
