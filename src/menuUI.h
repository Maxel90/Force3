//
// Created by ismail on 11/23/2026.
//

#ifndef FORCE3_MENUUI_H
#define FORCE3_MENUUI_H

#include <SFML/Graphics.hpp>
#include "button.h"
#include "screen.h"
#include "theme.h"

class MenuUI {
private:
    sf::Text titleText;
    Button playButton;
    Button quitButton;

public:
    // Constructeur : on lui donne juste les polices pour créer ses textes et boutons
    MenuUI(const sf::Font& fontBold, const sf::Font& fontsSemiBold);

    void applyTheme();

    // Les 4 fonctions standard de chaque page :
    void handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen);
    void update(const sf::RenderWindow& window);
    void drawShapes(sf::RenderTarget& target);
    void drawTexts(sf::RenderTarget& target);
};

#endif //FORCE3_MENUUI_H