#include "HudRenderer.hpp"



HudRenderer::HudRenderer(int screenWidth, int slotSize, int gap)
: screenWidth(screenWidth), slotSize(slotSize), gap(gap) {}


Rectangle HudRenderer::getHotbarSlotRect(int idx, const Player& player) const {
    int cols = player.getInventory().getHotbarSize();

    int startX = 8;
    int startY = 8;
    int col = idx % cols;

    float x = static_cast<float>(startX + col * (slotSize + gap));
    float y = static_cast<float>(startY);

    return Rectangle{ x, y, static_cast<float>(slotSize), static_cast<float>(slotSize) };
}


void HudRenderer::drawCoins(const Player& player) const {
    const char* qtyCoinsText = TextFormat("Coins: %d", player.getCoins());

    int fontSize = 20;
    int coinTextWidth = MeasureText(qtyCoinsText, fontSize);

    float coinTextX = static_cast<float>(screenWidth - coinTextWidth - 5);
    float coinTextY = static_cast<float>(5);

    DrawText(qtyCoinsText, coinTextX, coinTextY, fontSize, Palette::OffWhite);
}


void HudRenderer::drawHotbar(const Player& player, const AssetManager& assets) const {
    const auto& inventory      = player.getInventory();
    const auto& inventorySlots = inventory.getSlots();
    int         selectedSlot   = inventory.getSelectedIdx();
    int         hotbarCount    = std::min(inventory.getHotbarSize(), static_cast<int>(inventorySlots.size()));

    for(int i = 0; i < hotbarCount; i++){
        Rectangle slotRect = getHotbarSlotRect(i, player);
        bool has_item      = inventorySlots[i].has_value();
        
        Color bgColor = has_item ? Palette::StaleGray : Palette::LightStale;
        DrawRectangleRec(slotRect, bgColor);

        if(has_item){
            Rectangle iconRect{
                slotRect.x + 4,
                slotRect.y + 4,
                slotRect.width - 8,
                slotRect.height - 8
            };

            if(const Texture2D* tex = assets.getItemTexture(inventorySlots[i]->type)){
                RenderUtils::drawTextureInRect(*tex, iconRect);
            }

            const char* qtyItemText = TextFormat("x%d", inventorySlots[i]->quantity);
            int fontSize = 10;
            int itemTextWidth = MeasureText(qtyItemText, fontSize);

            int itemTextX = static_cast<int>(slotRect.x + slotRect.width) - itemTextWidth - 5;
            int itemTextY = static_cast<int>(slotRect.y + slotRect.height) - fontSize - 4;

            DrawText(qtyItemText, itemTextX + 1, itemTextY + 1, fontSize, Palette::MidnightBlack);
            DrawText(qtyItemText, itemTextX, itemTextY, fontSize, Palette::OffWhite);
        }

        Color slotLine = (selectedSlot == i) ? Palette::MidnightBlack : Palette::OffWhite;
        DrawRectangleLinesEx(getHotbarSlotRect(i, player), 3, slotLine);
    }
}


std::optional<int> HudRenderer::getHotbarSlotAt(Vector2 mousePos, const Player& player) const {
    const auto& inventory = player.getInventory();
    int hotbarCount = std::min(inventory.getHotbarSize(), static_cast<int>(inventory.getSlots().size()));

    for(int i = 0; i < hotbarCount; i++){
        if(CheckCollisionPointRec(mousePos, getHotbarSlotRect(i, player))){
            return i;
        }
    }

    return std::nullopt;
}

void HudRenderer::draw(const Player& player, const AssetManager& assets) const {
    drawCoins(player);
    drawHotbar(player, assets);
}

