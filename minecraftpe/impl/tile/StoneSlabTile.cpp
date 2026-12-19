#include <tile/StoneSlabTile.hpp>
#include <tile/material/Material.hpp>
const int StoneSlabTile::SLAB_NAMES_COUNT = 7;
std::string StoneSlabTile::SLAB_NAMES[] = {
	"stone",
	"sand",
	"wood",
	"cobble",
	"brick",
	"smoothStoneBrick",
	"quartz"
};
StoneSlabTile::StoneSlabTile(int32_t a2, bool_t a3)
	: SlabTile(a2, "wood", a3, Material::stone) {
	this->field_84 = this->getTextureUVCoordinateSet("stone_slab", 0);
	this->field_9C = this->getTextureUVCoordinateSet("stone_slab", 1);
	this->field_B4 = this->getTextureUVCoordinateSet("sandstone", 3);
	this->field_CC = this->getTextureUVCoordinateSet("sandstone", 3);
	this->field_E4 = this->getTextureUVCoordinateSet("sandstone", 0);
	this->field_FC = this->getTextureUVCoordinateSet("planks", 0);
	this->field_114 = this->getTextureUVCoordinateSet("cobblestone", 0);
	this->field_12C = this->getTextureUVCoordinateSet("brick", 0);
	this->field_144 = this->getTextureUVCoordinateSet("stonebrick", 0);
	this->field_15C = this->getTextureUVCoordinateSet("quartz_block", 0);
}

TextureUVCoordinateSet* StoneSlabTile::getTexture(int32_t a2) {
	return this->getTexture(a2, 0);
}
TextureUVCoordinateSet* StoneSlabTile::getTexture(int32_t a2, int32_t a3) {
	int v3 = a3 & 7;
	if(v3 == 0){
		if(a2 <= 1) return &this->field_84;
		return &this->field_9C;
	}
	if(v3 == 1){
		if(a2 == 0) return &this->field_CC;
		if(a2 == 1) return &this->field_B4;
		return &this->field_E4;
	}
	if(v3 == 2) return &this->field_FC;
	if(v3 == 3) return &this->field_114;
	if(v3 == 4) return &this->field_12C;
	if(v3 == 5) return &this->field_144;
	if(v3 == 6) return &this->field_15C;
	return &this->field_84;
}
int32_t StoneSlabTile::getResource(int32_t a2, Random* a3) {
	if((a2 & 7) == 2) {
		return Tile::woodSlabHalf->blockID;
	} else {
		return Tile::stoneSlabHalf->blockID;
	}
}
int32_t StoneSlabTile::getSpawnResourcesAuxValue(int32_t a2) {
	int32_t result; // r0

	result = a2 & 7;
	if(result == 2) {
		return 0;
	}
	return result;
}
