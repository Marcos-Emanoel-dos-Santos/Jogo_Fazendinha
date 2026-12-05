#include "GameDatabase.hpp"


namespace GameDatabase {
std::optional<PlantType> getPlantForSeed(ItemType item){
    switch(item){
        case ItemType::POTATO_SEED: return PlantType::POTATO;
        default:               return std::nullopt;
    }
}


ItemType getCropItem(PlantType type){
    switch(type){
        case PlantType::POTATO: return ItemType::POTATO;
    }

    return ItemType::POTATO;
}

ItemType getSeedItem(PlantType type){
    switch(type){
        case PlantType::POTATO: return ItemType::POTATO_SEED;
    }

    return ItemType::POTATO_SEED;
}


int getBuyPrice(ItemType item){
    switch(item){
        case ItemType::POTATO_SEED: return 2;
        default:                    return 0;
    }
}


int getSellPrice(ItemType item){
    switch(item){
        case ItemType::POTATO:      return 5;
        case ItemType::POTATO_SEED: return 2;
        default:                    return 0;
    }
}

}

