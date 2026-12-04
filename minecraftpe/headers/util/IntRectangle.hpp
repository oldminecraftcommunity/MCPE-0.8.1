#pragma once
#include <_types.h>

struct IntRectangle{
	int32_t minX, minY;
	int32_t width, height;

	IntRectangle(int minX, int minY, int width, int height) : minX(minX), minY(minY), width(width), height(height) {
	}
	IntRectangle()
		: minX(0)
		, minY(0)
		, width(1)
		, height(1) {
	}
	//TODO might have default constructor that calls IntRectangle(0, 0, 1, 1)
};
