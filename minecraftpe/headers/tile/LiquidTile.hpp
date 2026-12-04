#pragma once
#include <tile/Tile.hpp>
#include <rendering/TextureAtlasTextureItem.hpp>
#include <level/Level.hpp>
#include <tile/material/Material.hpp>
#include <math/Mth.hpp>

struct LiquidTile : Tile{
	TextureUVCoordinateSet field_7C, field_94;
	TextureAtlasTextureItem field_AC;

	LiquidTile(int32_t id, const struct Material* mat, const std::string& a4, const std::string& a5) :
			Tile(id, a4, mat) {
		this->field_AC = *this->getTextureItem(a4);
		this->field_7C = this->getTextureUVCoordinateSet(a4, 0);
		this->field_94 = this->getTextureUVCoordinateSet(a5, 0);
		this->replaceable = 1;
	}
	void _trySpreadFire(struct Level*, int32_t, int32_t, int32_t, struct Random*);
	void fizz(struct Level* level, int32_t x, int32_t y, int32_t z) {
		level->playSound(x + 0.5f, y + 0.5f, z + 0.5f, "random.fizz", 0.5f, (level->random.nextFloat() - level->random.nextFloat()) * 0.8f + 2.6f);
		for(int v11 = 0; v11 != 8; ++v11){
			level->addParticle(PT_SMOKE, x + Mth::random(), y + 1.2f, z + Mth::random(), 0, 0, 0, 250);
		}
	}
	int32_t getDepth(struct Level* level, int32_t x, int32_t y, int32_t z) {
		if (level->getMaterial(x, y, z) == this->material) return level->getData(x, y, z);
		return -1;
	}
	Vec3 getFlow(LevelSource* level, int32_t x, int32_t y, int32_t z) {
		int32_t v10; // r11
		int32_t v11; // r10
		int32_t v12; // r9
		int32_t v13; // r0
		Material* v14; // r0
		int32_t v15; // r0
		int32_t v16; // r0
		float v17; // s14
		float v18; // s13
		float v19; // s15
		int32_t v20; // r10
		float v21; // s14
		float v22; // s15
		float v23; // s17
		bool_t v24; // fzf
		float v25; // r1
		float v26; // r2
		int32_t depth; // [sp+Ch] [bp-5Ch]
		Vec3 res = { 0, 0, 0 };
		v10 = 0;
		depth = this->getRenderedDepth(level, x, y, z);
		do {
			if (v10) {
				switch (v10) {
				case 1:
					v12 = z - 1;
					break;
				case 2:
					v11 = x + 1;
					goto LABEL_12;
				case 3:
					v12 = z + 1;
					break;
				default:
					v11 = x;
					goto LABEL_12;
				}
				v11 = x;
				goto LABEL_13;
			}
			v11 = x - 1;
			LABEL_12: v12 = z;
			LABEL_13: v13 = this->getRenderedDepth(level, v11, y, v12);
			if (v13 >= 0) {
				v16 = v13 - depth;
				goto LABEL_18;
			}
			v14 = level->getMaterial(v11, y, v12);
			if (!v14->blocksMotion()) {
				v15 = this->getRenderedDepth(level, v11, y - 1, v12);
				if (v15 >= 0) {
					v16 = v15 + 8 - depth;
					LABEL_18: v17 = res.y + 0.0;
					v18 = (float) ((v16 * (v11 - x))) + res.x;
					v19 = (float) ((v16 * (v12 - z))) + res.z;
					if (v18 == 0.0) {
						v18 = 0.0;
					}
					res.x = v18;
					if (v17 == 0.0) {
						v17 = 0.0;
					}
					res.y = v17;
					if (v19 == 0.0) {
						v19 = 0.0;
					}
					res.z = v19;
				}
			}
			++v10;
		} while (v10 != 4);
		if (level->getData(x, y, z) > 7) {
			if (this->shouldRenderFace(level, x, y, z - 1, 2) || this->shouldRenderFace(level, x, y, z + 1, 3) || this->shouldRenderFace(level, x - 1, y, z, 4) || this->shouldRenderFace(level, x + 1, y, z, 5) || (v20 = y + 1, this->shouldRenderFace(level, x, y + 1, z - 1, 2)) || this->shouldRenderFace(level, x, v20, z + 1, 3) || this->shouldRenderFace(level, x - 1, v20, z, 4) || this->shouldRenderFace(level, x + 1, v20, z, 5)) {
				Vec3 result = res.normalized();
				v21 = result.x + 0.0;
				v22 = result.y - 6.0;
				v23 = result.z + 0.0;
				v24 = (float) ((result.y - 6.0)) == 0.0;
				if ((float) ((result.x + 0.0)) == 0.0) {
					v21 = 0.0;
				}
				res.x = v21;
				if (v24) {
					v22 = 0.0;
				}
				res.y = v22;
				if (v23 == 0.0) {
					v23 = 0.0;
				}
				res.z = v23;
			}
		}
		Vec3 v28 = res.normalized();
		res = v28;
		return res;
	}
	int32_t getRenderedDepth(struct LevelSource* level, int32_t x, int32_t y, int32_t z) {
		if (level->getMaterial(x, y, z) != this->material) return -1;
		int meta = level->getData(x, y, z);
		if (meta > 7) return 0;
		return meta;
	}
	static float getSlopeAngle(LevelSource* level, int32_t x, int32_t y, int32_t z, const struct Material* m) {
		float v10; // s14
		float v9; // s15
		if (m == Material::water) {
			Vec3 a1 = ((LiquidTile*) Tile::water)->getFlow(level, x, y, z);
			v9 = a1.z;
			v10 = a1.x;
		} else {
			v9 = 0;
			v10 = 0;
		}
		if (m == Material::lava) {
			Vec3 a1 = ((LiquidTile*) Tile::lava)->getFlow(level, x, y, z);
			v9 = a1.z;
			v10 = a1.x;
		}
		if (v10 == 0 && v9 == 0) {
			return -1000;
		} else {
			return atan2(v9, v10) - (Mth::PI * 0.5f);
		}
	}
	void updateLiquid(Level* level, int32_t x, int32_t y, int32_t z) {
		Tile* v9; // r3
		int32_t v10; // r0
		if (level->getTile(x, y, z) == this->blockID && this->material == Material::lava && (Material::water == level->getMaterial(x, y, z - 1) || Material::water == level->getMaterial(x, y, z + 1) || Material::water == level->getMaterial(x - 1, y, z) || Material::water == level->getMaterial(x + 1, y, z) || Material::water == level->getMaterial(x, y + 1, z))) {
			v10 = level->getData(x, y, z);
			if (v10) {
				if (v10 > 4) {
					LABEL_12: this->fizz(level, x, y, z);
					return;
				}
				v9 = Tile::stoneBrick;
			} else {
				v9 = Tile::obsidian;
			}
			level->setTile(x, y, z, v9->blockID, 3);
			goto LABEL_12;
		}
	}

	virtual ~LiquidTile() {
	}
	virtual bool_t isCubeShaped() {
		return 0;
	}
	virtual int32_t getRenderShape() {
		return 4;
	}
	virtual float getBrightness(LevelSource* level, int32_t x, int32_t y, int32_t z) {
		float b; // s16
		float bu; // r0
		b = level->getBrightness(x, y, z);
		bu = level->getBrightness(x, y + 1, z);
		if (b > bu) {
			return b;
		}
		return bu;
	}
	virtual bool_t shouldRenderFace(LevelSource* level, int32_t x, int32_t y, int32_t z, int32_t face) {
		Material* mat; // r0
		mat = level->getMaterial(x, y, z);
		if (mat == this->material || mat == Material::ice) {
			return 0;
		}
		if (face == 1) {
			return 1;
		}
		return Tile::shouldRenderFace(level, x, y, z, face);
	}
	virtual TextureUVCoordinateSet* getTexture(int32_t a2) {
		if ((uint32_t) (a2) > 1) {
			return &this->field_94;
		} else {
			return &this->field_7C;
		}
	}
	virtual AABB* getAABB(Level*, int32_t, int32_t, int32_t) {
		return 0;
	}
	virtual bool_t isSolidRender() {
		return 0;
	}
	virtual bool_t isLiquidTile() {
		return 1;
	}
	virtual bool_t mayPick(int32_t a2, bool_t a3) {
		return a3 && a2 == 0;
	}
	virtual int32_t getTickDelay() {
		if (this->material == Material::water) return 5;

		if (this->material == Material::lava) return 30;

		return 0;
	}
	virtual void tick(Level*, int32_t, int32_t, int32_t, Random*) {
	}
	virtual void animateTick(struct Level* level, int32_t x, int32_t y, int32_t z, struct Random* rng) {
		if (this->material == Material::water && rng->nextInt(64) == 0) {
			level->getData(x, y, z);
		}
		if (this->material == Material::lava && level->getMaterial(x, y + 1, z) == Material::air && !level->isSolidRenderTile(x, y + 1, z) && rng->nextInt(100) == 0) {
			level->addParticle(PT_LAVA, x + rng->nextFloat(), y + this->maxY, z + rng->nextFloat(), 0, 0, 0, 0);
		}
	}
	virtual void neighborChanged(Level* level, int32_t x, int32_t y, int32_t z, int32_t, int32_t, int32_t, int32_t) {
		this->updateLiquid(level, x, y, z);
	}
	virtual void onPlace(Level* level, int32_t x, int32_t y, int32_t z) {
		this->updateLiquid(level, x, y, z);
	}
	virtual int32_t getResource(int32_t, Random*) {
		return 0;
	}
	virtual int32_t getResourceCount(Random*) {
		return 0;
	}
	virtual int32_t getRenderLayer() {
		if (this->material == Material::water) return 2;

		return 0;
	}
	virtual void handleEntityInside(Level* level, int32_t x, int32_t y, int32_t z, Entity* ent, Vec3& a7) {
		float yy; // s13
		float v8; // s15
		float zz; // s13
		Vec3 a1 = this->getFlow(level, x, y, z);
		yy = a1.y;
		a7.x = a7.x + (float) ((a1.x * 0.5));
		v8 = a7.y + (float) ((yy * 0.5));
		zz = a1.z;
		a7.y = v8;
		a7.z = a7.z + (float) ((zz * 0.5));
	}
	virtual int32_t getColor(LevelSource*, int32_t, int32_t, int32_t) {
		return 0x999999FF;
	}
	const virtual TextureUVCoordinateSet* getTextureNum(int32_t a2) {
		return this->field_AC.getUV(a2);
	}
};
