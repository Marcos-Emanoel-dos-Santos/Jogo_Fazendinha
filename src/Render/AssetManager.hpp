#pragma once

#include "raylib.h"
#include "../Item.hpp"
#include "../Plant.hpp"
#include "../GameDatabase.hpp"
#include <unordered_map>


struct PlantTextures {
    Texture seed{};
    Texture sprout{};
    Texture ripe{};
};


class AssetManager {
private:
    std::unordered_map<PlantType, PlantTextures> plantTextures;
    std::unordered_map<ItemType, Texture2D> itemTextures;

    Texture2D texEmptyPlot{};
    Texture2D texPlantedPlot{};

public:
    void load();
    void unload();

    Texture2D getEmptyPlot() const;
    Texture2D getPlantedPlot() const;
    const PlantTextures* getPlantTextures(PlantType type) const;
    const Texture2D* getItemTexture(ItemType type) const;
};

