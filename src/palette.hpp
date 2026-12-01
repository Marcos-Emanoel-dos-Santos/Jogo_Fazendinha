#pragma once
#include "raylib.h"


namespace Palette {
    constexpr Color SkyBlue       = {  37, 179, 203, 255 };  // azul
    constexpr Color White         = { 249, 245, 223, 255 };  // quase branco
    constexpr Color LightGreen    = { 186, 205,   6, 255 };  // verde claro
    constexpr Color DarkGreen     = { 105, 166,  66, 255 };  // verde escuro
    constexpr Color CaramelBrown  = { 150, 108,  68, 255 };  // caramelo marrom
    constexpr Color CaramelYellow = { 243, 190,  98, 255 };  // caramelo amarelo
    constexpr Color DarkBrown     = { 175, 107,  82, 255 };  // marrom escuro
    constexpr Color LightBrown    = { 255, 199, 147, 255 };  // marrom claro


    inline const Color All[] = {
        SkyBlue,      White,         LightGreen, DarkGreen,
        CaramelBrown, CaramelYellow, DarkBrown,  LightBrown
    };
}
