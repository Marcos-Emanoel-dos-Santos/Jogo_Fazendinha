#pragma once

#include "PlantingPlot.hpp"
#include <vector>
#include <optional>


class Farm {
private:
    int rows;
    int cols;
    std::vector<std::optional<PlantingPlot>> plots;

    // Verificação de índice para acesso aos plots
    bool isValidIndex(int idx) const;

public:
    // Criação do objeto
    // Número de linhas e colunas
    Farm(int rows, int cols);


    // Desbloqueio dos plots
    bool hasPlot(int idx) const;
    bool unlockPlot(int idx);
    int getUnlockedPlotsCount() const;


    // Plantio e colheita
    bool plant(int idx, PlantType type);
    std::optional<HarvestResult> harvest(int idx);
    std::optional<HarvestResult> uproot(int idx);
    bool hasAnyCrop() const;


    // Getters dos plots
    int getRows() const;
    int getCols() const;
    int getTotalPlots() const;
    const std::vector<std::optional<PlantingPlot>>& getPlots() const;
    const std::optional<PlantingPlot>& getPlot(int idx) const;


    // Métodos do save
    void restorePlot(int idx, PlantType type, GrowthStage stage, float elapsedTime);
    void reset(int rows, int cols);

    // update
    void update(float dt);
};

