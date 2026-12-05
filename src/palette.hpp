#pragma once
#include "raylib.h"


namespace Palette {
    // SWEETIE 16 PALETTE

    constexpr Color MidnightBlack = { 26,  28,  44,  255 }; // #1a1c2c
    constexpr Color DeepPlum      = { 93,  39,  93,  255 }; // #5d275d
    constexpr Color CrimsonRed    = { 177, 62,  83,  255 }; // #b13e53
    constexpr Color CoralOrange   = { 239, 125, 87,  255 }; // #ef7d57
    constexpr Color WarmYellow    = { 255, 205, 117, 255 }; // #ffcd75
    constexpr Color LimeGreen     = { 187, 240, 112, 255 }; // #a7f070
    constexpr Color EmeraldGreen  = { 56,  183, 100, 255 }; // #38b764
    constexpr Color DeepTeal      = { 37,  113, 121, 255 }; // #257179
    constexpr Color NavyBlue      = { 41,  54,  111, 255 }; // #29366f
    constexpr Color RoyalBlue     = { 59,  93,  201, 255 }; // #3b5dc9
    constexpr Color SkyBlue       = { 65,  166, 246, 255 }; // #41a6f6
    constexpr Color LightCyan     = { 115, 239, 247, 255 }; // #73eff7
    constexpr Color OffWhite      = { 244, 244, 244, 255 }; // #f4f4f4
    constexpr Color LightStale    = { 148, 176, 194, 255 }; // #94b0c2
    constexpr Color StaleGray     = { 86,  108, 134, 255 }; // #566c86
    constexpr Color DarkStale     = { 51,  60,  87,  255 }; // #333c57


    inline const Color All[] = {
        MidnightBlack, DeepPlum,   CrimsonRed,   CoralOrange,
        WarmYellow,    LimeGreen,  EmeraldGreen, DeepTeal,
        NavyBlue,      RoyalBlue,  SkyBlue,      LightCyan,
        OffWhite,      LightStale, StaleGray,    DarkStale
    };
}
