#pragma once
#include <item/Item.hpp>
#include <entity/Player.hpp>
#include <level/Level.hpp>
#include <entity/Arrow.hpp>
#include <inventory/Inventory.hpp>

struct BowItem: Item
{
	TextureUVCoordinateSet textures[3];

	BowItem(int32_t id) :
			Item(id) {
		this->maxStackSize = 1;
		this->setMaxDamage(384);
		int32_t v29 = 0;
		this->field_10 = 0;
		this->field_C = 3;
		do {
			int32_t v31 = v29++;
			this->textures[v31] = this->getTextureUVCoordinateSet("bow_pulling", v31);
		} while (v29 != 3);
	}

	float _getLaunchPower(int32_t a2) const {
		int32_t v2; // r0
		v2 = this->getMaxUseDuration() - a2;
		if ((float) (((float) (((float) (((float) (((float) (v2) / 20.0)) + (float) (((float) (v2) / 20.0)))) + (float) (((float) (((float) (v2) / 20.0)) * (float) (((float) (v2) / 20.0)))))) / 3.0)) <= 1.0) {
			return (float) (((float) (((float) (((float) (v2) / 20.0)) + (float) (((float) (v2) / 20.0)))) + (float) (((float) (((float) (v2) / 20.0)) * (float) (((float) (v2) / 20.0)))))) / 3.0;
		} else {
			return 1.0;
		}
	}

	virtual ~BowItem() {
	}
	const virtual TextureUVCoordinateSet* getIcon(int32_t a2, int32_t a3, bool_t a4) const {
		if (a3) return &this->textures[a3 - 1];

		return &this->iconUV;
	}
	virtual ItemInstance* use(ItemInstance* a2, Level* a3, Player* a4) {
		if (a4->abilities.instabuild || a4->hasResource(Item::arrow->itemID)) {
			a4->startUsingItem(ItemInstance(*a2), this->getMaxUseDuration());
		}
		return a2;
	}
	virtual int32_t getMaxUseDuration() const {
		return 72000;
	}
	virtual int32_t getUseAnimation() const {
		return 4;
	}
	virtual void releaseUsing(ItemInstance* a2, Level* level, Player* player, int32_t a5) {
		float lp = this->_getLaunchPower(a5);
		if(lp < 0.1f) return;
		if (!player->abilities.instabuild) {
			a2->hurtAndBreak(1, player);
			if (a2->count == 0) player->inventory->clearSlot(player->inventory->selectedSlot);
			player->inventory->removeResource(Item::arrow->itemID);
		}

		level->playSound(player, "random.bow", 1, (lp * 0.5f) + (1 / ((Item::random.nextFloat() * 0.4f) + 1.2f)));
		if (!level->isClient) {
			Arrow* v10 = new Arrow(level, player, lp*2);
			if (lp == 1) v10->critical = 1;
			level->addEntity(v10);
		}
	}
	virtual int32_t getAnimationFrameFor(Mob* a2) const {
		int32_t dur = a2->getUseItemDuration();
		if (dur) return (int32_t) ((this->_getLaunchPower(dur) * 0.99f) * this->field_C) + 1;

		return 0;
	}

};
