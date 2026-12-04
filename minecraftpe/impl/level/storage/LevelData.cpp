#include <level/storage/LevelData.hpp>
#include <BitStream.h>
#include <entity/Player.hpp>
#include <level/LevelSettings.hpp>
#include <nbt/CompoundTag.hpp>
#include <cpputils.hpp>

LevelData::LevelData(void)
	: field_50(-1)
	, xSpawn(128)
	, ySpawn(64)
	, zSpawn(128)
	, seed(0)
	, time(0)
	, lastPlayed(0)
	, playerTag(0)
	, dimensionID(0)
	, storageVersion(0)
	, generatorVersion(0)
	, gameType(1) {
	this->spawnMobs = 0;
	this->stopTime = 5000;
	//this->sizeOnDisk = 0; //TODO doesnt seem to exist in mcpe
}
LevelData::LevelData(const struct LevelSettings& settings, const std::string& a3, int32_t a4)
	: field_50(-1),
	levelName(a3),
	xSpawn(128), ySpawn(64), zSpawn(128),
	seed(settings.seed),
	time(0),
	lastPlayed(0),
	playerTag(0),
	dimensionID(0),
	generatorVersion(a4 < 0 ? 0 : a4),
	gameType(settings.gameType){
	//this->sizeOnDisk = 0; //TODO doesnt seem to exist in mcpe
	this->spawnMobs = this->gameType == 0 ? 1 : 0;
	this->stopTime = this->gameType == 0 ? -1 : 5000;
}

void LevelData::setPlayerTag(struct CompoundTag* a2) {
	if(this->playerTag) {
		this->playerTag->deleteChildren();
		if(this->playerTag) delete this->playerTag;
		this->playerTag = 0;
	}
	if(a2) {
		this->playerTag = (CompoundTag*)a2->copy();
	}
}
LevelData& LevelData::operator=(const LevelData& a2) {
	if(this != &a2) {
		this->seed = a2.seed;
		this->gameType = a2.gameType;
		this->levelName = a2.levelName;
		this->xSpawn = a2.xSpawn;
		this->ySpawn = a2.ySpawn;
		this->zSpawn = a2.zSpawn;
		this->lastPlayed = a2.lastPlayed;
		this->time = a2.time;
		this->dimensionID = a2.dimensionID;
		this->spawnMobs = a2.spawnMobs;
		this->playerData = a2.playerData;
		this->stopTime = a2.stopTime;
		this->field_50 = a2.field_50;
		this->generatorVersion = a2.generatorVersion;
		this->storageVersion = a2.storageVersion;
		this->setPlayerTag(a2.playerTag);
	}
	return *this;
}
LevelData::LevelData(const LevelData& a2) : playerData(a2.playerData),
	field_50(a2.field_50), levelName(a2.levelName) {
	//this->sizeOnDisk = 0; //TODO doesnt seem to exist in mcpe
	this->seed = a2.seed;
	this->xSpawn = a2.xSpawn;
	this->ySpawn = a2.ySpawn;
	this->zSpawn = a2.zSpawn;
	this->time = a2.time;
	this->lastPlayed = a2.lastPlayed;
	this->playerTag = 0;
	this->dimensionID = a2.dimensionID;
	this->gameType = a2.gameType;
	this->storageVersion = a2.storageVersion;
	this->spawnMobs = a2.spawnMobs;
	this->generatorVersion = a2.generatorVersion;
	this->setPlayerTag(a2.playerTag);
}
LevelData::~LevelData() {
	this->setPlayerTag(0);
}

int32_t LevelData::getSeed() const{
	return this->seed;
}
int32_t LevelData::getXSpawn() const{
	return this->xSpawn;
}
int32_t LevelData::getYSpawn() const{
	return this->ySpawn;
}
int32_t LevelData::getZSpawn() const{
	return this->zSpawn;
}
int32_t LevelData::getTime() const{
	return this->time;
}
int32_t LevelData::getSizeOnDisk() const{
	return this->sizeOnDisk;
}
struct CompoundTag* LevelData::getLoadedPlayerTag() {
	return this->playerTag;
}
void LevelData::setLoadedPlayerTo(struct Player* a2) {
	if(this->field_50 == 1) {
		this->playerData.loadPlayer(a2);
	}
}
int32_t LevelData::getDimension() {
	return this->dimensionID;
}
void LevelData::setSeed(long a2) {
	this->seed = a2;
}
void LevelData::setXSpawn(int32_t x) {
	this->xSpawn = x;
}
void LevelData::setYSpawn(int32_t y) {
	this->ySpawn = y;
}
void LevelData::setZSpawn(int32_t z) {
	this->zSpawn = z;
}
void LevelData::setTime(long a2) {
	this->time = a2;
}
void LevelData::setStopTime(long a2) {
	this->stopTime = a2;
}
void LevelData::setSizeOnDisk(long a2) {
	this->sizeOnDisk = a2;
}
void LevelData::setLoadedPlayerTag(struct CompoundTag* a2) {
	if(this->playerTag) {
		this->playerTag->deleteChildren();
		if(this->playerTag) delete this->playerTag;
		this->playerTag = 0;
	}
	this->playerTag = a2;
}
void LevelData::setDimension(int32_t a2) {
	this->dimensionID = a2;
}
void LevelData::setSpawn(int32_t x, int32_t y, int32_t z) {
	this->xSpawn = x;
	this->ySpawn = y;
	this->zSpawn = z;
}
std::string LevelData::getLevelName() {
	return this->levelName;
}
void LevelData::setLevelName(const std::string& a2) {
	this->levelName = a2;
}
int32_t LevelData::getGeneratorVersion() const{
	return this->generatorVersion;
}
void LevelData::setGeneratorVersion(int32_t a2) {
	this->generatorVersion = a2;
}
int32_t LevelData::getLastPlayed() const{
	return this->lastPlayed;
}
int32_t LevelData::getStorageVersion() const{
	return this->storageVersion;
}
void LevelData::setStorageVersion(int32_t a2) {
	this->storageVersion = a2;
}
int32_t LevelData::getGameType() const{
	return this->gameType;
}
void LevelData::setGameType(int32_t a2) {
	this->gameType = a2;
}
bool_t LevelData::getSpawnMobs() const{
	return this->spawnMobs;
}
void LevelData::setSpawnMobs(bool_t a2) {
	this->spawnMobs = a2;
}
void LevelData::v1_write(RakNet::BitStream& a2) {
	a2.Write<long>(this->seed);
	a2.Write<int32_t>(this->xSpawn);
	a2.Write<int32_t>(this->ySpawn);
	a2.Write<int32_t>(this->zSpawn);
	a2.Write<long>(this->time);
	a2.Write<long>(this->sizeOnDisk);
	a2.Write<int32_t>(getEpochTimeS());
	a2.Write<RakNet::RakString>(this->levelName.c_str());
}
void LevelData::v1_read(RakNet::BitStream& a2, int32_t a3) {
	this->storageVersion = a3;
	a2.Read<long>(this->seed);
	a2.Read<int32_t>(this->xSpawn);
	a2.Read<int32_t>(this->ySpawn);
	a2.Read<int32_t>(this->zSpawn);
	a2.Read<long>(this->time);
	a2.Read<long>(this->sizeOnDisk);
	a2.Read<int32_t>(this->lastPlayed);
	{
		RakNet::RakString s;
		a2.Read<RakNet::RakString>(s);
		this->levelName = s.C_String();
	}
}
void LevelData::getTagData(const CompoundTag* a2) {
	if(a2) {
		this->seed = a2->getLong("RandomSeed");
		this->gameType = a2->getInt("GameType");
		this->xSpawn = a2->getInt("SpawnX");
		this->ySpawn = a2->getInt("SpawnY");
		this->zSpawn = a2->getInt("SpawnZ");
		this->time = a2->getLong("Time");
		this->lastPlayed = a2->getLong("LastPlayed");
		this->sizeOnDisk = a2->getLong("SizeOnDisk");
		this->levelName = a2->getString("LevelName");
		this->storageVersion = a2->getInt("StorageVersion");
		if(this->gameType == 1) {
			if(a2->contains("dayCycleStopTime")) {
				this->stopTime = a2->getLong("dayCycleStopTime");
			}
			if(this->gameType == 1) {
				this->stopTime = 5000;
			} else {
				this->stopTime = -1;
			}
		} else {
			this->stopTime = -1;
		}
SPAWN_MOBS_CHECK:
		if(this->gameType == 1) {
			if(a2->contains("spawnMobs", 1)) {
				this->spawnMobs = a2->getByte("spawnMobs") != 0;
				goto FINALS;
			}
			this->spawnMobs = this->gameType != 1;
		} else {
			this->spawnMobs = 1;
		}
FINALS:
		if(a2->contains("Player", 10)) {
			this->setPlayerTag(a2->getCompound("Player"));
		}
	}
}
LevelData::LevelData(struct CompoundTag* a2) {
	this->sizeOnDisk = 0; //TODO doesnt seem to exist in mcpe
	this->playerTag = 0;
	this->getTagData(a2);
}

void LevelData::setTagData(struct CompoundTag* a2, struct CompoundTag* a3) {
	if(a2){
		a2->putLong("RandomSeed", this->seed);
		a2->putInt("GameType", this->gameType);
		a2->putInt("SpawnX", this->xSpawn);
		a2->putInt("SpawnY", this->ySpawn);
		a2->putInt("SpawnZ", this->zSpawn);
		a2->putLong("Time", this->time);
		a2->putLong("SizeOnDisk", this->sizeOnDisk);
		a2->putLong("LastPlayed", getEpochTimeS());
		a2->putString("LevelName", this->levelName);
		a2->putInt("StorageVersion", this->storageVersion);
		a2->putInt("Platform", 2);
		a2->putInt("dayCycleStopTime", this->stopTime);
		a2->putBoolean("spawnMobs", this->spawnMobs);
		if(a3) a2->put("Player", a3);
	}
}
struct CompoundTag* LevelData::createTag() {
	CompoundTag* v2 = new CompoundTag();
	CompoundTag* pt = this->playerTag ? (CompoundTag*)this->playerTag->copy() : 0;
	this->setTagData(v2, pt);
	return v2;
}
struct CompoundTag* LevelData::createTag(const std::vector<struct Player*>& a2) {
	CompoundTag* v4 = new CompoundTag();
	CompoundTag* v7;
	if(a2.empty()) {
		v7 = 0;
	} else {
		if(a2[0]) {
			v7 = new CompoundTag();
			a2[0]->saveWithoutId(v7);
		}else{
			v7 = 0;
		}
	}
	this->setTagData(v4, v7);
	return v4;
}

