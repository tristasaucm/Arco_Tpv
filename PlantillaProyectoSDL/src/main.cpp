//
// Tecnología de la Programación de Videojuegos 1
// Facultad de Informática UCM
//
// Plantilla de proyecto con SDL
//

#include "game.h"
#include <string>
//#include "GameError.h"
#include <exception>
using namespace std;
namespace {

	constexpr const char* ERROR_TITLE = "Error";

	void reportError(const char* message) {
		cerr << message << "\n";
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, ERROR_TITLE, message, nullptr);
	}
}
int main(int argc, char* argv[])
{
	try {
		Game().run();
	}
	//catch (const GameError& e) {
	//	reportError(e.what());
	//}
	catch (const exception& e) {
		reportError(e.what());
	}
	// TODO: manejar excepciones
	return 0;
}
