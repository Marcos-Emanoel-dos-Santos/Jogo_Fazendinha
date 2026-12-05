#pragma once

#include "PlantingPlot.hpp"
#include <vector>


class Farm {
private:
    int rows;
    int cols;
    std::vector<PlantingPlot> plots;
    bool isValidIndex(int idx) const;

public:
    Farm(int rows, int cols);

    bool plant(int idx, PlantType type);
    std::optional<HarvestResult> harvest(int idx);

    int getRows() const;
    int getCols() const;
    int getTotalPlots() const;
    const std::vector<PlantingPlot>& getPlots() const;
    void restorePlot(int idx, PlantType type, GrowthStage stage, float elapsedTime);
    const PlantingPlot& getPlot(int idx) const;

    void reset(int rows, int cols);
    void update(float dt);
};

