#pragma once
#include <entity/particles/Particle.hpp>
#include <math.h>

struct MobFlameParticle: Particle
{
	static std::string FLAME_ATLAS;

	float field_164;
	Entity* entity;
	float xOff, yOff, zOff;
	float field_178;
	MobFlameParticle(Level* level, ParticleType pt, const std::string& a2)
		: Particle(level, pt, a2){
		this->noclip = 1;
		this->bColMul = this->gColMul = this->rColMul = 1;
		this->xOff = this->yOff = this->zOff = 0;
		this->coordMultiplier = -0.25f;
		this->texture = TextureUVCoordinateSet(0.0f, 0.0f, 1.0f, 0.03125f, 16, 512);

	}

	virtual ~MobFlameParticle() {
	}
	virtual void tick() {
		int32_t ticksAlive; // r3
		int32_t maxAliveTime; // r2
		float v4; // s15
		float v5; // s14
		float posZ; // r3
		Entity* entity; // r0
		Entity* v8; // r0
		Entity* v10; // r3
		float xOff; // s14
		float v12; // s15
		float yOff; // s14
		float v14; // s15
		float zOff; // s14
		ticksAlive = this->ticksAlive;
		maxAliveTime = this->maxAliveTime;
		this->ticksAlive = ticksAlive + 1;
		if (ticksAlive >= maxAliveTime) {
			this->remove();
		} else {
			v4 = this->field_178;
			v5 = this->yOff + v4;
			this->prevX = this->posX;
			this->prevY = this->posY;
			posZ = this->posZ;
			this->yOff = v5;
			this->prevZ = posZ;
			entity = this->entity;
			if (entity) {
				if ((float) (entity->fire) < 2.0 || !entity->isAlive() || (v8 = this->entity, v8->isDead)) {
					this->entity = 0;
				} else if (v8->isOnFire()) {
					v10 = this->entity;
					xOff = this->xOff;
					this->field_178 = this->field_178 + (float) ((v10->entityHeight * 0.002));
					v12 = xOff + v10->posX;
					yOff = this->yOff;
					this->posX = v12;
					v14 = yOff + v10->posY;
					zOff = this->zOff;
					this->posY = v14;
					this->posZ = zOff + v10->posZ;
				} else {
					this->entity = 0;
					this->remove();
				}
			} else {
				this->field_178 = v4 + 0.002;
			}
		}
	}
	virtual float getBrightness(float) {
		return 1;
	}
	virtual void init(float a2, float a3, float a4, float a5, float a6, float a7, int32_t a8) {
		this->entity = 0;
		this->maxAliveTime = 25;

		this->motionX *= 0.1f;
		this->motionY *= 0.1f;
		this->motionZ *= 0.1f;
		this->motionX += a5;
		this->motionY += a6;
		this->motionZ += a7;

		this->_scale *= 3.0f;
		this->field_164 = this->_scale;
	}
	virtual void setEntity(Entity* a2) {
		this->entity = a2;
		this->posY += 0.7f;

		float v8 = a2->entityWidth * 0.5;
		float xx = ((this->posX - a2->posX) * v8) + (((Entity::sharedRandom.nextFloat() * 2) - 1.0f) * 0.1f);
		float yy = this->posY - a2->posY;
		float zz = ((this->posZ - a2->posZ) * v8) + (((Entity::sharedRandom.nextFloat() * 2) - 1.0f) * 0.1f);
		if (xx == 0.0) {
			xx = 0.0;
		}
		if (yy == 0.0) {
			yy = 0.0;
		}
		if (zz == 0.0) {
			zz = 0.0;
		}
		this->xOff = xx; //TODO Vec3?
		this->yOff = yy;
		this->zOff = zz;
		this->posX = xx + a2->posX;
		this->posY = yy + a2->posY;
		this->posZ = zz + a2->posZ;
		this->field_178 = (float) ((a2->entityHeight * 0.5f)) * 0.01f;
		this->tick();
	}
	virtual void render(Tesselator& a2, float a3, float a4, float a5, float a6, float a7, float a8) {
		float v12 = floorf(((this->ticksAlive + a3) / this->maxAliveTime) * 32);
		this->texture.minY = v12 * 0.03125f;
		this->texture.maxY = (v12 * 0.03125f) + 0.03125f;
		Particle::render(a2, a3, a4, a5, a6, a7, a8);
	}
};
