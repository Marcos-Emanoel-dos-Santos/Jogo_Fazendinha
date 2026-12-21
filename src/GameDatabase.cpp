#include "GameDatabase.hpp"


namespace GameDatabase {

const std::unordered_map<PlantType, PlantDef>& getAllPlants(){
    static const std::unordered_map<PlantType, PlantDef> defs = {
        {
            PlantType::CARROT,
            {
                ItemType::CARROT_SEED, ItemType::CARROT,
                3.0f, 6.0f, {1, 0}, {1, 0}, {0, 2},
                "", "assets/carrot_cropSprout.png", "assets/carrot_cropRipe.png"
            }
        },
        {
            PlantType::WHEAT,
            {
                ItemType::WHEAT_SEED, ItemType::WHEAT,
                5.0f, 12.0f, {1, 0}, {1, 0}, {0, 3},
                "assets/wheat_cropSeed.png", "assets/wheat_cropSprout.png", "assets/wheat_cropRipe.png"
            }
        },
        {
            PlantType::PUMPKIN,
            {
                ItemType::PUMPKIN_SEED, ItemType::PUMPKIN,
                7.0f, 17.0f, {1, 0}, {1, 0}, {0, 2},
                "assets/pumpkin_cropSeed.png", "assets/pumpkin_cropSprout.png", "assets/pumpkin_cropRipe.png"
            }
        },
    };

    return defs;
}


const std::unordered_map<ItemType, ItemDef>& getAllItems(){
    static const std::unordered_map<ItemType, ItemDef> defs = {
        {
            ItemType::CARROT,
            {
                "Carrot",
                0, 4,
                "assets/carrot_item.png",
                std::nullopt
            }
        },
        {
            ItemType::CARROT_SEED,
            {
                "Carrot seed",
                2, 2,
                "assets/carrot_itemSeed.png",
                PlantType::CARROT
            }
        },
        {
            ItemType::WHEAT,
            {
                "Wheat",
                0, 12,
                "assets/wheat_item.png",
                std::nullopt
            }
        },
        {
            ItemType::WHEAT_SEED,
            {
                "Wheat seed",
                6, 6,
                "assets/wheat_itemSeed.png",
                PlantType::WHEAT
            }
        },
        {
            ItemType::PUMPKIN,
            {
                "Pumpkin",
                0, 100,
                "assets/pumpkin_item.png",
                std::nullopt
            }
        },
        {
            ItemType::PUMPKIN_SEED,
            {
                "Pumpkin seed",
                20, 20,
                "assets/pumpkin_itemSeed.png",
                PlantType::PUMPKIN
            }
        },
    };

    return defs;
}


std::vector<ItemType> getBuyableItems(){
    std::vector<ItemType> items;

    for(const auto& [type, def] : getAllItems()){
        if(def.buyPrice > 0){
            items.push_back(type);
        }
    }
    std::sort(items.begin(), items.end(), [](ItemType a, ItemType b){
        return getBuyPrice(a) < getBuyPrice(b);
    });

    return items;
}


std::vector<ItemType> getSellableItems(){
    std::vector<ItemType> items;

    for(const auto& [type, def] : getAllItems()){
        if(def.sellPrice > 0){
            items.push_back(type);
        }
    }
    std::sort(items.begin(), items.end(), [](ItemType a, ItemType b){
        return getSellPrice(a) < getSellPrice(b);
    });

    return items;
}


std::optional<PlantType> getPlantForSeed(ItemType type){  return getItemDef(type).plantsInto;  }
const PlantDef& getPlantDef(PlantType type){  return getAllPlants().at(type);  }
const ItemDef& getItemDef(ItemType type){  return getAllItems().at(type);  }

ItemType getCropItem(PlantType type){  return getPlantDef(type).cropItem;  }
ItemType getSeedItem(PlantType type){  return getPlantDef(type).seedItem;  }

int getBuyPrice(ItemType type){  return getItemDef(type).buyPrice;  }
int getSellPrice(ItemType type){  return getItemDef(type).sellPrice;  }


}

