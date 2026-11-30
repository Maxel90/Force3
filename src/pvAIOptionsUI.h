//
// Created by ismail on 11/23/2026.
//

#ifndef FORCE3_PVAIOPTIONSUI_H
#define FORCE3_PVAIOPTIONSUI_H

#include <SFML/Graphics.hpp>
#include "button.h"
#include "screen.h"
#include "theme.h"

class PvAIOptionsUI {
private:
    sf::Text titleText;
    sf::Text modeLabel;

    Button EasyMode;
    Button MediumMode;
    Button HardMode;

    Button PlayTheTeamA;
    Button PlayTheTeamB;

    Button playButton;
    Button backButton;

    GameConfig config;
    void refreshSelectionVisuals(); // Met en évidence le bouton sélectionné

public:
    PvAIOptionsUI(const sf::Font& fontBold, const sf::Font& fontSemiBold);

    void applyTheme();

    void handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen);
    void update(const sf::RenderWindow& window);
    void drawShapes(sf::RenderTarget& target);
    void drawTexts(sf::RenderTarget& target);

    const GameConfig& getConfig() const { return config; }
};

#endif //FORCE3_PVAIOPTIONSUI_H