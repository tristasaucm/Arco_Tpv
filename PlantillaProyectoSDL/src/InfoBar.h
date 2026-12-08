#pragma once
#include "Bow.h"
#include "GameObject.h"
class Game;
class PlayState;

class InfoBar : public GameObject
{
private:
	Bow* bow;
	Texture* digitsTexture;
	Texture* lettersTexture;
	Texture* arrow2Texture;
	Texture* balloon;
	PlayState* gamestate;
	// Frame a renderizar de las letras
	int frameLetras = 0;
	float frameAnterior = 0;
public:
	InfoBar(PlayState*,Game*, Bow*);
	void RenderEnteros(int, float)const;
	void RenderNumFlechas(float )const;
	void RenderPointsAndLevel(float)const;
	void RenderPasoNivel() const;

	void render() const override;
	bool update(float dt) override;
};
