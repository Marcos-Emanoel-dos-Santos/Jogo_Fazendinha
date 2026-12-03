#pragma once

enum class PlantType {
    POTATO
};

enum class GrowthStage {
    SEED,
    SPROUT,
    RIPE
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

    void update(float dt);
    HarvestResult calculateHarvest() const;

    PlantType getType() const;
    GrowthStage getStage() const;
    bool isRipe() const;
};