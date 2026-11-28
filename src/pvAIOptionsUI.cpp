//
// Created by ismail on 11/23/2026.
//

#include "pvAIOptionsUI.h"
#include "text.h"

PvAIOptionsUI::PvAIOptionsUI(const sf::Font& fontBold, const sf::Font& fontSemiBold)
    : EasyMode(
        sf::Vector2f(276.f, 245.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA facile", fontSemiBold, 24,
        sf::Color(255, 200, 87), sf::Color(229, 165, 57),
        sf::Color::White, sf::Color::White
    ),
    MediumMode(
        sf::Vector2f(527.f, 245.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA moyenne", fontSemiBold, 24,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color::White, sf::Color::White
    ),
    HardMode(
        sf::Vector2f(778.f, 245.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA difficile", fontSemiBold, 24,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color(20, 20, 20), sf::Color::White
    ),
    PlayTheRed(
        sf::Vector2f(276.f, 343.f), sf::Vector2f(226.f, 73.f), 18.f,
        "Jouer les Rouges", fontSemiBold, 24,
        sf::Color(18, 18, 20), sf::Color(229, 165, 57),
        sf::Color::White, sf::Color::White
    ),
    PlayTheBlue(
        sf::Vector2f(778.f, 343.f), sf::Vector2f(226.f, 73.f), 18.f,
        "Jouer les Bleus", fontSemiBold, 24,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color::White, sf::Color::White
    ),
    playButton(
        sf::Vector2f(492.f, 441.f), sf::Vector2f(295.f, 84.f), 18.f,
        "Jouer", fontBold, 40,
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
    titleText = createText("Joueur VS IA", fontBold, 96, sf::Color::White, {313.f, 120.f});
    refreshSelectionVisuals();
}

void PvAIOptionsUI::refreshSelectionVisuals() {
    sf::Color activeBg(255, 200, 87), activeHover(229, 165, 57), activeText(20, 20, 20);
    sf::Color idleBg(18, 18, 20), idleHover(35, 35, 40), idleText = sf::Color::White;

    if (config.AILevel == 1) {
        EasyMode.setStyle(activeBg, activeHover, activeText, sf::Color::White);
        MediumMode.setStyle(idleBg, idleHover, idleText, sf::Color::White);
        HardMode.setStyle(idleBg, idleHover, idleText, sf::Color::White);
    } else  if (config.AILevel == 2){
        EasyMode.setStyle(idleBg, idleHover, idleText, sf::Color::White);
        MediumMode.setStyle(activeBg, activeHover, activeText, sf::Color::White);
        HardMode.setStyle(idleBg, idleHover, idleText, sf::Color::White);
    } else  if (config.AILevel == 3) {
        EasyMode.setStyle(idleBg, idleHover, idleText, sf::Color::White);
        MediumMode.setStyle(idleBg, idleHover, idleText, sf::Color::White);
        HardMode.setStyle(activeBg, activeHover, activeText, sf::Color::White);
    }

    sf::Color activeBgRed(229, 72, 77), activeHoverRed(196, 39, 44), activeTextRed = sf::Color::White;
    sf::Color activeBgBlue(59, 130, 246), activeHoverBlue(26, 97, 213), activeTextBlue = sf::Color::White;
    sf::Color idleBgTeam(18, 18, 20), idleHoverTeam(35, 35, 40), idleTextTeam = sf::Color::White;

    if (config.playTheX == false) {
        PlayTheRed.setStyle(activeBgRed, activeHoverRed, activeTextRed, sf::Color::White);
        PlayTheBlue.setStyle(idleBgTeam, idleHoverTeam, idleTextTeam, sf::Color::White);
    } else {
        PlayTheRed.setStyle(idleBgTeam, idleHoverTeam, idleTextTeam, sf::Color::White);
        PlayTheBlue.setStyle(activeBgBlue, activeHoverBlue, activeTextBlue, sf::Color::White);
    }
}

void PvAIOptionsUI::handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen) {
    if (EasyMode.isClicked(event, window)) {
        config.AILevel = 1;
        refreshSelectionVisuals();
    }
    if (MediumMode.isClicked(event, window)) {
        config.AILevel = 2;
        refreshSelectionVisuals();
    }
    if (HardMode.isClicked(event, window)) {
        config.AILevel = 3;
        refreshSelectionVisuals();
    }
    if (PlayTheRed.isClicked(event, window)) {
        config.playTheX = false;
        refreshSelectionVisuals();
    }
    if (PlayTheBlue.isClicked(event, window)) {
        config.playTheX = true;
        refreshSelectionVisuals();
    }
    if (backButton.isClicked(event, window)) {
        currentScreen = Screen::SelectMode; // Ferme les options et revient au menu
    }
    if (playButton.isClicked(event, window)) {
        config.VSmode = 2;
        currentScreen = Screen::Game;
    }
}

void PvAIOptionsUI::update(const sf::RenderWindow& window) {
    EasyMode.update(window);
    MediumMode.update(window);
    HardMode.update(window);
    PlayTheRed.update(window);
    PlayTheBlue.update(window);
    playButton.update(window);
    backButton.update(window);
}

void PvAIOptionsUI::drawShapes(sf::RenderTarget& target) {
    EasyMode.drawShape(target);
    MediumMode.drawShape(target);
    HardMode.drawShape(target);
    PlayTheRed.drawShape(target);
    PlayTheBlue.drawShape(target);
    playButton.drawShape(target);
    backButton.drawShape(target);
}

void PvAIOptionsUI::drawTexts(sf::RenderTarget& target) {
    target.draw(titleText);
    target.draw(modeLabel);
    EasyMode.drawText(target);
    MediumMode.drawText(target);
    HardMode.drawText(target);
    PlayTheRed.drawText(target);
    PlayTheBlue.drawText(target);
    playButton.drawText(target);
    backButton.drawText(target);
}


