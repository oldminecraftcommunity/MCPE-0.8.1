#include <item/HoeItem.hpp>
#include <tile/Tile.hpp>
#include <level/Level.hpp>
#include <entity/ItemEntity.hpp>
#include <entity/Player.hpp>

HoeItem::HoeItem(int32_t id, Item::Tier t)
	: Item(id), tier(t) {
	this->maxStackSize = 1;
	this->setMaxDamage(t.durability);
}

bool_t HoeItem::useOn(ItemInstance* item, Player* player, Level* level, int32_t x, int32_t y, int32_t z, int32_t face, float fX, float fY, float fZ) {
	int id = level->getTile(x, y, z);
	int idb = level->getTile(x, y + 1, z);
	if(face == 0 || idb) return 0;

	if(id == Tile::grass->blockID || id == Tile::dirt->blockID) {
		Tile* v16 = Tile::farmland;
		level->playSound(x + 0.5f, y + 0.5f, z + 0.5f, Tile::farmland->soundType->soundName, (Tile::farmland->soundType->field_0 + 1.0f) * 0.5f, Tile::farmland->soundType->field_4 * 0.8f);
		item->hurtAndBreak(1, player);
		if(!level->isClient) {
			level->setTile(x, y, z, v16->blockID, 3);
			if(id == Tile::grass->blockID && !(level->random.genrand_int32() << 29)) {
				ItemEntity* v18 = new ItemEntity(level,
					x + (level->random.nextFloat() * 0.7f) + 0.15f,
					y + (level->random.nextFloat() * 0.7f) + 0.75f,
					z + (level->random.nextFloat() * 0.7f) + 0.15f,
					ItemInstance(level->random.nextInt(15) == 0 ? Item::seeds_beetroot : Item::seeds_wheat)
				);
				v18->delayBeforePickup = 10;
				level->addEntity(v18);
			}
		}
		return 1;
	}
	return 0;
}
bool_t HoeItem::isHandEquipped() const{
	return 1;
}
