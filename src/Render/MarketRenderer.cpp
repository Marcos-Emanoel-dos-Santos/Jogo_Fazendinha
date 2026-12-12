#include "MarketRenderer.hpp"

MarketRenderer::MarketRenderer(int screenWidth, int screenHeight)
: screenWidth(screenWidth), screenHeight(screenHeight) {}


Rectangle MarketRenderer::getPanelRect() const {
    float panelWidth  = static_cast<float>(screenWidth * 0.8f);
    float panelHeight = static_cast<float>(screenHeight * 0.8f);

    float x = static_cast<float>(screenWidth - panelWidth) * 0.5f;
    float y = static_cast<float>(screenHeight - panelHeight) * 0.5f;

    return Rectangle{x, y, panelWidth, panelHeight};
}


Rectangle MarketRenderer::getCloseButtonRect() const {
    Rectangle panel = getPanelRect();

    float buttonWidth = 64.0f;
    float buttonHeight = 64.0f;

    float x = panel.x + panel.width - buttonWidth - 8.0f;
    float y = panel.y - 8.0f;

    return Rectangle{x, y, buttonWidth, buttonHeight};
}



Rectangle MarketRenderer::getTabRect(MarketTab tab) const {
    Rectangle panel = getPanelRect();

    float tabWidth  = 84.0f;
    float tabHeight = 32.0f;
    float gap       = 8.0f;
    float startX    = panel.x + 130.0f;
    float y         = panel.y + 12.0f;

    int idx = (tab == MarketTab::BUY) ? 0 : 1;

    return Rectangle{
        startX + idx * (tabWidth + gap),
        y,
        tabWidth,
        tabHeight
    };
}

std::optional<MarketTab> MarketRenderer::getTabAt(Vector2 mousePos) const {
    if (CheckCollisionPointRec(mousePos, getTabRect(MarketTab::BUY))) {
        return MarketTab::BUY;
    }
    if (CheckCollisionPointRec(mousePos, getTabRect(MarketTab::SELL))) {
        return MarketTab::SELL;
    }
    return std::nullopt;
}



Rectangle MarketRenderer::getRowRect(int rowIdx) const {
    Rectangle panel = getPanelRect();

    float paddingX  = 20.0f;
    float headerH   = 60.0f;
    float rowHeight = 60.0f;
    float rowGap    = 8.0f;

    return Rectangle{
        panel.x + paddingX,
        panel.y + headerH + rowIdx * (rowHeight + rowGap),
        panel.width - paddingX * 2.0f,
        rowHeight
    };
}

Rectangle MarketRenderer::getActionButtonRect(int rowIdx) const {
    Rectangle row = getRowRect(rowIdx);

    float btnWidth = 90.0f;
    float btnHeight = 36.0f;
    float margin = 10.0f;

    return Rectangle{
        row.x + row.width - btnWidth - margin,
        row.y + (row.height -  btnHeight) * 0.5f,
        btnWidth,
        btnHeight
    };
}


bool MarketRenderer::isAtCloseButton(Vector2 mousePos) const {
    return CheckCollisionPointRec(mousePos, getCloseButtonRect());
}
bool MarketRenderer::isInsidePanel(Vector2 mousePos) const {
    return CheckCollisionPointRec(mousePos, getPanelRect());
}


std::optional<ItemType> MarketRenderer::getActionItemAt(Vector2 mousePos, const Player& player, MarketTab tab) const {
    auto rows = buildRows(player, tab);

    for(int i = 0; i < static_cast<int>(rows.size()); i++){
        if(CheckCollisionPointRec(mousePos, getActionButtonRect(i))){
            return rows[i].type;
        }
    }

    return std::nullopt;
}


std::vector<MarketRenderer::RowEntry> MarketRenderer::buildRows(const Player& player, MarketTab tab) const {
    std::vector<RowEntry> rows;

    switch(tab){
        case MarketTab::BUY:
            for(ItemType type : GameDatabase::getBuyableItems()){
                const ItemDef& def = GameDatabase::getItemDef(type);
                rows.push_back({
                    type,
                    TextFormat("%d coins", def.buyPrice),
                    "Buy",
                    player.canAfford(def.buyPrice)
                });
            }
            break;

        case MarketTab::SELL:
            for(ItemType type : GameDatabase::getSellableItems()){
                int owned = player.getInventory().countItem(type);
                if(owned == 0) continue;

                const ItemDef& def = GameDatabase::getItemDef(type);
                rows.push_back({
                    type,
                    TextFormat("%d coins (x%d)", def.sellPrice, owned),
                    "Sell",
                    owned > 0
                });
            }
            break;
    }

    return rows;
}


void MarketRenderer::draw(const Player& player, const AssetManager& assets, MarketTab tab) const {
    DrawRectangle(0, 0, screenWidth, screenHeight, Color{0, 0, 0, 140});


    Rectangle panel = getPanelRect();
    DrawRectangleRec(panel, Palette::StaleGray);
    DrawRectangleLinesEx(panel, 3, Palette::MidnightBlack);


    DrawText("Market", static_cast<int>(panel.x + 20), static_cast<int>(panel.y + 16), 24, Palette::OffWhite);


    auto drawTab = [&](MarketTab targetTab, const char* label) {
        Rectangle tabRect = getTabRect(targetTab);
        Color bg = (tab == targetTab) ? Palette::WarmYellow : Palette::DarkStale;
        Color fg = (tab == targetTab) ? Palette::MidnightBlack : Palette::OffWhite;

        DrawRectangleRec(tabRect, bg);
        DrawRectangleLinesEx(tabRect, 2, Palette::MidnightBlack);

        int textW = MeasureText(label, 16);
        DrawText(
            label,
            static_cast<int>(tabRect.x + (tabRect.width - textW) * 0.5f),
            static_cast<int>(tabRect.y + (tabRect.height - 16) * 0.5f),
            16,
            fg
        );
    };
    drawTab(MarketTab::BUY,  "Buy");
    drawTab(MarketTab::SELL, "Sell");


    Rectangle closeBtn = getCloseButtonRect();
    DrawRectangleRec(closeBtn, Palette::CrimsonRed);
    DrawRectangleLinesEx(closeBtn, 2, Palette::MidnightBlack);
    int xWidth = MeasureText("X", 20);
    DrawText(
        "X",
        static_cast<int>(closeBtn.x + (closeBtn.width - xWidth) * 0.5),
        static_cast<int>(closeBtn.y + (closeBtn.height - 20) * 0.5),
        20,
        Palette::OffWhite
    );


    auto rows = buildRows(player, tab);

    if (rows.empty()) { // Só pode estar vazio na aba Sell de qualquer forma
        DrawText("Nothing to sell", static_cast<int>(panel.x + 24), static_cast<int>(panel.y + 80), 18, Palette::OffWhite);
    }

    for(int i = 0; i < static_cast<int>(rows.size()); i++){
        const RowEntry& entry = rows[i];
        const ItemDef& def    = GameDatabase::getItemDef(entry.type);
        Rectangle row         = getRowRect(i);


        DrawRectangleRec(row, Palette::WarmYellow);
        DrawRectangleLinesEx(row, 2, Palette::DarkStale);

        Rectangle iconRect{ row.x + 8, row.y + 8, row.height - 16, row.height - 16 };
        if(const Texture2D* tex = assets.getItemTexture(entry.type)){
            RenderUtils::drawTextureInRect(*tex, iconRect);
        }


        int textX = static_cast<int>(iconRect.x + iconRect.width + 12);
        DrawText(def.name.c_str(), textX, static_cast<int>(row.y + 8), 18, Palette::MidnightBlack);
        DrawText(entry.subtitle.c_str(), textX, static_cast<int>(row.y + 30), 14, Palette::DarkStale);


        Rectangle actionBtn = getActionButtonRect(i);
        Color btnColor   = entry.canExecute ? Palette::EmeraldGreen : Palette::CrimsonRed;

        DrawRectangleRec(actionBtn, btnColor);
        DrawRectangleLinesEx(actionBtn, 2, Palette::MidnightBlack);

        int btnTextW = MeasureText(entry.buttonText, 16);
        DrawText(
            entry.buttonText,
            static_cast<int>(actionBtn.x + (actionBtn.width - btnTextW) * 0.5f),
            static_cast<int>(actionBtn.y + (actionBtn.height - 16) * 0.5f),
            16,
            Palette::OffWhite
        );
    }
}

