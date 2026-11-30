#pragma once
#include <SDL3_image/SDL_image.h>
#include "SceneObject.h"
#include "gameStateMachine.h"
#include "texture.h"
class Game : private GameStateMachine
{
public:
	Game();
	~Game();
	Texture getTextures(TextureName) const;
	void run();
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
private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	list<SceneObject*> sceneObjets;
	std::array<Texture*, NUM_TEXTURES> textures;
};
