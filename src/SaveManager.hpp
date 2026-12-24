#pragma once

#include <string>
#include <vector>
#include <optional>
#include "Plant.hpp"
#include "Item.hpp"

struct SavedSlot {
    int idx;
    ItemType type;
    int quantity;
};

struct SavedPlot {
    int idx;
    PlantType type;
    GrowthStage stage;
    float elapsedTime;
};

struct SaveData {
    int coins = 0;
    int inventorySize = 10;
    std::vector<SavedSlot> slots;

    int rows = 4; int cols = 4;
    std::vector<SavedPlot> plots;
    std::vector<int> unlockedPlots;
};


namespace SaveManager {
    bool save(const SaveData& data, const std::string& filepath);
    std::optional<SaveData> load(const std::string& filepath);
}
