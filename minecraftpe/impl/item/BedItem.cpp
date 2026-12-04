#include <item/BedItem.hpp>
#include <tile/Tile.hpp>
#include <level/Level.hpp>
#include <entity/Player.hpp>
#include <math/Mth.hpp>

bool_t BedItem::useOn(ItemInstance* a2, Player* a3, Level* a4, int32_t x, int32_t y, int32_t z, int32_t a8, float a9, float a10, float a11) {
	if(a8 == 1) return 0;
	int ya = y + 1;
	Tile* bed = Tile::bed;
	int meta = Mth::floor(((a3->yaw * 4) / 360) + 0.5f) & 3;
	int xo;
	int zo;
	if(meta == 0) {
		zo = 1;
		xo = 0;
	}else if(meta == 1) {
		zo = 0;
		xo = -1;
	} else if(meta == 2) {
		zo = -1;
		xo = 0;
	} else if(meta == 3) {
		zo = 0;
		xo = 1;
	}

	if(!a4->isEmptyTile(x, ya, z)) return 0;
	if(!a4->isEmptyTile(xo + x, ya, zo + z) || !a4->isSolidBlockingTile(x, y, z) || !a4->isSolidBlockingTile(xo + x, y, zo + z)) return 0;

	a4->setTileAndData(x, ya, z, bed->blockID, meta, 3);
	int id = a4->getTile(x, ya, z);
	if(id == bed->blockID) {
		a4->setTileAndData(xo + x, ya, zo + z, id, meta + 8, 3);
	}
	--a2->count;
	return 1;
}
