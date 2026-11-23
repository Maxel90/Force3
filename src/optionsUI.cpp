//
// Created by ismail on 11/23/2026.
//

#include "optionsUI.h"
#include "text.h"

OptionsUI::OptionsUI(const sf::Font& fontBold, const sf::Font& fontSemiBold)
    : mode1vAIButton(
        sf::Vector2f(316.f, 298.f), sf::Vector2f(226.f, 73.f), 15.f,
        "Joueur vs IA", fontSemiBold, 24,
        sf::Color(18, 18, 20,166), sf::Color(35, 35, 40,90),
        sf::Color::White, sf::Color::White
    ),
    modeAIButton(
        sf::Vector2f(738.f, 298.f), sf::Vector2f(226.f, 73.f), 15.f,
        "vs IA", fontSemiBold, 24,
        sf::Color(255, 200, 87), sf::Color(229, 165, 57),
        sf::Color(20, 20, 20), sf::Color::White
    ),
    playTheRed(
    sf::Vector2f(316.f, 396.f), sf::Vector2f(226.f, 73.f), 15.f,
    "Jouer les Rouges", fontSemiBold, 24,
    sf::Color(255, 200, 87), sf::Color(229, 165, 57),
    sf::Color(20, 20, 20), sf::Color::White
    ),
    playTheBlue(
    sf::Vector2f(738.f, 396.f), sf::Vector2f(226.f, 73.f), 15.f,
    "Jouer les Bleus", fontSemiBold, 24,
    sf::Color(255, 18, 20,166), sf::Color(35, 35, 40,90),
    sf::Color::White, sf::Color::White
    ),
    startButton(
        sf::Vector2f(492.f, 494.f), sf::Vector2f(295.f, 84.f), 18.f,
        "Lancer", fontBold, 26,
        sf::Color(255, 200, 87), sf::Color(229, 165, 57),
        sf::Color(20, 20, 20), sf::Color::White
    ),
    backButton(
        sf::Vector2f(527.f, 603.f), sf::Vector2f(226.f, 73.f), 18.f,
        "Retour", fontSemiBold, 24,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color::White, sf::Color::White
    )
{
    titleText = createText("Options", fontBold, 96, sf::Color::White, {437.f, 150.f});
    refreshSelectionVisuals();
}

void OptionsUI::refreshSelectionVisuals() {
    sf::Color activeBg(255, 200, 87), activeHover(229, 165, 57), activeText(20, 20, 20);
    sf::Color idleBg(18, 18, 20,255), idleHover(35, 35, 40,90), idleText = sf::Color::White;

    if (config.vsAI) {
        modeAIButton.setStyle(activeBg, activeHover, activeText, sf::Color::White);
        mode1vAIButton.setStyle(idleBg, idleHover, idleText, sf::Color::White);
    } else {
        mode1vAIButton.setStyle(activeBg, activeHover, activeText, sf::Color::White);
        modeAIButton.setStyle(idleBg, idleHover, idleText, sf::Color::White);
    }

    if (config.playTheX) {
        playTheBlue.setStyle(activeBg, activeHover, activeText, sf::Color::White);
        playTheRed.setStyle(idleBg, idleHover, idleText, sf::Color::White);
    } else {
        playTheRed.setStyle(activeBg, activeHover, activeText, sf::Color::White);
        playTheBlue.setStyle(idleBg, idleHover, idleText, sf::Color::White);
    }
}

void OptionsUI::handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen) {
    if (mode1vAIButton.isClicked(event, window)) {
        config.vsAI = false;
        refreshSelectionVisuals();
    }
    if (modeAIButton.isClicked(event, window)) {
        config.vsAI = true;
        refreshSelectionVisuals();
    }
    if (playTheRed.isClicked(event, window)) {
        config.playTheX = false;
        refreshSelectionVisuals();
    }
    if (playTheBlue.isClicked(event, window)) {
        config.playTheX = true;
        refreshSelectionVisuals();
    }
    if (backButton.isClicked(event, window)) {
        currentScreen = Screen::Menu; // Ferme les options et revient au menu
    }
    if (startButton.isClicked(event, window)) {
        currentScreen = Screen::Game; // Lance le plateau de jeu
    }
}

void OptionsUI::update(const sf::RenderWindow& window) {
    mode1vAIButton.update(window);
    modeAIButton.update(window);
    playTheRed.update(window);
    playTheBlue.update(window);
    startButton.update(window);
    backButton.update(window);
}

void OptionsUI::drawShapes(sf::RenderTarget& target) {
    mode1vAIButton.drawShape(target);
    modeAIButton.drawShape(target);
    playTheRed.drawShape(target);
    playTheBlue.drawShape(target);
    startButton.drawShape(target);
    backButton.drawShape(target);
}

void OptionsUI::drawTexts(sf::RenderTarget& target) {
    target.draw(titleText);
    target.draw(modeLabel);
    mode1vAIButton.drawText(target);
    modeAIButton.drawText(target);
    playTheRed.drawText(target);
    playTheBlue.drawText(target);
    startButton.drawText(target);
    backButton.drawText(target);
}