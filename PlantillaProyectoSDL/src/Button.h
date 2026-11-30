#pragma once
#include "Label.h"
#include "EventHandeler.h"
class Button : public Label,public EventHandler
{

public:
	Button ();
	~Button ();
	void connect(Button::Callback);
private:

};
