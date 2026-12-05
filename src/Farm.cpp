#include "Farm.hpp"

Farm::Farm(int rows, int cols)
    : rows(rows), cols(cols), plots(rows * cols){}

    
bool Farm::isValidIndex(int idx) const {
    return idx >= 0 && idx < static_cast<int>(plots.size());
}


bool Farm::plant(int idx, PlantType type){
    if(!isValidIndex(idx)) return false;
    return plots[idx].plant(type);
}


std::optional<HarvestResult> Farm::harvest(int idx){
    if(!isValidIndex(idx)) return std::nullopt;
    return plots[idx].harvest();
}


int Farm::getRows()       const {  return rows;  }
int Farm::getCols()       const {  return cols;  }
int Farm::getTotalPlots() const {  return static_cast<int>(plots.size());  }


const std::vector<PlantingPlot>& Farm::getPlots() const {
    return plots;
}


const PlantingPlot& Farm::getPlot(int idx) const {
    return plots[idx];
}


void Farm::restorePlot(int idx, PlantType type, GrowthStage stage, float elapsedTime){
    if(!isValidIndex(idx)) return;
    plots[idx].restoreCrop(type, stage, elapsedTime);
}


void Farm::reset(int newRows, int newCols){
    if(newRows <= 0 || newCols <= 0) return;

    rows = newRows; cols = newCols;
    plots.assign(rows * cols, PlantingPlot{});
}


void Farm::update(float dt){
    for(PlantingPlot& plot : plots){
        plot.update(dt);
    }
}

