#include "Inventory.hpp"

Inventory::Inventory(int size) : slots(size > 0 ? size : 1) {}


bool Inventory::isEmpty() const {
    for(const auto& slot : slots){
        if(slot.has_value()){
            return false;
        }
    }
    return true;
}


void Inventory::selectSlot(int idx){
    if(idx >= 0 && idx < static_cast<int>(slots.size())){
        selectedIdx = idx;
    }
}

int Inventory::getSelectedIdx() const {
    return selectedIdx;
}

int Inventory::getHotbarSize() const { 
    return hotbarSize;
}

const std::optional<ItemStack>& Inventory::getSelectedItem() const {
    return slots[selectedIdx];
}

const std::vector<std::optional<ItemStack>>& Inventory::getSlots() const {
    return slots;
}


// Não checa se está cheio (ainda)
bool Inventory::addItem(ItemType type, int amount){
    if(amount <= 0) return false;


    int empty_space = -1;
    for(int i = 0; i < static_cast<int>(slots.size()); i++){
        if(slots[i].has_value() && slots[i]->type == type){
            slots[i].value().quantity += amount;
            return true;
        }
        else if(!slots[i].has_value() && empty_space == -1) empty_space = i;
    }

    if(empty_space != -1){
        slots[empty_space] = ItemStack{type, amount};
        return true;
    }

    return false;
}

bool Inventory::consumeSelected(int amount){
    if(amount <= 0) return false;

    auto& slot = slots[selectedIdx];
    if(!slot.has_value() || slot->quantity < amount){
        return false;
    }

    slot->quantity -= amount;
    if(slot->quantity == 0) slot.reset();

    return true;
}


int Inventory::countItem(ItemType type) const {
    int count = 0;

    for(auto& slot : slots){
        if(slot.has_value() && type == slot->type){
            count += slot->quantity;
        }
    }

    return count;
}


bool Inventory::removeItem(ItemType type, int amount) {
    if (amount <= 0 || countItem(type) < amount) return false;

    int remaining = amount;
    for (auto& slot : slots) {
        if (!slot.has_value() || slot->type != type) continue;

        if (slot->quantity > remaining) {
            slot->quantity -= remaining;
            return true;
        }

        remaining -= slot->quantity;
        slot.reset();
        if (remaining == 0) return true;
    }

    return true;
}


void Inventory::reset(int newSize){
    slots.assign(newSize > 0 ? newSize : 1, std::nullopt);
    selectedIdx = 0;
}


bool Inventory::setSlot(int idx, ItemType type, int qty){
    if(idx < 0 || idx >= static_cast<int>(slots.size()) || qty <= 0) return false;

    slots[idx] = ItemStack{type, qty};
    return true;
}
