#pragma once

enum class ItemType {
    POTATO = 0,
    POTATO_SEED = 1
};


struct ItemStack {
    ItemType type;
    int quantity = 1;
};
