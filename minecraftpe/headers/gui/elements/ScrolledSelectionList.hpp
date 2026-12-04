#pragma once
#include <gui/GuiComponent.hpp>

struct Tesselator;
struct Minecraft;
struct ScrolledSelectionList: GuiComponent
{
	Minecraft* minecraft;
	float startY, endY;
	int32_t pxPerItemMaybe, width, height;
	float maxX, minX;
	/// field_24 is something related to mouseY(prevMouseY maybe? - although mouse pos is never assign to this field~(or maybe it is, need to recheck ScrolledSelectionList::render later))
	/// name yDrag is taken from TexturePackSelectScreen(unobfuscated b1.2_02)
	int32_t field_24, yDrag;
	float field_2C, field_30, field_34;
	int32_t field_38, field_3C;
	bool_t renderSelection, _renderHeader;
	int32_t yAdd;

	ScrolledSelectionList(Minecraft*, int32_t, int32_t, int32_t, int32_t, int32_t);
	void renderDirtBackground();
	void setRenderHeader(bool_t, int32_t);

	virtual ~ScrolledSelectionList() {
	}
	virtual void setRenderSelection(bool_t);
	virtual int32_t getNumberOfItems() = 0;
	virtual void selectItem(int32_t, bool_t) = 0;
	virtual bool_t isSelectedItem(int32_t) = 0;
	virtual int32_t getMaxPosition();
	virtual void renderItem(int32_t, int32_t, int32_t, int32_t, Tesselator&) = 0;
	virtual void renderHeader(int32_t, int32_t, Tesselator&) {
	}
	virtual void renderBackground() = 0;
	virtual void renderDecorations(int32_t, int32_t) {
	}
	virtual void clickedHeader(int32_t, int32_t) {
	}
	virtual int32_t getItemAtPosition(int32_t, int32_t);
	virtual float capYPosition();
	virtual void render(int32_t, int32_t my, float);
	virtual void renderHoleBackground(float, float, int32_t, int32_t);
};
