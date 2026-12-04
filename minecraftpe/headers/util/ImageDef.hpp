#pragma once
#include <_types.h>
#include <string>
#include <util/IntRectangle.hpp>

struct ImageDef{
	std::string texture;
	int32_t xOff, yOff;
	float width, height;
	IntRectangle tex;
	//int32_t texXStart, texYStart, texWidth, texHeight; //TODO is this IntRectangle?
	bool initialized;

	ImageDef() : xOff(0), yOff(0), width(16), height(16), initialized(0){
	}

	ImageDef(const char* tex, int xOff, int yOff, IntRectangle ir) : xOff(xOff), yOff(yOff), texture(), initialized(1), width(16), height(16), tex(ir){
		this->texture = tex;
		this->setWH(ir.width, ir.height);
	}
	ImageDef(const char* tex, int xOff, int yOff, float w, float h, IntRectangle ir) : initialized(1), xOff(xOff), yOff(yOff), tex(ir) {
		this->width = w;
		this->height = h;
		this->texture = tex;
	}
	ImageDef(const char* tex, IntRectangle texinfo)
		: ImageDef() {
		this->texture = tex;
		this->initialized = 1;
		this->width = texinfo.width;
		this->height = texinfo.height;
		this->tex = texinfo;
	}

	//this might not exist
	void setWH(float w, float h) {
		this->width = w;
		this->height = h;
	}
};

