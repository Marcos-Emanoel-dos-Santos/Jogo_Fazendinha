#include "Plant.hpp"


Plant::Plant(PlantType type) : type(type) {}

void Plant::update(float dt){
    if(isRipe()) return;

    elapsedTime += dt;

    if(stage == GrowthStage::SEED && elapsedTime >= 3.0f){
        stage = GrowthStage::SPROUT;
    }
    else if(stage == GrowthStage::SPROUT && elapsedTime >= 6.0f){
        stage = GrowthStage::RIPE;
    }
}

HarvestResult Plant::calculateHarvest() const{

    HarvestResult result{type, 0, 0};
    
    switch(stage){
        case GrowthStage::SEED:
            result = {type, 0, 0};
            return result;

        case GrowthStage::SPROUT:
            result = {type, 1, 0};
            return result;

        case GrowthStage::RIPE:
            result = {type, 5, 2};
            return result;
    }

    return result;
}



PlantType   Plant::getType() const {  return type;  }
GrowthStage Plant::getStage()  const {  return stage;  }
bool        Plant::isRipe()  const {  return stage == GrowthStage::RIPE;  }