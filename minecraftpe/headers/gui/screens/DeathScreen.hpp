#pragma once
#include <gui/Screen.hpp>
struct DeathScreen: Screen
{
	Button *respawnButton, *quitButton;
	bool field_5C;
	int32_t tickCounter;

	DeathScreen();

	virtual ~DeathScreen();
	virtual void render(int32_t, int32_t, float);
	virtual void init();
	virtual void setupPositions();
	virtual void tick();
	virtual bool_t renderGameBehind() {
		return 1;
	}
	virtual void buttonClicked(Button*);

};
