#include "MarketRenderer.hpp"

MarketRenderer::MarketRenderer(int screenWidth, int screenHeight)
: screenWidth(screenWidth), screenHeight(screenHeight) {}


Rectangle MarketRenderer::getPanelRect() const {
    float panelWidth  = std::min(static_cast<float>(screenWidth), static_cast<float>(screenWidth * 0.8f));
    float panelHeight = std::min(static_cast<float>(screenHeight), static_cast<float>(screenHeight * 0.8f));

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

Rectangle MarketRenderer::getBuyButtonRect(int rowIdx) const {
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


std::optional<ItemType> MarketRenderer::getBuyItemAt(Vector2 mousePos) const {
    auto items = GameDatabase::getBuyableItems();

    for(int i = 0; i < static_cast<int>(items.size()); i++){
        if(CheckCollisionPointRec(mousePos, getBuyButtonRect(i))){
            return items[i];
        }
    }

    return std::nullopt;
}


void MarketRenderer::draw(const Player& player, const AssetManager& assets) const {
    DrawRectangle(0, 0, screenWidth, screenHeight, Color{0, 0, 0, 140});


    Rectangle panel = getPanelRect();
    DrawRectangleRec(panel, Palette::StaleGray);
    DrawRectangleLinesEx(panel, 3, Palette::MidnightBlack);


    DrawText("Market", static_cast<int>(panel.x + 20), static_cast<int>(panel.y + 16), 24, Palette::OffWhite);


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


    auto items = GameDatabase::getBuyableItems();
    for(int i = 0; i < static_cast<int>(items.size()); i++){
        ItemType type      = items[i];
        const ItemDef& def = GameDatabase::getItemDef(type);
        Rectangle row      = getRowRect(i);

        DrawRectangleRec(row, Palette::WarmYellow);
        DrawRectangleLinesEx(row, 2, Palette::DarkStale);

        Rectangle iconRect{ row.x + 8, row.y + 8, row.height - 16, row.height - 16 };
        if(const Texture2D* tex = assets.getItemTexture(type)){
            RenderUtils::drawTextureInRect(*tex, iconRect);
        }


        int textX = static_cast<int>(iconRect.x + iconRect.width + 12);
        DrawText(def.name.c_str(), textX, static_cast<int>(row.y + 8), 18, Palette::MidnightBlack);
        DrawText(TextFormat("%d coins", def.buyPrice), textX, static_cast<int>(row.y + 30), 14, Palette::DarkStale);


        Rectangle buyBtn = getBuyButtonRect(i);
        bool canBuy      = player.canAfford(def.buyPrice);
        Color btnColor   = canBuy ? Palette::DarkStale : Palette::StaleGray;

        DrawRectangleRec(buyBtn, btnColor);
        DrawRectangleLinesEx(buyBtn, 2, Palette::MidnightBlack);

        const char* buyText = "Buy";
        int buyTextW = MeasureText(buyText, 16);
        DrawText(
            buyText,
            static_cast<int>(buyBtn.x + (buyBtn.width - buyTextW) * 0.5f),
            static_cast<int>(buyBtn.y + (buyBtn.height - 16) * 0.5f),
            16,
            Palette::OffWhite
        );
    }
}

