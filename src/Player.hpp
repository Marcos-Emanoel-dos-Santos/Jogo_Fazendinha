#pragma once

#include "Inventory.hpp"

class Player {
private:
    int coins = 0;
    Inventory inventory;

public:
    // Criação do objeto
    // moedas iniciais
    explicit Player(int initialCoins = 0);

    // ECONOMIA
    void earnCoins(int quantity);
    bool spendCoins(int quantity);
    bool canAfford(int quantity) const;
    int  getCoins() const;

    // Métodos de save
    void setCoins(int quantity);

    // INVENTÁRIO
    // Manter inventário
    bool addToInventory(ItemType type, int amount);
    const Inventory& getInventory() const;
    bool consumeSelected(int amount = 1);
    bool removeFromInventory(ItemType type, int amount);

    // Hotbar
    void selectSlot(int idx);
    const std::optional<ItemStack>& getSelectedItem() const; // Está repetido aqui porque GameSession sempre o acessa 

    // Métodos de save
    void resetInventory(int size);
    bool setInventorySlot(int idx, ItemType type, int quantity);
};
