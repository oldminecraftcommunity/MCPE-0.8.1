#pragma once
#include <gui/buttons/ImageButton.hpp>
#include <gui/NinePatchLayer.hpp>
#include <rendering/Tesselator.hpp>

struct CategoryButton: ImageButton
{
	Button** selectedButton;
	NinePatchLayer *inactiveBg, *activeBg;

	CategoryButton(int32_t id, NinePatchLayer* inactiveBg, NinePatchLayer* activeBg, Button** selectedButton) :
			ImageButton(id, "") {
		this->inactiveBg = inactiveBg;
		this->activeBg = activeBg;
		this->selectedButton = selectedButton;
	}
	CategoryButton(std::string ss, int32_t id, NinePatchLayer* inactiveBg, NinePatchLayer* activeBg, Button** selectedButton) :
			ImageButton(id, ss) {
		this->inactiveBg = inactiveBg;
		this->activeBg = activeBg;
		this->selectedButton = selectedButton;
	}
	virtual ~CategoryButton() {
	}
	virtual void renderBg(struct Minecraft* mc, int32_t mx, int32_t my) {
		if ((this->active && this->pressed && mx >= this->posX && my >= this->posY && mx < (this->posX + this->width) && my < (this->posY + this->height)) || *this->selectedButton == this) {
			this->activeBg->draw(Tesselator::instance, this->posX, this->posY);
		} else {
			this->inactiveBg->draw(Tesselator::instance, this->posX, this->posY);
		}
	}
	virtual bool_t isSecondImage(bool_t) {
		return 0;
	}
};
