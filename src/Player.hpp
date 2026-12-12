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
    void setCoins(int quantity);
    bool canAfford(int quantity) const;
    void earnCoins(int quantity);
    bool spendCoins(int quantity);


    // Inventário
    bool addToInventory(ItemType type, int amount);
    bool consumeSelected(int amount = 1);
    bool removeFromInventory(ItemType type, int amount);
    void selectSlot(int idx);
    const std::optional<ItemStack>& getSelectedItem() const; // Está repetido aqui porque GameSession sempre o acessa 
    void resetInventory(int size);
    bool setInventorySlot(int idx, ItemType type, int quantity);

    const Inventory& getInventory() const;
};
