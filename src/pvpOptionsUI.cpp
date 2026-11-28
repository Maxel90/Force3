//
// Created by ismail on 11/23/2026.
//

#include "pvpOptionsUI.h"
#include "text.h"

PvPOptionsUI::PvPOptionsUI(const sf::Font& fontBold, const sf::Font& fontSemiBold)
    : redPlayerInput(
        sf::Vector2f(280.f, 325.f), sf::Vector2f(310.f, 54.f), 14.f,
        "NOM DU JOUEUR ROUGE", "Pseudo du joueur",
        sf::Color(235, 77, 75), fontBold, fontSemiBold
    ),
    bluePlayerInput(
        sf::Vector2f(700.f, 325.f), sf::Vector2f(310.f, 54.f), 14.f,
        "NOM DU JOUEUR BLEU", "Pseudo du joueur",
        sf::Color(52, 152, 219), fontBold, fontSemiBold
    ),
    playButton(
        sf::Vector2f(492.f, 441.f), sf::Vector2f(295.f, 84.f), 18.f,
        "Jouer", fontBold, 30,
        sf::Color(255, 200, 87), sf::Color(229, 165, 57),
        sf::Color(20, 20, 20), sf::Color::White
    ),
    backButton(
        sf::Vector2f(527.f, 550.f), sf::Vector2f(226.f, 73.f), 18.f,
        "Retour", fontSemiBold, 24,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color::White, sf::Color::White
    )
{
    titleText = createText("1 VS 1", fontBold, 96, sf::Color::White, {506.f, 182.f});
}

void PvPOptionsUI::handleEvent(const sf::Event &event, sf::RenderWindow &window, Screen &currentScreen) {
    redPlayerInput.handleEvent(event, window);
    bluePlayerInput.handleEvent(event, window);

    if (playButton.isClicked(event, window)) {
        config.VSmode = 1;
        std::string p1 = redPlayerInput.getValue();
        std::string p2 = bluePlayerInput.getValue();
        config.player1Name = redPlayerInput.getValue();
        config.player2Name = bluePlayerInput.getValue();
        currentScreen = Screen::Game;
    }

    if (backButton.isClicked(event, window)) {
        currentScreen = Screen::SelectMode;
    }
}

void PvPOptionsUI::update(const sf::RenderWindow& window) {
    playButton.update(window);
    backButton.update(window);
}

void PvPOptionsUI::drawShapes(sf::RenderTarget& target) {
    redPlayerInput.drawShape(target);
    bluePlayerInput.drawShape(target);
    playButton.drawShape(target);
    backButton.drawShape(target);
}

void PvPOptionsUI::drawTexts(sf::RenderTarget& target) {
    target.draw(titleText);
    redPlayerInput.drawText(target);
    bluePlayerInput.drawText(target);
    playButton.drawText(target);
    backButton.drawText(target);
}