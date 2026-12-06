#include "GameDatabase.hpp"


namespace GameDatabase {
std::optional<PlantType> getPlantForSeed(ItemType item){
    switch(item){
        case ItemType::CARROT_SEED: return PlantType::CARROT;
        default:               return std::nullopt;
    }
}


ItemType getCropItem(PlantType type){
    switch(type){
        case PlantType::CARROT: return ItemType::CARROT;
    }

    return ItemType::CARROT;
}

ItemType getSeedItem(PlantType type){
    switch(type){
        case PlantType::CARROT: return ItemType::CARROT_SEED;
    }

    return ItemType::CARROT_SEED;
}


int getBuyPrice(ItemType item){
    switch(item){
        case ItemType::CARROT_SEED: return 2;
        default:                    return 0;
    }
}


int getSellPrice(ItemType item){
    switch(item){
        case ItemType::CARROT:      return 5;
        case ItemType::CARROT_SEED: return 2;
        default:                    return 0;
    }
}

}

