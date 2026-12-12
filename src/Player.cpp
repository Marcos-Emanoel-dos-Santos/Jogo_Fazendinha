#include "Player.hpp"


Player::Player(int initialCoins) : coins(initialCoins > 0 ? initialCoins : 0) {}



int  Player::getCoins() const {  return coins;  }

void Player::setCoins(int quantity){
    coins = quantity > 0 ? quantity : 0;
}

void Player::earnCoins(int quantity){
    if(quantity > 0) coins += quantity;
}


bool Player::canAfford(int quantity) const {
    return quantity >= 0 && coins >= quantity;
}

bool Player::spendCoins(int quantity) {
    if(!canAfford(quantity)) return false;

    coins -= quantity;
    return true;
}

bool Player::addToInventory(ItemType type, int amount){
    return inventory.addItem(type, amount);
}

bool Player::consumeSelected(int amount){
    return inventory.consumeSelected(amount);
}

bool Player::removeFromInventory(ItemType type, int amount) {
    return inventory.removeItem(type, amount);
}

void Player::selectSlot(int idx){
    inventory.selectSlot(idx);
}

const std::optional<ItemStack>& Player::getSelectedItem() const {
    return inventory.getSelectedItem();
}

void Player::resetInventory(int size){
    inventory.reset(size);
}

bool Player::setInventorySlot(int idx, ItemType type, int quantity){
    return inventory.setSlot(idx, type, quantity);
}

const Inventory& Player::getInventory() const {
    return inventory;
}