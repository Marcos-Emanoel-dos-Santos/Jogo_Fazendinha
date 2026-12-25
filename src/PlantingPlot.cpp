#include "PlantingPlot.hpp"



bool PlantingPlot::isEmpty() const {
    return !crop.has_value();
}

bool PlantingPlot::isRipe() const {
    return !isEmpty() && crop->isRipe();
}

const std::optional<Plant>& PlantingPlot::getCrop() const {
    return crop;
}



bool PlantingPlot::plant(PlantType type){
    if(!isEmpty()) return false;

    crop.emplace(type);
    return true;
}


bool PlantingPlot::canHarvest() const {
    return !isEmpty() && crop->canHarvest();
}


std::optional<HarvestResult> PlantingPlot::harvest() {
    if (isEmpty() || !crop->canHarvest()) return std::nullopt;

    if (crop->isPerennial()) {
        return crop->fruitsHarvest(); // mantém a árvore viva no plot
    }

    HarvestResult result = crop->calculateHarvest();
    crop.reset();
    return result;
}

std::optional<HarvestResult> PlantingPlot::uproot() {
    if (isEmpty()) return std::nullopt;

    HarvestResult result = crop->calculateHarvest();
    crop.reset();
    return result;
}


void PlantingPlot::restoreCrop(PlantType type, GrowthStage stage, float elapsedTime){
    crop.emplace(type, stage, elapsedTime);
}

void PlantingPlot::update(float dt){
    if(crop.has_value()) crop->update(dt);
}
