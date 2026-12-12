#pragma once

#include <variant>
#include <optional>


template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;


enum class MarketTab {
    BUY,
    SELL
};

struct NoScreen {};
struct MarketScreen {  MarketTab tab = MarketTab::BUY;  };
// sem utilidade no momento
struct MillScreen { int plotIdx; };


using UIState = std::variant<NoScreen, MarketScreen, MillScreen>;

