#include <entity/ItemEntity.hpp>
#include <entity/Player.hpp>
#include <inventory/Inventory.hpp>
#include <level/Level.hpp>
#include <math/Mth.hpp>
#include <nbt/CompoundTag.hpp>
#include <tile/Tile.hpp>
#include <tile/material/Material.hpp>

const int ItemEntity::LIFETIME = 6000;
ItemEntity::ItemEntity(Level* level)
	: Entity(level)
	, despawnCounter(0)
	, delayBeforePickup(0) {
	this->hoverStart = (Mth::random() * Mth::PI)*2;
	this->age = 0;
	this->health = 5;
	this->lifeTime = ItemEntity::LIFETIME;
	this->entityRenderId = ITEM_ENTITY;

	this->setSize(0.25f, 0.25f);
	this->ridingHeight = this->entityHeight * 0.5f;
}
ItemEntity::ItemEntity(Level* level, float x, float y, float z, const ItemInstance& item)
	: Entity(level)
	, itemInstance(item), despawnCounter(0), delayBeforePickup(0) {
	this->hoverStart = (Mth::random() * Mth::PI) * 2;
	this->age = 0;
	this->health = 5;
	this->lifeTime = ItemEntity::LIFETIME;
	this->entityRenderId = ITEM_ENTITY;

	this->setSize(0.25f, 0.25f);
	this->ridingHeight = this->entityHeight * 0.5f;
	this->setPos(x, y, z);
	this->yaw = Mth::random() * 360;
	this->motionX = (Mth::random() * 0.2f) - 0.1f;
	this->motionY = 0.2f;
	this->motionZ = (Mth::random() * 0.2f) - 0.1f;
	this->field_110 = 0;
}
bool_t ItemEntity::checkInTile(float x, float y, float z) {
	int32_t xFloor; // r7
	int32_t yFloor; // r6
	int32_t zFloor; // r5
	float xDiff;	// s16
	bool_t xNeg;	// r10
	bool_t zNeg;	// r11
	int32_t zPos;	// r0
	float v15;		// s15
	int32_t v16;	// r7
	float v17;		// s16
	float yDiff;	// s13
	float v19;		// s13
	float zDiff;	// s14
	float v21;		// s15
	bool_t xPos;	// [sp+4h] [bp-44h]
	bool_t yNeg;	// [sp+8h] [bp-40h]
	bool_t yPos;	// [sp+Ch] [bp-3Ch]

	xFloor = Mth::floor(x);
	yFloor = Mth::floor(y);
	zFloor = Mth::floor(z);
	if(Tile::solid[this->level->getTile(xFloor, yFloor, zFloor)]) {
		xDiff = x - (float)xFloor;
		xNeg = Tile::solid[this->level->getTile(xFloor - 1, yFloor, zFloor)];
		xPos = Tile::solid[this->level->getTile(xFloor + 1, yFloor, zFloor)];
		yNeg = Tile::solid[this->level->getTile(xFloor, yFloor - 1, zFloor)];
		yPos = Tile::solid[this->level->getTile(xFloor, yFloor + 1, zFloor)];
		zNeg = Tile::solid[this->level->getTile(xFloor, yFloor, zFloor - 1)];
		zPos = this->level->getTile(xFloor, yFloor, zFloor + 1);
		if(xNeg || xDiff >= 9999.0) {
			v15 = 9999.0;
			v16 = -1;
		} else {
			v15 = xDiff;
			v16 = 0;
		}
		if(!xPos) {
			v17 = 1.0 - xDiff;
			if(v17 < v15) {
				v15 = v17;
				v16 = 1;
			}
		}
		yDiff = y - (float)yFloor;
		if(!yNeg && yDiff < v15) {
			v15 = y - (float)yFloor;
			v16 = 2;
		}
		if(!yPos) {
			v19 = 1.0 - yDiff;
			if(v19 < v15) {
				v15 = v19;
				v16 = 3;
			}
		}
		zDiff = z - (float)zFloor;
		if(!zNeg && zDiff < v15) {
			v15 = z - (float)zFloor;
			v16 = 4;
		}
		if(!Tile::solid[zPos] && (float)(1.0 - zDiff) < v15) {
			v16 = 5;
		}
		v21 = (float)(Entity::sharedRandom.nextFloat() * 0.2) + 0.1;
		if(!v16) {
			v21 = -v21;
LABEL_24:
			this->motionX = v21;
			return 0;
		}
		if(v16 == 1) {
			goto LABEL_24;
		}
		if(v16 == 2) {
			v21 = -v21;
		} else if(v16 != 3) {
			if(v16 == 4) {
				v21 = -v21;
			} else if(v16 != 5) {
				return 0;
			}
			this->motionZ = v21;
			return 0;
		}
		this->motionY = v21;
	}
	return 0;
}
int32_t ItemEntity::getLifeTime() const{
	return this->lifeTime;
}
ItemEntity::~ItemEntity() {
}
void ItemEntity::tick() {
	Entity::tick();
	if(this->delayBeforePickup > 0) this->delayBeforePickup -= 1;

	this->prevX = this->posX;
	this->prevY = this->posY;
	this->prevZ = this->posZ;
	this->motionY -= 0.04f;

	if(this->level->getMaterial(Mth::floor(this->posX), Mth::floor(this->posY), Mth::floor(this->posZ)) == Material::lava) {
		this->motionY = 0.2f;
		this->motionX = (Entity::sharedRandom.nextFloat() - Entity::sharedRandom.nextFloat()) * 0.2f;
		this->motionZ = (Entity::sharedRandom.nextFloat() - Entity::sharedRandom.nextFloat()) * 0.2f;
		this->level->playSound(this, "random.fizz", 0.4f, (Entity::sharedRandom.nextFloat() * 0.4f) + 2.0f);
	}
	this->checkInTile(this->posX, this->posY, this->posZ);
	this->move(this->motionX, this->motionY, this->motionZ);
	float v23 = 0.98f;
	if(this->onGround) {
		v23 = 0.58800006f;
		int v22 = this->level->getTile(Mth::floor(this->posX), Mth::floor(this->boundingBox.minY) - 1, Mth::floor(this->posZ));
		if(v22 > 0) {
			v23 = Tile::tiles[v22]->slipperiness * 0.98f;
		}
	}

	this->motionX *= v23;
	this->motionY *= 0.98f;
	this->motionZ *= v23;
	if(this->onGround) this->motionY *= -0.5f;

	++this->age;
	++this->despawnCounter;
	if(this->despawnCounter >= this->lifeTime) {
		this->remove();
	}
}
bool_t ItemEntity::isInWater() {
	return this->level->checkAndHandleWater(this->boundingBox, Material::water, this);
}
void ItemEntity::playerTouch(Player* a2) {
	if(!this->level->isClient) {
		int count = this->itemInstance.count;
		if(!this->delayBeforePickup) {
			if(a2->isAlive() && a2->inventory->add(&this->itemInstance)) {
				this->level->playSound(this, "random.pop", 0.3f, (((Entity::sharedRandom.nextFloat() - Entity::sharedRandom.nextFloat()) * 0.7f) + 1) * 2);
				a2->take(this, count);
				this->remove();
			}
		}
	}
}
bool_t ItemEntity::hurt(Entity* a2, int32_t a3) {
	this->markHurt();
	this->health -= a3;
	if(this->health <= 0) this->remove();
	return 0;
}
int32_t ItemEntity::getEntityTypeId() const {
	return 64;
}
bool_t ItemEntity::isItemEntity() {
	return 1;
}
void ItemEntity::burn(int32_t a2) {
	this->hurt(0, a2);
}
void ItemEntity::readAdditionalSaveData(CompoundTag* a2) {
	this->health = a2->getShort("Health") & 0xff;
	this->despawnCounter = a2->getShort("Age");
	this->itemInstance.load(a2->getCompound("Item"));
}
void ItemEntity::addAdditonalSaveData(CompoundTag* a2) {
	a2->putShort("Health", this->health & 0xff);
	a2->putShort("Age", this->despawnCounter);
	a2->putCompound("Item", this->itemInstance.save(new CompoundTag()));
}
