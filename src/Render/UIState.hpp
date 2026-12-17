#pragma once

#include <variant>
#include <optional>
#include <unordered_map>
#include "../Item.hpp"


template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;


enum class MarketTab {
    BUY,
    SELL
};

enum class MarketAmountOption {
    X1   = 0,
    X10  = 1,
    X100 = 2,
    MAX  = 3
};

inline MarketAmountOption stepMarketAmount(MarketAmountOption current, int delta){
    constexpr int count = 4;
    int next = (static_cast<int>(current) + delta + count) % count;
    return static_cast<MarketAmountOption>(next);
}

inline const char* marketAmountLabel(MarketAmountOption current){
    switch(current){
        case MarketAmountOption::X1:   return "x1";
        case MarketAmountOption::X10:  return "x10";
        case MarketAmountOption::X100: return "x100";
        case MarketAmountOption::MAX:  return "max.";
    }

    return "x1";
}


struct NoScreen {};
struct MarketScreen {
    MarketTab tab = MarketTab::BUY;
    std::unordered_map<ItemType, MarketAmountOption> itemAmounts;

    MarketAmountOption getAmountOption(ItemType type) const {
        auto it = itemAmounts.find(type);
        return (it != itemAmounts.end()) ? it->second : MarketAmountOption::X1;
    }

    void cycleAmount(ItemType type, int delta){
        itemAmounts[type] = stepMarketAmount(getAmountOption(type), delta);
    }
};
// sem utilidade no momento
struct MillScreen { int plotIdx; };


using UIState = std::variant<NoScreen, MarketScreen, MillScreen>;

