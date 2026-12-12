#include"Arrow.h"
#include"game.h"
#include "PlayState.h"
using namespace std;

Arrow::Arrow(Rectangle posAndDim, Vector2D<> speed, Texture* texture,PlayState* playState): MobileObject(speed, posAndDim, texture, playState)
{
   
    this->texture = texture;
    this->posAndDim = posAndDim;
    this->speed = speed;
    //this->game = game;
}

void Arrow::render()const
{
    texture->renderFrame(posAndDim.to_sdl(), 0, 0);
}
bool Arrow::update(float dt)
{
    bool ret = MobileObject::update(dt);
    //if (ret) game->reduceNumFlechas();
    Rectangle punta = getPunta();
    playState->checkCollision(punta);
    //if (game->checkCollision(getPunta()))
    //{
    //    globosExplotados++;
    //    game->aumentaPuntuacion(GetCombo());
    //}
    if (posAndDim.getTopLeftCorner().getX() > WINDOW_WIDTH)
    {
        //getState()->removeSceneObject(itScene);
        getState()->reduceNumFlechas();
        return false;
    }

    return ret;
}
Rectangle Arrow::getPunta()const
{
    Point2D<> topLeft = Point2D<>(posAndDim.getTopLeftCorner().getX() + (3 * posAndDim.getWidth() / 4), posAndDim.getTopLeftCorner().getY());
    return Rectangle(topLeft, posAndDim.getWidth() / 4, posAndDim.getHeight());
}
void Arrow::save(ostream& archivo) const
{
    archivo << "Arrow ";
    archivo << posAndDim.getTopLeftCorner().getX() << " " << posAndDim.getTopLeftCorner().getY() << " ";
    archivo << speed.getX() << " " << speed.getY() << endl;
}
//int Arrow::GetCombo()const
//{
//    return (globosExplotados - 1) * 5;
//}
