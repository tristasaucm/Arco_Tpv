#pragma once
#include <SDL3_image/SDL_image.h>
#include "SceneObject.h"
#include "gameStateMachine.h"
#include "texture.h"
#include <array>
class Game : private GameStateMachine
{
	
public:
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
