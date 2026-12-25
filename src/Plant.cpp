#include "Plant.hpp"
#include "GameDatabase.hpp"


Plant::Plant(PlantType type) : type(type) {}
Plant::Plant(PlantType type, GrowthStage stage, float elapsedTime)
: type(type), stage(stage), elapsedTime(elapsedTime) {}


void Plant::update(float dt){
    if(dt <= 0.0f) return;
    

    const PlantDef& def = GameDatabase::getPlantDef(type);

    if (stage == GrowthStage::RIPE) {
        if (isPerennial()) {
            elapsedTime = std::min(elapsedTime + dt, def.maxFruits * def.timePerFruit);
        }
        return;
    }

    elapsedTime += dt;

    if (elapsedTime >= def.timeToSprout) {
        stage = GrowthStage::SPROUT;
    }
    if (elapsedTime >= def.timeToRipe) {
        stage = GrowthStage::RIPE;

        if (isPerennial()) {
            float overflow = elapsedTime - def.timeToRipe;
            elapsedTime = std::min(overflow, def.maxFruits * def.timePerFruit);
        } else {
            elapsedTime = def.timeToRipe;
        }
    }
    
    return;
}


HarvestResult Plant::calculateHarvest() const {
    const PlantDef& def = GameDatabase::getPlantDef(type);
    
    switch(stage){
        case GrowthStage::SEED:
            return { type, def.seedYield.crop, def.seedYield.seed };     // crop, seed

        case GrowthStage::SPROUT:
            return { type, def.sproutYield.crop, def.sproutYield.seed }; // crop, seed

        case GrowthStage::RIPE:
            return { type, getReadyFruits() + def.ripeYield.crop, def.ripeYield.seed }; // crop, seed
    }

    return { type, 0, 0 };
}


std::optional<HarvestResult> Plant::fruitsHarvest() {
    int readyFruits = getReadyFruits();
    if(readyFruits <= 0) return std::nullopt;

    const PlantDef& def = GameDatabase::getPlantDef(type);
    elapsedTime -= readyFruits * def.timePerFruit;
    if(elapsedTime < 0.0f) elapsedTime = 0.0f;

    return HarvestResult{ type, readyFruits, 0 };
}


float Plant::getProgress() const {
    const PlantDef& def = GameDatabase::getPlantDef(type);

    if (stage != GrowthStage::RIPE) {
        return (def.timeToRipe > 0.0f) ? std::clamp(elapsedTime / def.timeToRipe, 0.0f, 1.0f) : 1.0f;
    }
    if (isPerennial()) {
        float maxFruitTime = def.maxFruits * def.timePerFruit;
        return std::clamp(elapsedTime / maxFruitTime, 0.0f, 1.0f);
    }
    return 1.0f;
}


bool Plant::isPerennial() const {
    const PlantDef& def = GameDatabase::getPlantDef(type);
    return def.maxFruits > 0 && def.timePerFruit > 0.0f;
}


int Plant::getReadyFruits() const {
    if(stage != GrowthStage::RIPE || !isPerennial()) return 0;

    const PlantDef& def = GameDatabase::getPlantDef(type);
    int fruits = static_cast<int>(elapsedTime / def.timePerFruit);

    return std::min(def.maxFruits, fruits);
}


bool Plant::canHarvest() const {
    if(isPerennial()){
        return stage == GrowthStage::RIPE && getReadyFruits() > 0;
    }

    return stage == GrowthStage::RIPE;
}


PlantType   Plant::getType() const {  return type;  }
GrowthStage Plant::getStage()  const {  return stage;  }
float       Plant::getElapsedTime() const {  return elapsedTime;  }
float       Plant::getTotalTime() const {
    const PlantDef& def = GameDatabase::getPlantDef(type);
    return def.timeToRipe;
}
bool        Plant::isRipe()  const {  return stage == GrowthStage::RIPE;  }