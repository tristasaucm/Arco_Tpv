#pragma once
#include "Label.h"
#include "EventHandeler.h"
#include <functional>

class Button : public Label,public EventHandler
{
	
public:
	Button (Rectangle Pos, Texture* Texture,GameState* gamestate);
	~Button ();
	using Callback = std::function<void()>;
	void connect(Button::Callback);
	void handleEvent(const SDL_Event& event);
private:
	Callback callback;
	bool ButtonHighlated = true;
};
