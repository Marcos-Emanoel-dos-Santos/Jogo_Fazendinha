#pragma once

#include "Item.hpp"
#include <vector>
#include <optional>


class Inventory {
private:
    std::vector<std::optional<ItemStack>> slots;
    int selectedIdx = 0;
    static constexpr int hotbarSize = 10;

public:
    explicit Inventory(int size = 10);

    void selectSlot(int idx);
    int getSelectedIdx() const;
    int getHotbarSize() const;

    const std::optional<ItemStack>& getSelectedItem() const;
    const std::vector<std::optional<ItemStack>>& getSlots() const;

    bool addItem(ItemType type, int amount);
    bool consumeSelected(int amount = 1);
    int countItem(ItemType type) const;
    bool removeItem(ItemType type, int amount);

    void reset(int newSize);
    bool setSlot(int idx, ItemType type, int qty);
    
};
