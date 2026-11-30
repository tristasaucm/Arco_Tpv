#pragma once
#include "SceneObject.h"
#include "EventHandeler.h"
class Bow : public SceneObject , public EventHandler
{
public:
	Bow(Rectangle posDim, int numArrows, Texture* texture, Game* game, PlayState* playstate,GameState* gameState);
	~Bow();
	void render() const override;
	bool update(float dt) override;
private:
	Rectangle posDim;
	Texture* texture;
	int numArrows;

};
