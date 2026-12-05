#pragma once

#include "Inventory.hpp"

class Player {
private:
    int coins = 0;
    Inventory inventory;

public:
    explicit Player(int initialCoins = 0);

    // Economia
    int  getCoins() const;
    bool canAfford(int quantity) const;
    void earnCoins(int quantity);
    bool spendCoins(int quantity);


    // Inventário
    bool addToInventory(ItemType type, int amount);
    bool consumeSelected(int amount = 1);
    void selectSlot(int idx);
    const std::optional<ItemStack>& getSelectedItem() const; // Está repetido aqui porque GameSession sempre o acessa 

    const Inventory& getInventory() const;
};
