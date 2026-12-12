#pragma once
#include <SDL3_image/SDL_image.h>
#include <array>
#include "SceneObject.h"
#include "gameStateMachine.h"
#include "texture.h"

class Game : private GameStateMachine
{
	
public:
	// Número de actualizaciones por segundo
	static constexpr int FRAME_RATE = 30;
	// Periodo entre actualizaciones en milisegundos
	static constexpr int FRAME_PERIOD = 1000 / FRAME_RATE;
	// Tamaño real de la ventana
	static constexpr int WINDOW_WIDTH = 800;
	static constexpr int WINDOW_HEIGHT = 600;
	

	enum TextureName
	{
		BOW = 0,
		ARROW,
		BALLOON,
		BUTTERFLY,
		ARROWSLEFT,
		DIGITS,
		REWARDS,
		MENUBACKGROUND,
		TEXTOCARGARPARTIDA,
		TEXTOGUARDARPARTIDA,
		TEXTONUEVAPARTIDA,
		TEXTOCONTINUAR,
		TEXTOSALIR,
		TEXTOPUNTUACION,
		TEXTONIVEL,
		TEXTOVOLVERMENU,
		NUM_TEXTURES
	};
	Game();
	~Game();
	Game* getGame();
	SDL_Window* getWindow();
	SDL_Renderer* getRenderer();
	Texture* getTextures(TextureName) const;
	void run();
	void render();
	bool update(float dt);
	void handleEvent();
	void exitGame();

	using GameStateMachine::pushState;
	using GameStateMachine::popState;
	using GameStateMachine::replaceState;
	
private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	std::array<Texture*, NUM_TEXTURES> textures;
	// Indica cuando se termino el juego
	bool exit; 
	// Diferencia de tiempo entre frames
	float delta;
};
