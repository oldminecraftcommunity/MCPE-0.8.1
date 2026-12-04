#pragma once
#include <gui/Screen.hpp>

struct InBedScreen: Screen
{
	Button* leaveBedButton;

	InBedScreen();

	virtual ~InBedScreen();
	virtual void render(int32_t, int32_t, float);
	virtual void init();
	virtual void setupPositions();
	virtual bool_t handleBackEvent(bool_t);
	virtual bool_t renderGameBehind() {
		return 1;
	}
	virtual void buttonClicked(Button*);
};
