#pragma once

#include <algorithm>
#include <optional>

enum class PlantType {
    CARROT     = 0,
    WHEAT      = 1,
    PUMPKIN    = 2,
    APPLE_TREE = 3,
};

enum class GrowthStage {
    SEED = 0,
    SPROUT = 1,
    RIPE = 2
};

struct HarvestResult {
    PlantType type;
    int cropResultAmount = 0;
    int seedResultAmount = 0;
};


class Plant {
private:
    PlantType type;
    GrowthStage stage = GrowthStage::SEED;
    float elapsedTime = 0.0f;

public:
    // Criação do objeto
    // Tipo da planta
    explicit Plant(PlantType type);
    // Tipo da planta, estágio, tempo passado (restaurando save)
    explicit Plant(PlantType type, GrowthStage stage, float elapsedTime);


    // Plantio e colheita
    bool isRipe() const;
    bool isPerennial() const;
    int getReadyFruits() const;
    bool canHarvest() const;
    HarvestResult calculateHarvest() const;
    std::optional<HarvestResult> fruitsHarvest();
    float getProgress() const;


    // Tipo da planta
    PlantType getType() const;

    // Estado da planta
    GrowthStage getStage() const;
    float getElapsedTime() const;
    float getTotalTime()   const;

    // update
    void update(float dt);
};