#include "EndState.h"
#include "game.h"
#include "Button.h"
#include "PlayState.h"
EndState::EndState(Game* game, bool lose, int points, int level){
	this->game = game;
	this->lose = lose;
	this->level = level;
	this->points = points;
	//Escribimos el nivel
	Label* Puntuacion = new Label(Rectangle(Point2D<>(300.0f, 80.0f), 200, 60), game->getTextures(game->TEXTOPUNTUACION), this);
	Puntuacion->changeColor(0, 0, 0);
	addObject(Puntuacion);
	Label* Nivel = new Label(Rectangle(Point2D<>(350.0f, 150.0f), 100, 60), game->getTextures(game->TEXTONIVEL), this);
	Nivel->changeColor(0, 0, 0);
	addObject(Nivel);
	Button* exitBtn = new Button(Rectangle(Point2D<>(400.0f, 400.0f), 100, 60), game->getTextures(game->TEXTOSALIR), this);
	exitBtn->connect([game]() {
		game->exitGame();
		});
	addObject(exitBtn);
	addEventListener(exitBtn);
	Button* playBtn = new Button(Rectangle(Point2D<>(400.0f, 300.0f), 240, 60), game->getTextures(game->TEXTONUEVAPARTIDA), this);
	playBtn->connect([game]() {
		game->pushState(new PlayState(game));
		});
	addObject(playBtn);
	addEventListener(playBtn);
}
EndState::~EndState() {

}
void EndState::render()const {
	GameState::render();
	renderEnteros(points, 480, 85);
	renderEnteros(level, 430, 155);
}
// Renderiza un entero en la parte superior de la pantalla centrado en la xpos
void EndState::renderEnteros(int num, float xpos, float ypos)const
{
	// --- Calculamos el numero de digitos del numero
	int nDigitos = 1;
	for (int aux = num; aux >= 10; aux /= 10) nDigitos++;// Si se puede dividir entre diez tiene una cifra mas

	// --- Posicion primera cifra (primera cifra en xpos)
	float xPrimeraCifra = xpos;

	int aux = num;
	do // --- Coloca los digitos empezando por el último 
	{
		int cifra = aux % 10;
		EndState::getGame()->getTextures(game->DIGITS)->renderFrame(SDL_FRect(xPrimeraCifra + nDigitos * 29.0f, ypos, 27.5f, 40.0f), 0, cifra);

		aux /= 10;
		nDigitos--;
	} while (nDigitos > 0);// do while para que minimo se pinte el primer 0
}
