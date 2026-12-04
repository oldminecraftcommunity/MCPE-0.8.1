#pragma once
#include <_types.h>
#include <unordered_set>
#include <util/TilePos.hpp>
#include <util/Random.hpp>

struct Entity;
struct Level;
struct Explosion
{
	float x, y, z, radius;
	std::unordered_set<TilePos> affectedTiles;
	bool setFire;
	Entity* entity;
	Random random;
	Level* level;

	Explosion(Level* level, Entity* e, float x, float y, float z, float r);
	void explode();
	void finalizeExplosion();
};
