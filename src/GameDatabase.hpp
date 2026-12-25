#pragma once

#include <vector>
#include <optional>
#include <string>
#include <unordered_map>
#include <algorithm>
#include "Item.hpp"
#include "Plant.hpp"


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
    int         maxFruits    = 0;
    float       timePerFruit = 0.0f;

    StageYield  seedYield;
    StageYield  sproutYield;
    StageYield  ripeYield;

    std::string seedTexturePath;
    std::string sproutTexturePath;
    std::string ripeTexturePath;
};



namespace GameDatabase {
    // retorna a planta gerada pela semente
    std::optional<PlantType> getPlantForSeed(ItemType item);

    // Getters de todo o vetor
    const std::unordered_map<ItemType, ItemDef>& getAllItems();
    const std::unordered_map<PlantType, PlantDef>& getAllPlants();

    // Getters do que pode ser comprado ou vendido
    std::vector<ItemType> getBuyableItems();
    std::vector<ItemType> getSellableItems();

    // Informação dos itens
    const PlantDef& getPlantDef(PlantType type);
    const ItemDef& getItemDef(ItemType type);

    // Item a partir de planta/semente
    ItemType getCropItem(PlantType type);
    ItemType getSeedItem(PlantType type);

    // Preço de compra ou venda
    int getBuyPrice(ItemType type);
    int getSellPrice(ItemType type);
    
}

