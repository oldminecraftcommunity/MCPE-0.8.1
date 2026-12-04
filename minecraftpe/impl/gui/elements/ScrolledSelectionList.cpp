#include <gui/elements/ScrolledSelectionList.hpp>
#include <Minecraft.hpp>
#include <input/Mouse.hpp>
#include <rendering/Tesselator.hpp>
#include <rendering/Textures.hpp>
#include <rendering/states/DisableState.hpp>
#include <cpputils.hpp>

ScrolledSelectionList::ScrolledSelectionList(Minecraft* a2, int32_t width, int32_t height, int32_t startY, int32_t endY, int32_t a7)
	: GuiComponent() {
	this->width = width;
	this->startY = startY;
	this->minX = 0.0;
	this->yDrag = -2;
	this->field_2C = 0.0;
	this->field_30 = 0.0;
	this->endY = endY;
	this->field_34 = 0.0;
	this->minecraft = a2;
	this->field_38 = -1;
	this->pxPerItemMaybe = a7;
	this->height = height;
	this->field_3C = 0;
	this->maxX = width;
	this->renderSelection = 1;
	this->_renderHeader = 0;
	this->yAdd = 0;
}
void ScrolledSelectionList::renderDirtBackground() {
	this->minecraft->texturesPtr->loadAndBindTexture("gui/background.png");
	glColor4f(1, 1, 1, 1);
	Tesselator::instance.begin(4);
	Tesselator::instance.color(0x202020);
	Tesselator::instance.vertexUV(this->minX, this->endY, 0, this->minX * 0.03125f, (this->endY + (int)this->field_30) * 0.03125f);
	Tesselator::instance.vertexUV(this->maxX, this->endY, 0, this->maxX * 0.03125f, (this->endY + (int)this->field_30) * 0.03125f);
	Tesselator::instance.vertexUV(this->maxX, this->startY, 0, this->maxX * 0.03125f, (this->startY + (int)this->field_30) * 0.03125f);
	Tesselator::instance.vertexUV(this->minX, this->startY, 0, this->minX * 0.03125f, (this->startY + (int)this->field_30) * 0.03125f);
	Tesselator::instance.draw(1);
}
void ScrolledSelectionList::setRenderHeader(bool_t a2, int32_t a3) {
	if(!a2) a3 = 0;
	this->_renderHeader = a2;
	this->yAdd = a3;
}

void ScrolledSelectionList::setRenderSelection(bool_t a2) {
	this->renderSelection = a2;
}
int32_t ScrolledSelectionList::getMaxPosition() {
	return this->getNumberOfItems() * this->pxPerItemMaybe + this->yAdd;
}

int32_t ScrolledSelectionList::getItemAtPosition(int32_t a2, int32_t a3) {
	float v4 = this->startY;
	int v6 = this->yAdd;
	float v7 = this->field_30;
	int v8 = this->pxPerItemMaybe;
	int v9 = this->width / 2;
	if(a2 < v9 - 110) return -1;
	if(a2 > v9 + 110) return -1;

	int v10 = (int32_t)(float)((float)((float)((float)((float)a3 - v4) - (float)v6) + (float)(int32_t)v7) - 4.0f);
	int v11 = v10 / v8;
	if(v11 >= 0 && v10 >= 0 && v11 < this->getNumberOfItems()) return v11;
	return -1;
}
float ScrolledSelectionList::capYPosition() {
	int result = this->getMaxPosition();
	float v3 = result - ((this->endY - this->startY) - 4.0f);
	if(v3 < 0.0f) {
		v3 = v3 * 0.5f;
	}
	if(this->field_30 < 0.0f) {
		this->field_30 = 0.0f;
	}
	if(this->field_30 > v3) {
		this->field_30 = v3;
	}
	return result;
}
void ScrolledSelectionList::render(int32_t mx, int32_t my, float a4) {
	int32_t v7;		// r10
	float v8;		// s15
	int32_t v9;		// r3
	int32_t v10;	// r3
	int32_t TimeMs; // r0
	float v12;		// s15
	int32_t v13;	// r3
	float v14;		// s15
	int32_t v16;	// r8
	float v17;		// s15
	int32_t v18;	// s27
	int32_t i;		// r6
	int32_t v20;	// r2
	float v21;		// s20
	int32_t v22;	// s14
	float v23;		// s26
	float v24;		// s22
	int32_t v25;	// r1
	int32_t v26;	// s14
	float v27;		// s21
	float v28;		// s23
	float v29;		// r1
	float v30;		// s21
	float v31;		// s22
	float v32;		// s23
	float v33;		// s21

	this->renderBackground();
	v7 = this->getNumberOfItems();
	if(Mouse::isButtonDown(1)) {
		v8 = (float)my;
		if((float)my >= this->startY && v8 <= this->endY && my != this->field_24) {
			v9 = this->yDrag;
			if(v9 == -1) {
				v10 = 1;
			} else {
				if(v9 < 0) {
LABEL_14:
					this->field_24 = -1;
					goto LABEL_23;
				}
				if(v9 == 1) {
					TimeMs = getTimeMs();
					this->field_38 = my;
					this->field_3C = TimeMs;
				} else if(!v9) {
					v12 = v8 - this->field_2C;
					this->field_30 = this->field_30 - v12;
					this->field_34 = this->field_34 + v12;
				}
				v10 = 0;
			}
			this->yDrag = v10;
			goto LABEL_14;
		}
	} else {
		if(this->yDrag >= 0) {
			if(fabsf(this->field_34) < 2.0) {
				this->field_34 = 0.0;
			}
			if(getTimeMs() - this->field_3C < 300) {
				v25 = (int32_t)(float)((float)((float)((float)((float)my - this->startY) - (float)this->yAdd) + (float)(int32_t)this->field_30) - 4.0) / this->pxPerItemMaybe;
				if(v25 >= 0) {
					v13 = this->field_38 - my;
					if(v13 < 0) {
						v13 = my - this->field_38;
					}
					if(v13 < this->pxPerItemMaybe) {
						this->selectItem(v25, 0);
						this->field_34 = 0.0;
					}
				}
			}
		}
		v14 = this->field_30 - this->field_34;
		this->yDrag = -1;
		this->field_30 = v14;
	}
LABEL_23:
	this->field_34 = this->field_34 * 0.75;
	this->field_2C = (float)my;
	this->capYPosition();
	this->renderDirtBackground();
	v16 = this->width / 2 - 108;
	v17 = (float)(int32_t)this->field_30;
	v18 = (int32_t)(float)((float)(this->startY + 4.0) - v17);
	if(this->_renderHeader) {
		this->renderHeader(this->width / 2 - 108, (int32_t)(float)((float)(this->startY + 4.0) - v17), Tesselator::instance);
	}
	for(i = 0; i < v7; ++i) {
		v20 = this->pxPerItemMaybe;
		v21 = (float)(v18 + v20 * i + this->yAdd);
		if(v21 <= this->endY) {
			v22 = this->pxPerItemMaybe;
			v23 = (float)v20 - 4.0;
			v24 = v21 + v23;
			if((float)(v21 + v23) >= this->startY) {
				if(this->renderSelection && this->isSelectedItem(i)) {
					v26 = this->width;
					glColor4f(1.0, 1.0, 1.0, 1.0);
					v27 = (float)v26 * 0.5;
					DisableState v35(0xDE1);
					Tesselator::instance.begin(8);
					Tesselator::instance.color(8421504);
					v28 = v27 - 110.0;
					v29 = v27 - 110.0;
					v30 = v27 + 110.0;
					Tesselator::instance.vertexUV(v29, v24 + 2.0, 0.0, 0.0, 1.0);
					Tesselator::instance.vertexUV(v30, v24 + 2.0, 0.0, 1.0, 1.0);
					Tesselator::instance.vertexUV(v30, v21 - 2.0, 0.0, 1.0, 0.0);
					Tesselator::instance.vertexUV(v28, v21 - 2.0, 0.0, 0.0, 0.0);
					Tesselator::instance.color(0);
					v31 = v24 + 1.0;
					v32 = v28 + 1.0;
					Tesselator::instance.vertexUV(v32, v31, 0.0, 0.0, 1.0);
					v33 = v30 - 1.0;
					Tesselator::instance.vertexUV(v33, v31, 0.0, 1.0, 1.0);
					Tesselator::instance.vertexUV(v33, v21 - 1.0, 0.0, 1.0, 0.0);
					Tesselator::instance.vertexUV(v32, v21 - 1.0, 0.0, 0.0, 0.0);
					Tesselator::instance.draw(1);
					//~v35
				}
				this->renderItem(i, v16, (int32_t)v21, (int32_t)v23, Tesselator::instance);
			}
		}
	}
	DisableState v34(GL_DEPTH_TEST);
	this->renderHoleBackground(0, this->startY, 255, 255);
	this->renderHoleBackground(this->endY, this->height, 255, 255);
	glShadeModel(0x1D01u);
	{
		DisableState v35(GL_TEXTURE_2D);
		Tesselator::instance.begin(4);
		Tesselator::instance.color(0, 0);
		Tesselator::instance.vertexUV(this->minX, this->startY + 4, 0, 0, 1);
		Tesselator::instance.vertexUV(this->maxX, this->startY + 4, 0, 1, 1);
		Tesselator::instance.color(0, 255);
		Tesselator::instance.vertexUV(this->maxX, this->startY, 0, 1, 0);
		Tesselator::instance.vertexUV(this->minX, this->startY, 0, 0, 0);
		Tesselator::instance.draw(1);
		Tesselator::instance.begin(4);
		Tesselator::instance.color(0, 255);
		Tesselator::instance.vertexUV(this->minX, this->endY, 0, 0, 1);
		Tesselator::instance.vertexUV(this->maxX, this->endY, 0, 1, 1);
		Tesselator::instance.color(0, 0);
		Tesselator::instance.vertexUV(this->maxX, this->endY - 4, 0, 1, 0);
		Tesselator::instance.vertexUV(this->minX, this->endY - 4, 0, 0, 0);
		Tesselator::instance.draw(1);
		this->renderDecorations(mx, my);
		//~v35
	}
	glShadeModel(GL_FLAT);
	//~v34
}
void ScrolledSelectionList::renderHoleBackground(float a2, float a3, int32_t a4, int32_t a5) {
	this->minecraft->texturesPtr->loadAndBindTexture("gui/background.png");
	glColor4f(1, 1, 1, 1);
	Tesselator::instance.begin(4);
	Tesselator::instance.color(0x505050, a5);
	Tesselator::instance.vertexUV(0, a3, 0, 0, a3 * 0.03125f);
	Tesselator::instance.vertexUV(this->width, a3, 0, this->width * 0.03125f, a3 * 0.03125f);
	Tesselator::instance.color(0x505050, a4);
	Tesselator::instance.vertexUV(this->width, a2, 0, this->width * 0.03125f, a2 * 0.03125f);
	Tesselator::instance.vertexUV(0, a2, 0, 0, a2 * 0.03125f);
	Tesselator::instance.draw(1);
}
