#include "AssetManager.hpp"


static Texture2D loadPixelTexture(const std::string path){
    if(path.empty()) return Texture2D{};

    Texture2D tex = LoadTexture(path.c_str());
    if(tex.id != 0){
        SetTextureFilter(tex, TEXTURE_FILTER_POINT);
    }

    return tex;
}


void unloadIfValid(Texture2D& tex){
    if(tex.id != 0){
        UnloadTexture(tex);
        tex = Texture2D{};
    }
}


void AssetManager::load(){
    texEmptyPlot = loadPixelTexture("assets/EmptyPlot.png");
    texPlantedPlot = loadPixelTexture("assets/plantedPlantingPlot.png");

    for(const auto& [type, def] : GameDatabase::getAllPlants()){
        plantTextures[type] = {
            loadPixelTexture(def.seedTexturePath),
            loadPixelTexture(def.sproutTexturePath),
            loadPixelTexture(def.ripeTexturePath)
        };
    }

    for(const auto& [type, def] : GameDatabase::getAllItems()){
        itemTextures[type] = loadPixelTexture(def.texturePath);
    }
}


void AssetManager::unload(){
    unloadIfValid(texEmptyPlot);
    unloadIfValid(texPlantedPlot);
    
    for(auto& [type, textures] : plantTextures){
        unloadIfValid(textures.seed);
        unloadIfValid(textures.sprout);
        unloadIfValid(textures.ripe);
    }
    plantTextures.clear();

    for(auto& [type, texture] : itemTextures){
        unloadIfValid(texture);
    }
    itemTextures.clear();
}


Texture2D AssetManager::getEmptyPlot() const {
    return texEmptyPlot;
}


Texture2D AssetManager::getPlantedPlot() const {
    return texPlantedPlot;
}


const PlantTextures* AssetManager::getPlantTextures(PlantType type) const {
    auto it = plantTextures.find(type);
    return (it != plantTextures.end()) ? &it->second : nullptr;
}


const Texture2D* AssetManager::getItemTexture(ItemType type) const {
    auto it = itemTextures.find(type);
    return (it != itemTextures.end()) ? &it->second : nullptr;
}

