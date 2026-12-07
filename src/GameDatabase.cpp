#include "GameDatabase.hpp"
#include <unordered_map>


namespace GameDatabase {
std::optional<PlantType> getPlantForSeed(ItemType item){
    switch(item){
        case ItemType::CARROT_SEED: return PlantType::CARROT;
        case ItemType::WHEAT_SEED:  return PlantType::WHEAT;
        default:               return std::nullopt;
    }
}


ItemType getCropItem(PlantType type){
    return getPlantDef(type).cropItem;
}

ItemType getSeedItem(PlantType type){
    return getPlantDef(type).seedItem;
}


const PlantDef& getPlantDef(PlantType type){
    static const std::unordered_map<PlantType, PlantDef> defs = {
        { PlantType::CARROT, { ItemType::CARROT_SEED, ItemType::CARROT, 3.0f, 6.0f,  {1, 0}, {1, 0}, {0, 2} } },
        { PlantType::WHEAT,  { ItemType::WHEAT_SEED,  ItemType::WHEAT,  5.0f, 12.0f, {1, 0}, {1, 0}, {0, 3} } },
    };

    return defs.at(type);
}


int getBuyPrice(ItemType item){
    switch(item){
        case ItemType::CARROT_SEED: return 2;
        case ItemType::WHEAT_SEED:  return 6;
        default:                    return 0;
    }
}


int getSellPrice(ItemType item){
    switch(item){
        case ItemType::CARROT:      return 4;
        case ItemType::CARROT_SEED: return 2;
        case ItemType::WHEAT:       return 12;
        case ItemType::WHEAT_SEED:  return 6;
        default:                    return 0;
    }
}

}

