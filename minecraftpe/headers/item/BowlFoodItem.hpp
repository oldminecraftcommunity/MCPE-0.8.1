#pragma once
#include <item/FoodItem.hpp>

struct BowlFoodItem: FoodItem
{
	BowlFoodItem(int32_t a2, int32_t a3) :
			FoodItem(a2, a3, 0.6, 0) {
		this->setMaxStackSize(1);
	}
	virtual ~BowlFoodItem() {
	}
	virtual ItemInstance useTimeDepleted(ItemInstance* a3, Level* a4, Player* player) {
		FoodItem::useTimeDepleted(a3, a4, player);
		*a3 = ItemInstance(Item::bowl);
		return ItemInstance(*a3);
	}
};
