#include <gui/elements/WorldSelectionList.hpp>
#include <Minecraft.hpp>
#include <rendering/Tesselator.hpp>
#include <rendering/Textures.hpp>
#include <input/Mouse.hpp>
#include <sstream>

WorldSelectionList::WorldSelectionList(Minecraft* a2, int32_t a3, int32_t a4) : RolledSelectionListH(a2, a3, a4, 0, a3, 26, a4 - 32, 120) {
	this->field_70 = a4;
	this->field_98 = 0;
	this->tickCounter = 0;
	this->field_C0 = 0;
	this->field_B4 = -1;
}
void WorldSelectionList::commit() {
	for(int i = 0; i < this->field_74.size(); ++i) {
		LevelSummary* v3 = &this->field_74[i];
		std::stringstream v13;
		v13 << v3->levelName << "/preview.png";
		this->bgTextures.push_back("gui/default_world.png");
		std::vector<std::string> v12;
		v12.push_back(v3->levelName);
		v12.push_back(this->minecraft->platform()->getDateString(v3->lastPlayed));
		v12.push_back(v3->levelDir);
		v12.push_back(v3->gamemode == 1 ? "Creative" : (v3->gamemode == 0 ? "Survival" : "Undefined"));
		this->field_80.push_back(v12);
		this->field_6C = 0;
	}
}
void WorldSelectionList::stepLeft() {
	if(this->field_6C > 0) {
		float v1 = this->field_10;
		float v2 = this->field_2C;
		this->field_64 = v2;
		this->field_5C = 0.0;
		this->field_60 = 8.0;
		this->field_C0 = 1;
		this->field_68 = v2 - v1;
		this->tweenInited();
	}
}
void WorldSelectionList::stepRight() {
	int32_t v2; // r5
	float v3;	// s14
	float v4;	// s15

	v2 = this->field_6C;
	if(v2 >= 0 && v2 < this->getNumberOfItems() - 1) {
		v3 = (float)this->field_10;
		v4 = this->field_2C;
		this->field_64 = v4;
		this->field_5C = 0.0;
		this->field_60 = 8.0;
		this->field_C0 = 1;
		this->field_68 = v4 + v3;
		this->tweenInited();
	}
}

static float sub_D65F560E(float a1, float a2, float a3, float a4) {
	float v4; // s1
	float v5; // s3

	v4 = (float)(a1 / a2) + (float)(a1 / a2);
	v5 = a4 - a3;
	if(v4 >= 1.0) {
		return a3 + (float)((float)(v5 * -0.5) * (float)((float)((float)(v4 - 1.0) * (float)(v4 - 3.0)) - 1.0));
	} else {
		return a3 + (float)((float)((float)(v5 * 0.5) * v4) * v4);
	}
}

void WorldSelectionList::tweenInited() {
	float v1; // s19
	float v2; // s18
	float v3; // s17
	float v4; // s16
	float v6; // s20

	v1 = this->field_5C;
	v2 = this->field_60;
	v3 = this->field_64;
	v4 = this->field_68;
	v6 = sub_D65F560E(v1, v2, v3, v4);
	this->field_34 = v6 - sub_D65F560E(v1 + 1.0, v2, v3, v4);
}

bool WorldSelectionList::capXPosition() {
	int32_t result; // r0

	result = RolledSelectionListH::capXPosition();
	if(result) {
		this->field_C0 = 0;
	}
	return result;
}
void WorldSelectionList::tick() {
	RolledSelectionListH::tick();
	++this->tickCounter;
	if(Mouse::isButtonDown(1) || this->field_24 == 0) return;

	this->field_6C = -1;
	if(this->field_C0 == 1) {
		if(++this->field_5C == this->field_60) {
			this->field_34 = 0;
			this->field_C0 = 0;
			this->field_2C = this->field_68;
			this->field_30 = this->field_68;
get_item_at_pos:
			this->field_6C = this->getItemAtPosition(this->field_14 / 2, this->field_18 / 2);
			return;
		}
		this->tweenInited();
		return;
	}
	float v7 = fabsf(this->field_34);
	if(v7 >= 5.0f){
		this->field_34 *= 0.9f;
		return;
	}

	this->field_34 *= 0.8f;
	if(v7 < 1.0f && this->field_24 < 0) {
		float v9 = (float)((this->field_14 - this->field_10) / 2) + this->field_2C;
		int itemAtXPos = this->getItemAtXPositionRaw((int32_t)(v9 - this->field_34 * 10.0f));
		int v11 = this->field_10;
		float v12 = (float)(itemAtXPos * v11) - v9;
		if(v12 < (float)(v11 / -2)) {
			v12 = v12 + (float)v11;
		}
		float v14 = fabsf(v12);
		if(v14 < 1.0f && v7 < 0.1f) {
			goto get_item_at_pos;
		}
		this->field_5C = 0.0f;
		this->field_64 = this->field_2C;
		this->field_68 = this->field_2C + v12;
		int v16 = (int32_t)(float)(v14 * 0.25f) + 1;
		if(v16 >= 7) v16 = 7;
		this->field_C0 = 1;
		this->field_60 = (float)v16;
		this->tweenInited();
	}
}
int32_t WorldSelectionList::getNumberOfItems() {
	return this->field_74.size();
}
void WorldSelectionList::selectItem(int32_t a2, bool_t a3) {
	if(this->field_6C >= 0 && this->field_6C == a2 && !this->field_98) {
		this->field_98 = 1;
		this->field_9C = this->field_74[this->field_6C];
	}
}
bool_t WorldSelectionList::isSelectedItem(int32_t a2) {
	return a2 == this->field_6C;
}
float WorldSelectionList::getPos(float a2) {
	float v4; // s20
	float v5; // s19
	float v6; // s18
	float v7; // s17
	float v8; // s16

	if(this->field_C0 != 1) {
		return this->getPos(a2);
	}
	v4 = this->field_5C;
	v5 = this->field_60;
	v6 = this->field_64;
	v7 = this->field_68;
	v8 = sub_D65F560E(v4, v5, v6, v7);
	return v8 + (float)((float)(sub_D65F560E(v4 + 1.0, v5, v6, v7) - v8) * a2);
}

void WorldSelectionList::renderItem(int32_t a2, int32_t a3, int32_t a4, int32_t a5, Tesselator& a6) {
	int v9 = a3 + this->field_10 / 2;
	int v10 = this->field_14 / 2 - v9;
	if(v10 < 0) {
		v10 = v9 - this->field_14 / 2;
	}
	float v11 = 1.1f - (v10 * 0.0055f);
	if(v11 <= 0.2f) v11 = 0.2f;
	if(v11 > 1) v11 = 1;

	std::vector<std::string> v23(this->field_80[a2]);

	this->drawString(this->minecraft->font, v23[0], a3 + 5, a4 + 42, 0x10101 * (int)(v11 * 255));
	this->drawString(this->minecraft->font, v23[1], a3 + 5, a4 + 52, 0x10101 * (int)(v11 * 140));
	this->drawString(this->minecraft->font, v23[2], a3 + 5, a4 + 62, 0x10101 * (int)(v11 * 140));
	this->drawString(this->minecraft->font, v23[3], a3 + 5, a4 + 72, 0x10101 * (int)(v11 * 140));
	this->minecraft->texturesPtr->loadAndBindTexture(this->bgTextures[a2]);
	a6.color(0.3f, 1.0f, 0.2f);
	float yStart = a4 - 8;
	a6.begin(4);
	a6.color(0x10101 * (int32_t)(float)(v11 * 255.0));
	a6.vertexUV(v9 - 32, yStart, this->zLayer, 0, 0);
	a6.vertexUV(v9 - 32, yStart + 48, this->zLayer, 0, 1);
	a6.vertexUV(v9 + 32, yStart + 48, this->zLayer, 1, 1);
	a6.vertexUV(v9 + 32, yStart, this->zLayer, 1, 0);
	a6.draw(1);
}
