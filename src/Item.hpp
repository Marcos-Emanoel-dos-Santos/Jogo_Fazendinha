#pragma once

enum class ItemType {
    CARROT = 0,
    CARROT_SEED = 1
};


struct ItemStack {
    ItemType type;
    int quantity = 1;
};
