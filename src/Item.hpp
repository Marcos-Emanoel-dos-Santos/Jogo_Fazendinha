#pragma once

enum class ItemType {
    CARROT       = 0,
    CARROT_SEED  = 1,
    WHEAT        = 2,
    WHEAT_SEED   = 3,
    PUMPKIN      = 4,
    PUMPKIN_SEED = 5,
    APPLE        = 6,
    APPLE_SEED   = 7
};


struct ItemStack {
    ItemType type;
    int quantity = 1;
};
