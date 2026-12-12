#include "game.h"
#include "MainMenuState.h"
#include "GameError.h"

using uint = unsigned int; // alias para el tipo unsigned int
constexpr uint WIN_WIDTH = 800;
constexpr uint WIN_HEIGHT = 600;

// Constantes
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 1.0";
constexpr const char* IMAGE_ROOT = "../assets/images/";

// Estructura para especificar las texturas que hay que
// cargar y el tamaño de su matriz de frames
struct TextureSpec
{
	const char* name;
	int nrows = 1;
	int ncols = 1;
};

constexpr array<TextureSpec, Game::NUM_TEXTURES> textureList{
	TextureSpec{"bow.png", 1, 2},
	{"arrow.png"},
	{"balloons.png", 7, 6},
	{"butterfly.png", 4, 10},
	{"arrow2.png"},
	{"digits.png", 1, 10},
	{"rewards.png", 10, 8},
	{"menuBackground.png"},
	{"cargarPartida.png"},
	{"guardarPartida.png"},
	{"nuevaPartida.png"},
	{"continuar.png"},
	{"salir.png"},
	{"puntuacion.png"},
	{"nivel.png"},
	{"volverAlMenu.png"}
};

Game::Game() 
{
	// Carga SDL y crea la ventana con su renderizador
	if (!SDL_Init(SDL_INIT_VIDEO))
		throw SDLError("SDL_Init: "s + SDL_GetError());

	if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer))
		throw SDLError("window or renderer: "s + SDL_GetError());

	// Carga las texturas al inicio
	try {
		textures.fill(nullptr);
		string imgRoot = IMAGE_ROOT;

		for (size_t i = 0; i < textures.size(); i++) {
			auto [name, nrows, ncols] = textureList[i];
			textures[i] = new Texture(renderer, (imgRoot + name).c_str(), nrows, ncols);
		}
	}
	catch (...) {
		// Liberar la memoria reservada
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		for (size_t i = 0; i < textures.size(); i++) {
			delete textures[i];
		}

		throw; // relanza la excepción
	}
	exit = false;
	pushState(new MainMenuState(this));
}
Game::~Game() 
{
	//Liberamos la memoria que ocupan las texturas
	for (size_t i = 0; i < textures.size(); i++) {
		delete textures[i];
	}
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
}
Game* Game::getGame() {
	return this;
}
SDL_Window* Game::getWindow() {
	return window;
}
SDL_Renderer* Game::getRenderer() {
	return renderer;
}
Texture* Game::getTextures(TextureName text) const 
{
	return textures[text];
}
void Game::run() 
{
	Uint32 lastTime = SDL_GetTicks();
	while (!exit && !GameStateMachine::empty())
	{
		Uint32 currentTime = SDL_GetTicks();
		// delta = Tiempo de ahora - Tiempo frame anterior
		float dt = (currentTime - lastTime) / 1000.0f;
		lastTime = currentTime;

		handleEvent();
		update(dt);
		render();

		Uint32 frameTime = SDL_GetTicks() - currentTime;
		// Esperar = Tiempo que debe pasar - Tiempo que ha pasado
		if (frameTime < FRAME_PERIOD) SDL_Delay(FRAME_PERIOD - frameTime);
	}
}
//Expandir los de Game state 
void Game::render() {
	SDL_RenderClear(renderer);
	GameStateMachine::render();
	SDL_RenderPresent(renderer);
}
bool Game::update(float dt)
{
	GameStateMachine::update(dt);
	return false;
}
void Game::handleEvent() 
{
	SDL_Event event;
	// Only quit is handled directly, everything else is delegated
	if (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT ) {
			exit = true;
		}	
		else GameStateMachine::handleEvent(event);
	}
}
void Game::exitGame() {
	exit = true; 
	cout << "salir";
}
