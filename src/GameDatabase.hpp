#pragma once

#include "Item.hpp"
#include "Plant.hpp"
#include <vector>
#include <optional>
#include <string>
#include <unordered_map>
#include <algorithm>


struct StageYield {
    int seed = 0;
    int crop = 0;
};


struct ItemDef {
    std::string name;

    int buyPrice  = 0;
    int sellPrice = 0;

    std::string texturePath;
    
    std::optional<PlantType> plantsInto = std::nullopt;
};


struct PlantDef {
    ItemType    seedItem;
    ItemType    cropItem;

    float       timeToSprout;
    float       timeToRipe;

    StageYield  seedYield;
    StageYield  sproutYield;
    StageYield  ripeYield;

    std::string seedTexturePath;
    std::string sproutTexturePath;
    std::string ripeTexturePath;
};



namespace GameDatabase {
    std::optional<PlantType> getPlantForSeed(ItemType item);

    const std::unordered_map<ItemType, ItemDef>& getAllItems();
    const std::unordered_map<PlantType, PlantDef>& getAllPlants();

    std::vector<ItemType> getBuyableItems();
    std::vector<ItemType> getSellableItems();

    const PlantDef& getPlantDef(PlantType type);
    const ItemDef& getItemDef(ItemType type);

    ItemType getCropItem(PlantType type);
    ItemType getSeedItem(PlantType type);

    int getBuyPrice(ItemType type);
    int getSellPrice(ItemType type);
    
}

