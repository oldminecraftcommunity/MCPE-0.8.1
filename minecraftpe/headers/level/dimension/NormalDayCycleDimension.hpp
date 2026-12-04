#pragma once
#include <level/dimension/Dimension.hpp>
#include <math.h>
#include <math/Mth.hpp>

struct NormalDayCycleDimension : Dimension{
	bool field_54 = 0;

	virtual ~NormalDayCycleDimension(){}
	virtual float getTimeOfDay(long a2, float a3) {
		float v3 = (((a2 % 19200) + a3) / 19200.0f) - 0.25f;
		if (v3 < 0.0) v3 += 1;
		if (v3 > 1.0) v3 -= 1;
		float v4 = 1 - (cos(v3 * Mth::PI) + 1) * 0.5f;
		return v3 + ((v4 - v3) / 3);
	}
};
