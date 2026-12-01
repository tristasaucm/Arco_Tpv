#include "game.h"
#include "MainMenuState.h"

using uint = unsigned int; // alias para el tipo unsigned int
constexpr uint WIN_WIDTH = 800;
constexpr uint WIN_HEIGHT = 600;

// Constantes
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 1.0";
constexpr const char* IMAGE_ROOT = "../assets/images/";
constexpr const char* LEVEL_ROOT = "../assets/levels/";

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
		throw "SDL_Init: "s + SDL_GetError();

	if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer))
		throw "window or renderer: "s + SDL_GetError();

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
	exit = false;
	delta = (float)SDL_GetTicks();
}
Game::~Game() 
{
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	//Liberamos la memoria que ocupan las texturas
	for (size_t i = 0; i < textures.size(); i++) {
		delete textures[i];
	}
}
Game* Game::getGame() {
	return this;
}
SDL_Window* Game::getWindow() {
	return window;
}
Texture* Game::getTextures(TextureName text) const 
{
	return textures[text];
}
void Game::run() 
{
	while (!exit && !GameStateMachine::empty())
	{
		// delta = Tiempo de ahora - Tiempo frame anterior
		delta = (float)SDL_GetTicks() - delta;
		handleEvent();
		update(delta);
		render();
		// Esperar = Tiempo que debe pasar - Tiempo que ha pasado
		SDL_Delay(FRAME_PERIOD - delta);
		delta = (float)SDL_GetTicks();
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
		if (event.type == SDL_EVENT_QUIT || (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)) 
			exit = true;
		else GameStateMachine::handleEvent(event);
	}
}
void Game::exitGame() {
	exit = true; 
	cout << "salir";
}
