#pragma once
#include <item/Item.hpp>

struct BedItem: Item
{
	BedItem(int32_t id) :
			Item(id) {
	}
	virtual ~BedItem() {
	}
	virtual bool_t useOn(ItemInstance*, Player*, Level*, int32_t x, int32_t y, int32_t z, int32_t, float, float, float);
};
