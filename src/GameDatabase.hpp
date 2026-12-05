#pragma once

#include "Item.hpp"
#include "Plant.hpp"
#include <optional>


namespace GameDatabase {
    std::optional<PlantType> getPlantForSeed(ItemType item);
    ItemType getCropItem(PlantType type);
    ItemType getSeedItem(PlantType type);

    int getBuyPrice(ItemType item);
    int getSellPrice(ItemType item);
}

