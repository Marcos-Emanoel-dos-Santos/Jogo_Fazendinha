#include "GameSession.hpp"
#include "GameDatabase.hpp"


GameSession::GameSession(int rows, int cols, int initialCoins)
: farm(rows, cols), player(initialCoins) {
    int initial_plot = ((rows - 1) / 2) * (cols + 1);
    farm.unlockPlot(initial_plot);

    ensureNotSoftLocked();
}


void GameSession::ensureNotSoftLocked(){
    int carrotSeedPrice = GameDatabase::getBuyPrice(ItemType::CARROT_SEED);

    if(player.getCoins() >= carrotSeedPrice) return;
    if(farm.hasAnyCrop()) return;
    if(!player.getInventory().isEmpty()) return;
    
    player.addToInventory(ItemType::CARROT_SEED, 1);
}


SaveData GameSession::createSaveData() const {
    SaveData data;
    data.coins = player.getCoins();

    const auto& inventory = player.getInventory();
    const auto& slots = inventory.getSlots();
    data.inventorySize = static_cast<int>(slots.size());

    for(int i = 0; i < static_cast<int>(slots.size()); i++){
        if(slots[i].has_value()){
            data.slots.push_back({i, slots[i]->type, slots[i]->quantity});
        }
    }

    data.rows = farm.getRows();
    data.cols = farm.getCols();

    const auto& plots = farm.getPlots();
    for(int idx = 0; idx < static_cast<int>(plots.size()); idx++){
        if(!plots[idx].has_value()) continue;

        data.unlockedPlots.push_back(idx);

        const auto& crop = plots[idx]->getCrop();
        if(crop.has_value()){
            data.plots.push_back({
                idx,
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
    for(int idx : data.unlockedPlots){
        farm.unlockPlot(idx);
    }
    for(const auto& plot : data.plots){
        farm.restorePlot(plot.idx, plot.type, plot.stage, plot.elapsedTime);
    }

    if(data.savedAt > 0){
        std::int64_t nowSeconds         = getCurrentUnixTimestamp();
        std::int64_t offlineTimeSeconds = nowSeconds - data.savedAt;

        if(offlineTimeSeconds > 0){
            farm.update(static_cast<float>(offlineTimeSeconds));
        }
    }
}


void GameSession::update(float dt){
    farm.update(dt);
    ensureNotSoftLocked();
}


// Regra do botão esquerdo
bool GameSession::tryInteract(int plotIdx){
    if(plotIdx < 0 || plotIdx >= farm.getTotalPlots()) return false;

    const std::optional<PlantingPlot>& plot = farm.getPlot(plotIdx);
    if(!plot.has_value()) return false;

    if(plot->isEmpty()){
        return tryPlant(plotIdx);
    }
    if(plot->canHarvest()){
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


bool GameSession::tryUproot(int plotIdx) {
    auto uprooted = farm.uproot(plotIdx);
    if (!uprooted.has_value()) return false;

    if (uprooted->cropResultAmount > 0) {
        player.addToInventory(GameDatabase::getCropItem(uprooted->type), uprooted->cropResultAmount);
    }
    if (uprooted->seedResultAmount > 0) {
        player.addToInventory(GameDatabase::getSeedItem(uprooted->type), uprooted->seedResultAmount);
    }
    return true;
}


int GameSession::getNextPlotPrice() const {
    return 1 * farm.getUnlockedPlotsCount();
}

bool GameSession::tryBuyPlot(int idx){
    if(farm.hasPlot(idx)) return false;
    
    int price = getNextPlotPrice();
    if(!player.canAfford(price)) return false;
    if(!farm.unlockPlot(idx)) return false;

    player.spendCoins(price);
    return true;
}


void GameSession::selectSlot(int idx){
    player.selectSlot(idx);
}


bool GameSession::tryBuyItem(ItemType type, int amount){
    if(amount <= 0) return false;

    int itemPrice = GameDatabase::getBuyPrice(type);
    if(itemPrice < 0) return false;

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

