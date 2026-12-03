#include "Player.hpp"


Player::Player(int initialCoins) : coins(initialCoins > 0 ? initialCoins : 0) {}



int  Player::getCoins() const {  return coins;  }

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
