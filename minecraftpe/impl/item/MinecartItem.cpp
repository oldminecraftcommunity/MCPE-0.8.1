#include <item/MinecartItem.hpp>
#include <level/Level.hpp>
#include <tile/BaseRailTile.hpp>
#include <entity/Minecart.hpp>

MinecartItem::MinecartItem(int32_t a2, int32_t a3)
	: Item(a2) {
	this->type = a3;
	this->setMaxStackSize(1);
}

bool_t MinecartItem::useOn(ItemInstance* item, Player* player, struct Level* level, int32_t x, int32_t y, int32_t z, int32_t face, float fx, float fy, float fz) {
	if(BaseRailTile::isRail(level->getTile(x, y, z))) {
		if(!level->isClient) {
			level->addEntity(Minecart::createMinecart(level, x + 0.5f, y + 0.5f, z + 0.5f, this->type));
		}
		--item->count;
		return 1;
	}
	return 0;
}
