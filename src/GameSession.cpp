#include "GameSession.hpp"
#include "GameDatabase.hpp"


GameSession::GameSession(int rows, int cols, int initialCoins)
: farm(rows, cols), player(initialCoins) {
    player.addToInventory(ItemType::CARROT_SEED, 2);
    player.addToInventory(ItemType::WHEAT_SEED, 1);
}


SaveData GameSession::createSaveData() const {
    SaveData data;
    data.coins = player.getCoins();

    const auto& inventory = player.getInventory();
    const auto& slots = inventory.getSlots();

    for(int i = 0; i < static_cast<int>(slots.size()); i++){
        if(slots[i].has_value()){
            data.slots.push_back({i, slots[i]->type, slots[i]->quantity});
        }
    }

    data.rows = farm.getRows();
    data.cols = farm.getCols();

    const auto& plots = farm.getPlots();
    for(int i = 0; i < static_cast<int>(plots.size()); i++){
        const auto& crop = plots[i].getCrop();
        if(crop.has_value()){
            data.plots.push_back({
                i,
                crop->getType(),
                crop->getStage(),
                crop->getElapsedTime()
            });
        }
    }

    return data;
}


void GameSession::loadSaveData(const SaveData& data){
    player.setCoins(data.coins);
    player.resetInventory(data.inventorySize);

    for(const auto& slot : data.slots){
        player.setInventorySlot(slot.idx, slot.type, slot.quantity);
    }

    farm.reset(data.rows, data.cols);
    for(const auto& plot : data.plots){
        farm.restorePlot(plot.idx, plot.type, plot.stage, plot.elapsedTime);
    }

}


void GameSession::update(float dt){
    farm.update(dt);
}


// Regra do botão esquerdo
bool GameSession::tryInteract(int plotIdx){
    if(plotIdx < 0 || plotIdx >= farm.getTotalPlots()) return false;

    const PlantingPlot plot = farm.getPlot(plotIdx);
    if(plot.isEmpty()){
        return tryPlant(plotIdx);
    }
    if(plot.isRipe()){
        return tryHarvest(plotIdx);
    }

    return false;
}


bool GameSession::tryPlant(int plotIdx){
    const auto& selected = player.getSelectedItem();
    if(!selected.has_value()) return false;

    auto plantType = GameDatabase::getPlantForSeed(selected->type);
    if(!plantType.has_value()) return false;

    if(!farm.plant(plotIdx, *plantType)) return false;

    player.consumeSelected(1);
    return true;
}

bool GameSession::tryHarvest(int plotIdx){
    auto harvested = farm.harvest(plotIdx);
    if(!harvested.has_value()) return false;


    if(harvested->cropResultAmount > 0){
        player.addToInventory(GameDatabase::getCropItem(harvested->type), harvested->cropResultAmount);
    }

    if(harvested->seedResultAmount > 0){
        player.addToInventory(GameDatabase::getSeedItem(harvested->type), harvested->seedResultAmount);
    }
    

    return true;
}

void GameSession::selectSlot(int idx){
    player.selectSlot(idx);
}

bool GameSession::trySellSelected(int amount){
    if(amount <= 0) return false;

    const auto& selected = player.getSelectedItem();
    if(!selected.has_value()) return false;

    int itemPrice = GameDatabase::getSellPrice(selected->type);
    if(itemPrice <= 0) return false;

    if(!player.consumeSelected(amount)) return false;

    player.earnCoins(itemPrice * amount);
    return true;
}

bool GameSession::tryBuyItem(ItemType type, int amount){
    if(amount <= 0) return false;

    int itemPrice = GameDatabase::getBuyPrice(type);
    if(itemPrice <= 0) return false;

    int totalPrice = itemPrice * amount;

    if(!player.canAfford(totalPrice)) return false;

    if(!player.addToInventory(type, amount)) return false;

    player.spendCoins(totalPrice);
    return true;
}

bool GameSession::trySellItem(ItemType type, int amount) {
    if (amount <= 0) return false;

    int itemPrice = GameDatabase::getSellPrice(type);
    if (itemPrice <= 0) return false;

    if (!player.removeFromInventory(type, amount)) return false;

    player.earnCoins(itemPrice * amount);
    return true;
}

const Farm& GameSession::getFarm() const {
    return farm;
}

const Player& GameSession::getPlayer() const {
    return player;
}

