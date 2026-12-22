#include "Plant.hpp"
#include "GameDatabase.hpp"


Plant::Plant(PlantType type) : type(type) {}
Plant::Plant(PlantType type, GrowthStage stage, float elapsedTime)
: type(type), stage(stage), elapsedTime(elapsedTime) {}


void Plant::update(float dt){
    if(isRipe()) return;

    const PlantDef& def = GameDatabase::getPlantDef(type);
    elapsedTime += dt;

    if(stage == GrowthStage::SEED && elapsedTime >= def.timeToSprout){
        stage = GrowthStage::SPROUT;
    }
    else if(stage == GrowthStage::SPROUT && elapsedTime >= def.timeToRipe){
        stage = GrowthStage::RIPE;
    }
}


HarvestResult Plant::calculateHarvest() const {
    const PlantDef& def = GameDatabase::getPlantDef(type);
    
    switch(stage){
        case GrowthStage::SEED:
            return { type, def.seedYield.crop, def.seedYield.seed };     // crop, seed

        case GrowthStage::SPROUT:
            return { type, def.sproutYield.crop, def.sproutYield.seed }; // crop, seed

        case GrowthStage::RIPE:
            return { type, def.ripeYield.crop, def.ripeYield.seed };     // crop, seed
    }

    return { type, 0, 0 };
}



PlantType   Plant::getType() const {  return type;  }
GrowthStage Plant::getStage()  const {  return stage;  }
float       Plant::getElapsedTime() const {  return elapsedTime;  }
float       Plant::getTotalTime() const {
    const PlantDef& def = GameDatabase::getPlantDef(type);
    return def.timeToRipe;
}
bool        Plant::isRipe()  const {  return stage == GrowthStage::RIPE;  }