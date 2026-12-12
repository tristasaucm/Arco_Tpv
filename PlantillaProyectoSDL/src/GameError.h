#pragma once
#include <stdexcept>
#include <SDL3/SDL.h>
#include <string>


class GameError : public std::logic_error
{
public:
	//Logica de errores
	using std::logic_error::logic_error;

};
class SDLError : public GameError
{
public:
	SDLError(const std::string& context) : GameError("Error de la SDL"+context +": "+ SDL_GetError()){}

};
class FileNotFoundError : public GameError 
{
public:
	FileNotFoundError(const std::string& filename) :GameError("Error archivo " + filename + " no encontrado") {
	}

};
class FileFormatError : public GameError {
private:
	static std::string MakeMessage(const std::string& filename, int line, const std::string message) {
		return "Error de formato en archivo " + filename + "en la linea " + std::to_string(line) + message;
	}
public:
	FileFormatError(const std::string& filename, int line, const std::string message) : GameError(MakeMessage(filename, line, message)) {

	}
};
