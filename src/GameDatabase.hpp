#pragma once

#include "Item.hpp"
#include "Plant.hpp"
#include <optional>


struct StageYield {
    int seed = 0;
    int crop = 0;
};


struct PlantDef {
    ItemType seedItem;
    ItemType cropItem;
    float timeToSprout;
    float timeToRipe;
    StageYield seedYield;
    StageYield sproutYield;
    StageYield ripeYield;
};



namespace GameDatabase {
    std::optional<PlantType> getPlantForSeed(ItemType item);
    ItemType getCropItem(PlantType type);
    ItemType getSeedItem(PlantType type);
    const PlantDef& getPlantDef(PlantType type);

    int getBuyPrice(ItemType item);
    int getSellPrice(ItemType item);
}

