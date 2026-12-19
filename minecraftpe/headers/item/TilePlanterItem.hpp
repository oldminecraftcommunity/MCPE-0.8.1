#pragma once
#include <item/Item.hpp>
#include <level/Level.hpp>
#include <tile/Tile.hpp>

struct TilePlanterItem: Item
{
	int32_t blockID;
	TilePlanterItem(int32_t id, Tile* tile) :
			Item(id) {
		this->blockID = tile->blockID;
	}

	virtual ~TilePlanterItem() {
	}
	virtual bool_t useOn(ItemInstance* item, Player* player, struct Level* level, int32_t x, int32_t y, int32_t z, int32_t face, float fx, float fy, float fz) {
		Tile* here = Tile::tiles[level->getTile(x, y, z)];
		if (here && here->replaceable) {
			face = 1;
		} else {
			switch (face) {
				case 0:
					--y;
					break;
				case 1:
					++y;
					break;
				case 2:
					--z;
					break;
				case 3:
					++z;
					break;
				case 4:
					--x;
					break;
				case 5:
					++x;
					break;
			}
		}
		if (item->count) {
			if (level->mayPlace(this->blockID, x, y, z, 0, face)) {
				Tile* tile = Tile::tiles[this->blockID];
				if (tile) {
					int meta = tile->getPlacementDataValue(level, x, y, z, face, fx, fy, fz, player, item->getAuxValue());
					if (level->setTileAndData(x, y, z, this->blockID, meta, 3)) {
						level->playSound(x + 0.5f, y + 0.5f, z + 0.5f, tile->soundType->soundName, (tile->soundType->field_0 + 1) * 0.5f, tile->soundType->field_4 * 0.8f);
						--item->count;
					}
				}
			}
			return 1;
		}
		return 0;
	}
	virtual bool_t isEmissive(int32_t) const {
		return this->blockID == Tile::torch->blockID || this->blockID == Tile::glowingObsidian->blockID || this->blockID == Tile::lightGem->blockID;
	}
};
