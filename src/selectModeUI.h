//
// Created by ismail on 11/23/2026.
//

#ifndef FORCE3_SELECTMODEUI_H
#define FORCE3_SELECTMODEUI_H

#include <SFML/Graphics.hpp>
#include "button.h"
#include "screen.h"
#include "theme.h"

class SelectModeUI {
private:
    sf::Text titleText;
    sf::Text modeLabel;

    Button mode1v1Button;
    Button mode1vAIButton;
    Button modeAIButton;

    Button selectButton;
    Button backButton;

    GameConfig config;
    void refreshSelectionVisuals(); // Met en évidence le bouton sélectionné

public:
    SelectModeUI(const sf::Font& fontBold, const sf::Font& fontSemiBold);

    void applyTheme();

    void handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen);
    void update(const sf::RenderWindow& window);
    void drawShapes(sf::RenderTarget& target);
    void drawTexts(sf::RenderTarget& target);

    const GameConfig& getConfig() const { return config; }
};

#endif //FORCE3_SELECTMODEUI_H