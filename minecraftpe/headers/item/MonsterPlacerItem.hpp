#pragma once
#include <item/Item.hpp>
#include <level/Level.hpp>
#include <entity/MobFactory.hpp>
#include <entity/Mob.hpp>
#include <level/MobSpawner.hpp>
#include <math/Facing.hpp>
#include <tile/Tile.hpp>
#include <entity/Player.hpp>
#include <I18n.hpp>
#include <rendering/TextureAtlasTextureItem.hpp>

struct MonsterPlacerItem: Item
{
	TextureUVCoordinateSet field_48, field_60, field_78, field_90;

	MonsterPlacerItem(int32_t a2) :
			Item(a2) {
		this->setStackedByData(1);
		TextureAtlasTextureItem* texItem = Item::getTextureItem("spawn_egg");
		this->field_48 = *texItem->getUV(0);
		this->field_60 = *texItem->getUV(1);
		this->field_78 = *texItem->getUV(2);
		this->field_90 = *texItem->getUV(3);
		this->maxItemdamage = 0;
	}
	static Mob* spawnMobAt(struct Level* level, int32_t type, float x, float y, float z) {
		Mob* mobb; // r0
		Mob* v12; // r4
		Mob* mob; // r0
		mobb = MobFactory::getStaticTestMob(type, level);
		if (!mobb || mobb->getCreatureBaseType() != 2) {
			return 0;
		}
		mob = MobFactory::CreateMob(type, level);
		v12 = mob;
		if (mob) {
			v12->moveTo(x, y, z, level->random.nextFloat() * 360.0, 0.0);
			MobSpawner::finalizeMobSettings(v12, level, 0.0, 0.0, 0.0);
			v12->playAmbientSound();
			level->addEntity(v12);
		}
		return v12;
	}

	virtual ~MonsterPlacerItem() {
	}
	const virtual TextureUVCoordinateSet* getIcon(int32_t a2, int32_t, bool_t) const {
		switch (a2) {
			case 11: return &this->field_60;
			case 12: return &this->field_78;
			case 13: return &this->field_90;
			default: return &this->field_48;
		}
	}
	virtual bool_t useOn(ItemInstance* item, Player* player, Level* level, int32_t x, int32_t y, int32_t z, int32_t face, float fx, float fy, float fz) {
		if (!level->isClient) {
			int id = level->getTile(x, y, z);
			int xx = x + Facing::STEP_X[face];
			int yy = y + Facing::STEP_Y[face];
			int zz = z + Facing::STEP_Z[face];
			float yo = 0;
			if(face == 1 && id == Tile::fence->blockID) yo = 0.5f;
			int meta = item->getAuxValue();
			if (MonsterPlacerItem::spawnMobAt(level, meta, xx + 0.5f, yy + yo, zz + 0.5f)) {
				if (!player->abilities.instabuild) {
					--item->count;
				}
			}
		}
		return 1;
	}
	virtual std::string getName(const ItemInstance* a3) const {
		return I18n::get(this->getDescriptionId() + ".name") + " " + I18n::get(MobFactory::GetMobNameID(a3->getAuxValue()) + ".name"); //TODO check names
	}

};
