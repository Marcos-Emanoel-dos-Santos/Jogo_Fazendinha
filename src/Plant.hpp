#pragma once

enum class PlantType {
    CARROT = 0,
    WHEAT =  1,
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
    explicit Plant(PlantType type);
    explicit Plant(PlantType, GrowthStage stage, float elapsedTime);

    void update(float dt);
    HarvestResult calculateHarvest() const;

    PlantType getType() const;
    GrowthStage getStage() const;
    float getElapsedTime() const;
    bool isRipe() const;
};