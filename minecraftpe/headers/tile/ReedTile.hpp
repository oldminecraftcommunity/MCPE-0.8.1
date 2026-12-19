#pragma once
#include <tile/Tile.hpp>
#include <item/Item.hpp>
#include <level/Level.hpp>
#include <tile/material/Material.hpp>

struct ReedTile : Tile{

	ReedTile(int32_t id, const std::string& name, Material* mat) :
			Tile(id, name, mat) {
		this->setShape(0.125, 0.0, 0.125, 0.875, 1.0, 0.875);
		this->setTicking(1);
	}

	virtual ~ReedTile() {
	}
	virtual bool_t onFertilized(Level* level, int32_t x, int32_t y, int32_t z) {
		int32_t v5; // r5
		int32_t v6; // r4
		int32_t v11; // r5
		int32_t v12; // r11
		v5 = y - 1;
		v6 = y + 1;
		while (v5 > 0 && level->getTile(x, v5, z) == this->blockID) {
			--v5;
		}
		while (v6 <= 127 && level->getTile(x, v6, z) == this->blockID) {
			++v6;
		}
		v11 = v5 - (v6 - 1) + 3;
		if (v11 <= 0) {
			return 0;
		}
		v12 = v6 - 1 + v11;
		while (v6 <= v12) {
			level->setTileAndData(x, v6++, z, this->blockID, 0, 3);
		}
		return 1;
	}
	virtual bool_t isCubeShaped() {
		return 0;
	}
	virtual int32_t getRenderShape() {
		return 1;
	}
	virtual AABB* getAABB(Level*, int32_t, int32_t, int32_t) {
		return 0;
	}
	virtual bool_t isSolidRender() {
		return 0;
	}
	virtual bool_t mayPlace(Level* level, int32_t x, int32_t y, int32_t z) {
		int idb = level->getTile(x, y - 1, z);
		if (idb == this->blockID) return 1;
		if (idb != Tile::grass->blockID && idb != Tile::dirt->blockID && idb != Tile::sand->blockID) {
			return 0;
		}

		return level->getMaterial(x - 1, y - 1, z) == Material::water ||
			   level->getMaterial(x + 1, y - 1, z) == Material::water ||
			   level->getMaterial(x, y - 1, z - 1) == Material::water ||
			   level->getMaterial(x, y - 1, z + 1) == Material::water;
	}
	virtual void tick(Level* level, int32_t x, int32_t y, int32_t z, Random* random) {
		if (level->isEmptyTile(x, y + 1, z)) {
			int h = 1;
			while(level->getTile(x, y - h, z) == this->blockID) ++h;

			if (h <= 2) {
				int data = level->getData(x, y, z);
				if (data == 15) {
					level->setTile(x, y + 1, z, this->blockID, 3);
					level->setData(x, y, z, 0, 4);
				} else {
					level->setData(x, y, z, data + 1, 4);
				}

			}
		}
	}
	virtual void neighborChanged(Level* level, int32_t x, int32_t y, int32_t z, int32_t, int32_t, int32_t, int32_t) {
		if (!this->canSurvive(level, x, y, z)) {
			this->popResource(level, x, y, z, ItemInstance(Item::reeds));
			level->setTile(x, y, z, 0, 3);
		}
	}
	virtual int32_t getResource(int32_t, Random*) {
		return Item::reeds->itemID;
	}
	virtual int32_t getRenderLayer() {
		if (this->goodGraphics) return 3;

		return 1;
	}
	virtual bool_t canSurvive(Level* level, int32_t x, int32_t y, int32_t z) {
		return this->mayPlace(level, x, y, z);
	}
};
