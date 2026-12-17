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


Rectangle MarketRenderer::getUpArrowRect(int rowIdx) const {
    Rectangle row       = getRowRect(rowIdx);
    Rectangle actionBtn = getActionButtonRect(rowIdx);

    float selectorWidth = 52.0f;
    float gap           = 10.0f;
    float arrowHeight   = 16.0f;

    return Rectangle{
        actionBtn.x - selectorWidth - gap,
        row.y + 4.0f,
        selectorWidth,
        arrowHeight
    };
}


Rectangle MarketRenderer::getAmountTextRect(int rowIdx) const {
    Rectangle upArrow = getUpArrowRect(rowIdx);

    return Rectangle{
        upArrow.x,
        upArrow.y + upArrow.height,
        upArrow.width,
        20.0f
    };
}


Rectangle MarketRenderer::getDownArrowRect(int rowIdx) const {
    Rectangle textRect = getAmountTextRect(rowIdx);

    return Rectangle{
        textRect.x,
        textRect.y + textRect.height,
        textRect.width,
        16.0f
    };
}


bool MarketRenderer::isAtCloseButton(Vector2 mousePos) const {
    return CheckCollisionPointRec(mousePos, getCloseButtonRect());
}
bool MarketRenderer::isInsidePanel(Vector2 mousePos) const {
    return CheckCollisionPointRec(mousePos, getPanelRect());
}


std::optional<MarketArrowHit> MarketRenderer::getAmountArrowAt(
    Vector2 mousePos,
    const Player& player,
    const MarketScreen& market
) const {
    auto rows = buildRows(player, market);

    for (int i = 0; i < static_cast<int>(rows.size()); i++) {
        if (CheckCollisionPointRec(mousePos, getUpArrowRect(i))) {
            return MarketArrowHit{rows[i].type, +1};
        }
        if (CheckCollisionPointRec(mousePos, getDownArrowRect(i))) {
            return MarketArrowHit{rows[i].type, -1};
        }
    }

    return std::nullopt;
}


std::optional<ItemType> MarketRenderer::getActionItemAt(Vector2 mousePos, const Player& player, const MarketScreen& market) const {
    auto rows = buildRows(player, market);

    for(int i = 0; i < static_cast<int>(rows.size()); i++){
        if(CheckCollisionPointRec(mousePos, getActionButtonRect(i))){
            return rows[i].type;
        }
    }

    return std::nullopt;
}


std::vector<MarketRenderer::RowEntry> MarketRenderer::buildRows(
    const Player& player,
    const MarketScreen& market
) const {
    std::vector<RowEntry> rows;

    switch (market.tab) {
        case MarketTab::BUY:
            for (ItemType type : GameDatabase::getBuyableItems()) {
                const ItemDef& def     = GameDatabase::getItemDef(type);
                MarketAmountOption opt = market.getAmountOption(type);
                int qty                = resolveMarketQuantity(player, MarketTab::BUY, type, opt);

                std::string subtitle = (opt == MarketAmountOption::MAX)
                    ? TextFormat("%d coins (x%d)", def.buyPrice * qty, qty)
                    : TextFormat("%d coins", def.buyPrice * qty);

                bool canBuy = (qty > 0) && player.canAfford(def.buyPrice * qty);

                rows.push_back({
                    type,
                    subtitle,
                    marketAmountLabel(opt),
                    "Buy",
                    canBuy
                });
            }
            break;

        case MarketTab::SELL:
            for (ItemType type : GameDatabase::getSellableItems()) {
                int owned = player.getInventory().countItem(type);
                if (owned == 0) continue;

                const ItemDef& def     = GameDatabase::getItemDef(type);
                MarketAmountOption opt = market.getAmountOption(type);
                int qty                = resolveMarketQuantity(player, MarketTab::SELL, type, opt);

                std::string subtitle = TextFormat("%d coins (have %d)", def.sellPrice * qty, owned);
                bool canSell = (qty > 0) && (owned >= qty);

                rows.push_back({
                    type,
                    subtitle,
                    marketAmountLabel(opt),
                    "Sell",
                    canSell
                });
            }
            break;
    }

    return rows;
}


void MarketRenderer::draw(const Player& player, const AssetManager& assets, const MarketScreen& market) const {
    DrawRectangle(0, 0, screenWidth, screenHeight, Color{0, 0, 0, 140});

    Rectangle panel = getPanelRect();
    DrawRectangleRec(panel, Palette::StaleGray);
    DrawRectangleLinesEx(panel, 3, Palette::MidnightBlack);

    DrawText("Market", static_cast<int>(panel.x + 20), static_cast<int>(panel.y + 16), 24, Palette::OffWhite);

    auto drawTab = [&](MarketTab targetTab, const char* label) {
        Rectangle tabRect = getTabRect(targetTab);
        Color bg = (market.tab == targetTab) ? Palette::WarmYellow : Palette::DarkStale;
        Color fg = (market.tab == targetTab) ? Palette::MidnightBlack : Palette::OffWhite;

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
        static_cast<int>(closeBtn.x + (closeBtn.width - xWidth) * 0.5f),
        static_cast<int>(closeBtn.y + (closeBtn.height - 20) * 0.5f),
        20,
        Palette::OffWhite
    );

    auto rows = buildRows(player, market);

    if (rows.empty()) {
        DrawText("Nothing to sell", static_cast<int>(panel.x + 24), static_cast<int>(panel.y + 80), 18, Palette::OffWhite);
    }

    for (int i = 0; i < static_cast<int>(rows.size()); i++) {
        const RowEntry& entry = rows[i];
        const ItemDef& def    = GameDatabase::getItemDef(entry.type);
        Rectangle row         = getRowRect(i);

        DrawRectangleRec(row, Palette::WarmYellow);
        DrawRectangleLinesEx(row, 2, Palette::DarkStale);

        Rectangle iconRect{ row.x + 8, row.y + 8, row.height - 16, row.height - 16 };
        if (const Texture2D* tex = assets.getItemTexture(entry.type)) {
            RenderUtils::drawTextureInRect(*tex, iconRect);
        }

        int textX = static_cast<int>(iconRect.x + iconRect.width + 12);
        DrawText(def.name.c_str(), textX, static_cast<int>(row.y + 8), 18, Palette::MidnightBlack);
        DrawText(entry.subtitle.c_str(), textX, static_cast<int>(row.y + 30), 14, Palette::DarkStale);

        // Seta para cima
        Rectangle upRect = getUpArrowRect(i);
        DrawRectangleRec(upRect, Palette::DarkStale);
        DrawRectangleLinesEx(upRect, 1, Palette::MidnightBlack);
        DrawTriangle(
            Vector2{ upRect.x + upRect.width * 0.5f, upRect.y + 3.0f },
            Vector2{ upRect.x + upRect.width * 0.5f - 6.0f, upRect.y + upRect.height - 3.0f },
            Vector2{ upRect.x + upRect.width * 0.5f + 6.0f, upRect.y + upRect.height - 3.0f },
            Palette::OffWhite
        );

        // Texto da quantidade no meio (x1, x10, x100, Max)
        Rectangle amtRect = getAmountTextRect(i);
        int amtFontSize   = 14;
        int amtTextW      = MeasureText(entry.amountLabel.c_str(), amtFontSize);
        DrawText(
            entry.amountLabel.c_str(),
            static_cast<int>(amtRect.x + (amtRect.width - amtTextW) * 0.5f),
            static_cast<int>(amtRect.y + (amtRect.height - amtFontSize) * 0.5f),
            amtFontSize,
            Palette::MidnightBlack
        );

        // Seta para baixo
        Rectangle downRect = getDownArrowRect(i);
        DrawRectangleRec(downRect, Palette::DarkStale);
        DrawRectangleLinesEx(downRect, 1, Palette::MidnightBlack);
        DrawTriangle(
            Vector2{ downRect.x + downRect.width * 0.5f - 6.0f, downRect.y + 3.0f },
            Vector2{ downRect.x + downRect.width * 0.5f, downRect.y + downRect.height - 3.0f },
            Vector2{ downRect.x + downRect.width * 0.5f + 6.0f, downRect.y + 3.0f },
            Palette::OffWhite
        );

        // Botão Buy / Sell
        Rectangle actionBtn = getActionButtonRect(i);
        Color btnColor      = entry.canExecute ? Palette::EmeraldGreen : Palette::CrimsonRed;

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

