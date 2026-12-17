#pragma once

#include "Plant.hpp"
#include <optional>


class PlantingPlot {
private:
    std::optional<Plant> crop;

public:
    // Criação do objeto
    PlantingPlot() = default;

    // Estado do plot
    bool isEmpty() const;
    const std::optional<Plant>& getCrop() const;

    // Plantio e colheita
    bool plant(PlantType type);
    std::optional<HarvestResult> harvest();
    bool isRipe() const;

    // Métodos de save
    void restoreCrop(PlantType type, GrowthStage stage, float elapsedTime);

    // update
    void update(float dt);
};
