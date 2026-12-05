#pragma once

enum class ItemType {
    POTATO_SEED,
    POTATO
};


struct ItemStack {
    ItemType type;
    int quantity = 1;
};
