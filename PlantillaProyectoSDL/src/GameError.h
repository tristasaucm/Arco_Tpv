#pragma once
#include <stdexcept>
#include <SDL3/SDL.h>
#include <string>
using namespace std;

class GameError : public logic_error
{
public:
	//Logica de errores
	using std::logic_error::logic_error;

};
class SDLError : public GameError
{
public:
	SDLError(const string& context) : GameError("Error de la SDL"+context +": "+ SDL_GetError()){}

};
class FileNotFoundError : public GameError 
{
public:
	FileNotFoundError(const string& filename) :GameError("Error archivo " + filename + " no encontrado") {
	}

};
class FileFortmarError : public GameError {
private:
	static string MakeMessage(const string& filename, int line, const string message) {
		return "Error de formato en archivo " + filename + "en la linea " + to_string(line) + message;
	}
public:
	FileFortmarError(const string& filename, int line, const string message) : GameError(MakeMessage(filename, line, message)) {

	}
};
