#pragma once

#include "Plant.hpp"
#include <optional>


class PlantingPlot {
private:

    std::optional<Plant> crop;


public:
    PlantingPlot() = default;

    bool isEmpty() const;
    bool isRipe() const;
    const std::optional<Plant>& getCrop() const;

    bool plant(PlantType type);
    std::optional<HarvestResult> harvest();
    void update(float dt);
};
