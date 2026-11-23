//
// Created by ismail on 11/23/2026.
//

#ifndef FORCE3_OPTIONUI_H
#define FORCE3_OPTIONUI_H

#include <SFML/Graphics.hpp>
#include "button.h"
#include "screen.h"

struct GameConfig {
    bool vsAI = true;      // true = IA vs l'IA, false = 1vIA
    int aiDifficulty = 2;  // 1 = Facile, 2 = Moyen, 3 = Difficile
    bool playTheX = false;  // true = Bleu , False = Rouge
};

class OptionsUI {
private:
    sf::Text titleText;
    sf::Text modeLabel;

    Button mode1vAIButton;
    Button modeAIButton;
    Button playTheBlue;
    Button playTheRed;
    Button startButton;
    Button backButton;

    GameConfig config;
    void refreshSelectionVisuals(); // Met en évidence le bouton sélectionné

public:
    OptionsUI(const sf::Font& fontBold, const sf::Font& fontSemiBold);

    void handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen);
    void update(const sf::RenderWindow& window);
    void drawShapes(sf::RenderTarget& target);
    void drawTexts(sf::RenderTarget& target);

    const GameConfig& getConfig() const { return config; }
};

#endif //FORCE3_OPTIONUI_H
