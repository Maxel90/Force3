//
// Created by ismail on 11/23/2026.
//

#ifndef FORCE3_PVPOPTIONSUI_H
#define FORCE3_PVPOPTIONSUI_H

#include <SFML/Graphics.hpp>
#include "button.h"
#include "text.h"
#include "screen.h"
#include "theme.h"

class PvPOptionsUI {
private:
    sf::Text titleText;
    TextInput teamAPlayerInput;
    TextInput teamBPlayerInput;

    Button playButton;
    Button backButton;

    GameConfig config;

public:
    PvPOptionsUI(const sf::Font& fontBold, const sf::Font& fontSemiBold);

    void applyTheme();

    void handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen);
    void update(const sf::RenderWindow& window);
    void drawShapes(sf::RenderTarget& target);
    void drawTexts(sf::RenderTarget& target);

    const GameConfig& getConfig() const { return config; }
};

#endif //FORCE3_PVPOPTIONSUI_H