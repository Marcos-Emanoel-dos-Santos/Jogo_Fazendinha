#pragma once

#include <vector>
#include <optional>
#include "Item.hpp"


class Inventory {
private:
    std::vector<std::optional<ItemStack>> slots;
    int selectedIdx = 0;
    static constexpr int hotbarSize = 10;

public:
    // Criação do objeto
    // Quantidade de slots
    explicit Inventory(int size = 10);

    bool isEmpty() const;

    // Métodos da hotbar
    void selectSlot(int idx);
    int getSelectedIdx() const;
    int getHotbarSize() const;
    const std::optional<ItemStack>& getSelectedItem() const;

    // Inventário completo
    const std::vector<std::optional<ItemStack>>& getSlots() const;

    // Manter item
    bool addItem(ItemType type, int amount);
    int countItem(ItemType type) const;
    bool consumeSelected(int amount = 1);
    bool removeItem(ItemType type, int amount);

    // Métodos de save
    void reset(int newSize);
    bool setSlot(int idx, ItemType type, int qty);
};
