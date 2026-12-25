#include "Farm.hpp"

Farm::Farm(int rows, int cols)
    : rows(rows), cols(cols), plots(rows * cols){}

    
bool Farm::isValidIndex(int idx) const {
    return idx >= 0 && idx < static_cast<int>(plots.size());
}


bool Farm::hasPlot(int idx) const {
    return isValidIndex(idx) && plots[idx].has_value();
}


bool Farm::unlockPlot(int idx){
    if(!isValidIndex(idx) || plots[idx].has_value()) return false;

    plots[idx].emplace();
    return true;
}


int Farm::getUnlockedPlotsCount() const {
    int count = 0;
    for(const auto& plot : plots){
        if(plot.has_value()) count++;
    }
    return count;
}


bool Farm::plant(int idx, PlantType type){
    if(!hasPlot(idx)) return false;
    return plots[idx]->plant(type);
}


std::optional<HarvestResult> Farm::harvest(int idx){
    if(!hasPlot(idx)) return std::nullopt;
    return plots[idx]->harvest();
}


std::optional<HarvestResult> Farm::uproot(int idx) {
    if (!hasPlot(idx)) return std::nullopt;
    return plots[idx]->uproot();
}


bool Farm::hasAnyCrop() const {
    for(const auto& plot : plots){
        if(plot.has_value() && !plot->isEmpty()) return true;
    }
    return false;
}


int Farm::getRows()       const {  return rows;  }
int Farm::getCols()       const {  return cols;  }
int Farm::getTotalPlots() const {  return static_cast<int>(plots.size());  }


const std::vector<std::optional<PlantingPlot>>& Farm::getPlots() const {
    return plots;
}


const std::optional<PlantingPlot>& Farm::getPlot(int idx) const {
    return plots[idx];
}


void Farm::restorePlot(int idx, PlantType type, GrowthStage stage, float elapsedTime){
    if(!isValidIndex(idx)) return;
    if(!plots[idx].has_value()) plots[idx].emplace();

    plots[idx]->restoreCrop(type, stage, elapsedTime);
}


void Farm::reset(int newRows, int newCols){
    if(newRows <= 0 || newCols <= 0) return;

    rows = newRows; cols = newCols;
    plots.assign(rows * cols, std::nullopt);
}


void Farm::update(float dt){
    for(auto& plot : plots){
        if(plot.has_value()) plot->update(dt);
    }
}

