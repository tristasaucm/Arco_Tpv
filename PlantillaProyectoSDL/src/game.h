#pragma once
#include <SDL3_image/SDL_image.h>
#include "SceneObject.h"
#include "gameStateMachine.h"
#include "texture.h"
#include <array>
class Game : private GameStateMachine
{
	
public:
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
		NUM_TEXTURES
	};
	Game();
	~Game();
	Game* getGame();
	SDL_Window* getWindow();
	Texture* getTextures(TextureName) const;
	void run();
	virtual void render();
	virtual bool update(float dt);
	
private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	list<SceneObject*> sceneObjets;
	std::array<Texture*, NUM_TEXTURES> textures;
};
