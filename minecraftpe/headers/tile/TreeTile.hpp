#pragma once
#include <tile/RotatedPillarTile.hpp>
#include <level/Level.hpp>
#include <tile/material/Material.hpp>

struct TreeTile : RotatedPillarTile{
	TextureUVCoordinateSet field_80, field_98, field_B0, field_C8, field_E0;
	TextureUVCoordinateSet field_F8, field_110, field_128;

	TreeTile(int32_t a2)
		: RotatedPillarTile(a2, Material::wood) {
		TextureAtlasTextureItem* texItem = this->getTextureItem("log");
		this->field_80 = *texItem->getUV(0);
		this->field_98 = *texItem->getUV(1);
		this->field_B0 = *texItem->getUV(2);
		this->field_C8 = *texItem->getUV(3);
		this->field_E0 = *texItem->getUV(4);
		this->field_F8 = *texItem->getUV(5);
		this->field_110 = *texItem->getUV(6);
		this->field_128 = *texItem->getUV(7);
	}

	virtual ~TreeTile() {
	}

	virtual void onRemove(Level* level, int32_t x, int32_t y, int32_t z) {
		if(!level->isClient && level->hasChunksAt(x - 5, y - 5, z - 5, x + 5, y + 5, z + 5)) {
			for(int xPos = -4; xPos != 5; ++xPos) {
				for(int yPos = -4; yPos != 5; ++yPos){
					for(int zPos = -4; zPos != 5; ++zPos) {
						if(level->getTile(xPos + x, yPos + y, zPos + z) == Tile::leaves->blockID) {
							int data = level->getData(xPos + x, yPos + y, zPos + z);
							if((data & 4) == 0) {
								level->setDataNoUpdate(xPos + x, yPos + y, zPos + z, data | 4);
							}
						}
					}
				}
			}
		}
	}
	virtual int32_t getResource(int32_t, Random*) {
		return Tile::treeTrunk->blockID;
	}
	virtual int32_t getResourceCount(Random*) {
		return 1;
	}
	virtual std::string getTypeDescriptionId(int32_t a2) {
		return Tile::WOOD_NAMES[a2 & 7];
	}
	virtual int32_t getSpawnResourcesAuxValue(int32_t a2) {
		return a2 & 3;
	}
	virtual TextureUVCoordinateSet* getDirTexture(int32_t a2, int32_t a3) {
		int v3 = a3 & 3;
		if((unsigned int)a2 <= 1) {
			if(v3 == 1) this->textureUV = this->field_F8;
			else if(v3 == 2) this->textureUV = this->field_C8;
			else if(v3 == 3) this->textureUV = this->field_128;
			else this->textureUV = this->field_98;
		} else {
			if(v3 == 1) this->textureUV = this->field_E0;
			else if(v3 == 2) this->textureUV = this->field_B0;
			else if(v3 == 3) this->textureUV = this->field_110;
			else this->textureUV = this->field_80;
		}
		return &this->textureUV;
	}

};
