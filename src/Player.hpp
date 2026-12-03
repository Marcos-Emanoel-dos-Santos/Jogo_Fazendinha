#pragma once


class Player {
private:
    int coins = 0;
public:
    explicit Player(int initialCoins = 0);

    int getCoins() const;
    bool canAfford(int quantity) const;

    void earnCoins(int quantity);
    bool spendCoins(int quantity);
};