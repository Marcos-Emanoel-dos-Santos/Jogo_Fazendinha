#pragma once

#include "Item.hpp"
#include <vector>
#include <optional>


class Inventory {
private:
    std::vector<std::optional<ItemStack>> slots;
    int selectedIdx = 0;

public:
    explicit Inventory(int size = 5);

    void selectSlot(int idx);
    int getSelectedIdx() const;

    const std::optional<ItemStack>& getSelectedItem() const;
    const std::vector<std::optional<ItemStack>>& getSlots() const;

    bool addItem(ItemType type, int amount);
    bool consumeSelected(int amount = 1);

};
