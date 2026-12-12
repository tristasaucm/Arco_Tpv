#pragma once
#include "MobileObject.h"
class Arrow : public MobileObject
{
private:
	//int globosExplotados = 0;
public:
	Arrow(Rectangle, Vector2D<>, Texture*,PlayState*);

	void render() const override;
	// Devuelve true si se sale de la pantalla
	bool update(float dt) override;
	Rectangle getPunta() const;
	void save(std::ostream& os) const override;
	//int GetCombo() const;
};
