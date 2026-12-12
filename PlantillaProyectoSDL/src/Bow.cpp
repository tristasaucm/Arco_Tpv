#include "Bow.h"
#include"PlayState.h"
#include "MobileObject.h"
#include "rectangle.h"
#include "vector2D.h"
#include "Arrow.h"
#include "game.h"
using namespace std;
Bow::Bow(Rectangle posDim, float speed, int numArrows, Texture* texture, PlayState* playstate) : SceneObject(playstate) {
	
    this->speed = speed;
	this->numArrows = numArrows;
	this->texture = texture;
	this->posDim = posDim;
    this->state = playstate;
}
Bow::~Bow() {

}
void Bow::render() const
{
	//Render
     // Frame arco no cargado
    int frame = 1;
    // Frame arco cargados
    if (charged)
    {
        frame = 0;
        SDL_FRect indicador{
            indicador.x = posDim.getTopLeftCorner().getX() + posDim.getWidth(),
            indicador.y = posDim.getTopLeftCorner().getY() + posDim.getHeight() / 2 - 5,
            indicador.w = 20,
            indicador.h = 20
        };
        if (getArrowSpeedM() >= 3) state->getGame()->getTextures(state->getGame()->BALLOON)->renderFrame(indicador, 1, 0);
        else if (getArrowSpeedM() >= 2) state->getGame()->getTextures(state->getGame()->BALLOON)->renderFrame(indicador, 2, 0);
        else state->getGame()->getTextures(state->getGame()->BALLOON)->renderFrame(indicador, 3, 0);
    }
    // Render
    texture->renderFrame(posDim.to_sdl(), 0, frame);
}

bool Bow::update(float dt) 
{
    // MOVIMIENTO
    posDim.move(moveDir*speed);
    if (mouseMoved)
    {
        float bowCentre = getYPos();
        if ((moveDir.getY() > 0 && bowCentre > mouseY) || (moveDir.getY() < 0 && bowCentre < mouseY))
        {
            mouseMoved = false;
            moveDir = Vector2D<>(0, 0);
        }
    }
    // ---Limite de movimiento hacia arriba
    if (posDim.getTopLeftCorner().getY() < 0.0f)
    {
        Vector2D<> ajuste(0, 0.0f - posDim.getTopLeftCorner().getY());
        posDim.move(ajuste);
    }
    // ---Limite de movimiento hacia abajo
    else if (posDim.getTopLeftCorner().getY() > 500.0f)
    {
        Vector2D<> ajuste(0, 500.0f - posDim.getTopLeftCorner().getY());
        posDim.move(ajuste);
    }
	return true;
}
void Bow::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_EVENT_MOUSE_MOTION)
    {
        mouseMoved = true;
        SDL_GetMouseState(nullptr, &mouseY);
        float bowCentre = getYPos();
        if (bowCentre < mouseY) moveDir = Vector2D<>(0, 1);
        else if (bowCentre > mouseY) moveDir = Vector2D<>(0, -1);
    }
    else if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
    {
        // Anulamos el movimiento por el raton
        mouseMoved = false;
        if (event.key.key == SDLK_UP && posDim.getTopLeftCorner().getY() > 0.0f) moveDir = Vector2D<>(0, -1);

        else if (event.key.key == SDLK_DOWN && posDim.getTopLeftCorner().getY() < 500.0f) moveDir = Vector2D<>(0, 1);

        else if ((event.key.key == SDLK_LEFT || event.button.button == SDL_BUTTON_LEFT) && !charged && numArrows > 0)
        {
            cargaArco = (float)SDL_GetTicks();
            charged = true;
            numArrows--;
        }
        else if ((event.key.key == SDLK_RIGHT || event.button.button == SDL_BUTTON_RIGHT) && charged)
        {
            charged = false;
            // Crear flecha
            float posArrowY = getYPos() - 6.0f; // Posicion de la flecha en el eje y
            float hSpeedM = getArrowSpeedM();   // Multiplicador de velocidad
            Arrow* newArrow = new Arrow(Rectangle(Point2D<>(0.0f, posArrowY), 70, 21), Vector2D<>(2 * hSpeedM, 0.0f),state->getGame()->getTextures(state->getGame()->ARROW), state);
            //Meter flecha en la lista de objetos
            playState->AumentaNumFlechas();
            playState->addObject(newArrow);
        }
    }
    else if (event.type == SDL_EVENT_KEY_UP && (event.key.key == SDLK_UP || event.key.key == SDLK_DOWN)) moveDir = Vector2D<>(0, 0);
}
void Bow::save(ostream& archivo) const 
{
    archivo << "Bow " << posDim.getTopLeftCorner().getX() << " " << posDim.getTopLeftCorner().getY() << " ";
    archivo << speed << " " << numArrows << " " << charged << endl;
}
void Bow::setSpeed(float newSpeed) {
    this->speed = newSpeed;
}
float Bow::getYPos() const
{
    return posDim.getTopLeftCorner().getY() + posDim.getHeight() / 2;
}
void Bow::setNumArrows(int numArrows)
{
    this->numArrows = numArrows;
}
void Bow::setCharged(bool carga) {
    this->charged = carga;
}
void Bow::setPos(Point2D<> punto) {
    this->posDim.move(punto);
}
bool Bow::isCharged() const
{
    return charged;
}

float Bow::getArrowSpeedM() const
{
    float ASpeedM = 1.0f + (SDL_GetTicks() - cargaArco) / 1000;
    if (ASpeedM > 3.0f)
    {
        ASpeedM = 3.0f;
    }
    return ASpeedM;
}
int Bow::getNumArrows() const{
    return numArrows;
}
void Bow::AumentaNumArrows(int cant) {
    numArrows += cant;
}
