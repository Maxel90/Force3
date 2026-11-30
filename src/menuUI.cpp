//
// Created by ismail on 11/23/2026.
//

#include "menuUI.h"
#include "text.h"

MenuUI::MenuUI(const sf::Font& fontBold, const sf::Font& fontMedium):
    playButton(
        sf::Vector2f(492.f, 380.f), sf::Vector2f(295.f, 84.f), 18.f,
        "Play", fontBold, 32,
        sf::Color(255, 200, 87), sf::Color(229, 165, 47), sf::Color(20, 20, 20), sf::Color::White
    ),
    quitButton(
        sf::Vector2f(527.f, 489.f), sf::Vector2f(226.f, 73.f), 18.f,
        "Quit", fontBold, 32,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40), sf::Color::White, sf::Color::White
    )
{
    titleText = createText("Force 3", fontBold, 128, sf::Color::White, {392.f, 206.f});
    applyTheme();
}

void MenuUI::applyTheme() {
    ThemePalette pal = getThemePalette();
    titleText.setFillColor(pal.textPrimary);
    playButton.setStyle(sf::Color(255, 200, 87), sf::Color(229, 165, 47), sf::Color(20, 20, 20), pal.btnOutline);
    quitButton.setStyle(pal.btnNormalBg, pal.btnHoverBg, pal.btnText, pal.btnOutline);
}

void MenuUI::handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen) {
    if (playButton.isClicked(event, window)) {
        currentScreen = Screen::SelectMode; // Ouvre la page Options !
    }
    if (quitButton.isClicked(event, window)) {
        window.close();
    }
}

void MenuUI::update(const sf::RenderWindow& window) {
    playButton.update(window);
    quitButton.update(window);
}

void MenuUI::drawShapes(sf::RenderTarget& target) {
    playButton.drawShape(target);
    quitButton.drawShape(target);
}

void MenuUI::drawTexts(sf::RenderTarget& target) {
    target.draw(titleText);
    playButton.drawText(target);
    quitButton.drawText(target);
}