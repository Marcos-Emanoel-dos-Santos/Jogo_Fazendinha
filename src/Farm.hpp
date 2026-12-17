#pragma once

#include <vector>
#include "PlantingPlot.hpp"


class Farm {
private:
    int rows;
    int cols;
    std::vector<PlantingPlot> plots;

    // Verificação de índice para acesso aos plots
    bool isValidIndex(int idx) const;

public:
    // Criação do objeto
    // Número de linhas e colunas
    Farm(int rows, int cols);

    // Plantio e colheita
    bool plant(int idx, PlantType type);
    std::optional<HarvestResult> harvest(int idx);

    // Getters dos plots
    int getRows() const;
    int getCols() const;
    int getTotalPlots() const;
    const std::vector<PlantingPlot>& getPlots() const;
    const PlantingPlot& getPlot(int idx) const;

    // Métodos do save
    void restorePlot(int idx, PlantType type, GrowthStage stage, float elapsedTime);
    void reset(int rows, int cols);

    // update
    void update(float dt);
};

