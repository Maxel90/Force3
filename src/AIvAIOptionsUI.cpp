//
// Created by ismail on 11/23/2026.
//

#include "AIvAIOptionsUI.h"
#include "text.h"

AIvAIOptionsUI::AIvAIOptionsUI(const sf::Font& fontBold, const sf::Font& fontSemiBold)
    : EasyModeRed(
        sf::Vector2f(276.f, 245.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA Rouge facile", fontSemiBold, 22,
        sf::Color(255, 200, 87), sf::Color(229, 165, 57),
        sf::Color::White, sf::Color::White
    ),
    MediumModeRed(
        sf::Vector2f(527.f, 245.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA Rouge moyenne", fontSemiBold, 22,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color::White, sf::Color::White
    ),
    HardModeRed(
        sf::Vector2f(778.f, 245.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA Rouge difficile", fontSemiBold, 22,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color(20, 20, 20), sf::Color::White
    ),
    EasyModeBlue(
        sf::Vector2f(276.f, 343.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA Bleu facile", fontSemiBold, 22,
        sf::Color(255, 200, 87), sf::Color(229, 165, 57),
        sf::Color::White, sf::Color::White
    ),
    MediumModeBlue(
        sf::Vector2f(527.f, 343.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA Bleu moyenne", fontSemiBold, 22,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color::White, sf::Color::White
    ),
    HardModeBlue(
        sf::Vector2f(778.f, 343.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA Bleu difficile", fontSemiBold, 22,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color(20, 20, 20), sf::Color::White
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
    titleText = createText("IA VS IA", fontBold, 96, sf::Color::White, {436.f, 120.f});
    refreshSelectionVisuals();
}

void AIvAIOptionsUI::refreshSelectionVisuals() {
    sf::Color activeBgRed(229, 72, 77), activeHoverRed(196, 39, 44), activeTextRed = sf::Color::White;
    sf::Color activeBgBlue(59, 130, 246), activeHoverBlue(26, 97, 213), activeTextBlue = sf::Color::White;
    sf::Color idleBg(18, 18, 20), idleHover(35, 35, 40), idleText = sf::Color::White;

    if (config.AILevel == 1) {
        EasyModeRed.setStyle(activeBgRed, activeHoverRed, activeTextRed, sf::Color::White);
        MediumModeRed.setStyle(idleBg, idleHover, idleText, sf::Color::White);
        HardModeRed.setStyle(idleBg, idleHover, idleText, sf::Color::White);
    } else  if (config.AILevel == 2){
        EasyModeRed.setStyle(idleBg, idleHover, idleText, sf::Color::White);
        MediumModeRed.setStyle(activeBgRed, activeHoverRed, activeTextRed, sf::Color::White);
        HardModeRed.setStyle(idleBg, idleHover, idleText, sf::Color::White);
    } else  if (config.AILevel == 3) {
        EasyModeRed.setStyle(idleBg, idleHover, idleText, sf::Color::White);
        MediumModeRed.setStyle(idleBg, idleHover, idleText, sf::Color::White);
        HardModeRed.setStyle(activeBgRed, activeHoverRed, activeTextRed, sf::Color::White);
    }

    if (config.AILevel2 == 1) {
        EasyModeBlue.setStyle(activeBgBlue, activeHoverBlue, activeTextBlue, sf::Color::White);
        MediumModeBlue.setStyle(idleBg, idleHover, idleText, sf::Color::White);
        HardModeBlue.setStyle(idleBg, idleHover, idleText, sf::Color::White);
    } else  if (config.AILevel2 == 2){
        EasyModeBlue.setStyle(idleBg, idleHover, idleText, sf::Color::White);
        MediumModeBlue.setStyle(activeBgBlue, activeHoverBlue, activeTextBlue, sf::Color::White);
        HardModeBlue.setStyle(idleBg, idleHover, idleText, sf::Color::White);
    } else  if (config.AILevel2 == 3) {
        EasyModeBlue.setStyle(idleBg, idleHover, idleText, sf::Color::White);
        MediumModeBlue.setStyle(idleBg, idleHover, idleText, sf::Color::White);
        HardModeBlue.setStyle(activeBgBlue, activeHoverBlue, activeTextBlue, sf::Color::White);
    }

}

void AIvAIOptionsUI::handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen) {
    if (EasyModeRed.isClicked(event, window)) {
        config.AILevel = 1;
        refreshSelectionVisuals();
    }
    if (MediumModeRed.isClicked(event, window)) {
        config.AILevel = 2;
        refreshSelectionVisuals();
    }
    if (HardModeRed.isClicked(event, window)) {
        config.AILevel = 3;
        refreshSelectionVisuals();
    }
    if (EasyModeBlue.isClicked(event, window)) {
        config.AILevel2 = 1;
        refreshSelectionVisuals();
    }
    if (MediumModeBlue.isClicked(event, window)) {
        config.AILevel2 = 2;
        refreshSelectionVisuals();
    }
    if (HardModeBlue.isClicked(event, window)) {
        config.AILevel2 = 3;
        refreshSelectionVisuals();
    }
    if (backButton.isClicked(event, window)) {
        currentScreen = Screen::SelectMode; // Ferme les options et revient au menu
    }
    if (playButton.isClicked(event, window)) {
        config.VSmode = 3;
        currentScreen = Screen::Game;
    }
}

void AIvAIOptionsUI::update(const sf::RenderWindow& window) {
    EasyModeRed.update(window);
    MediumModeRed.update(window);
    HardModeRed.update(window);
    EasyModeBlue.update(window);
    MediumModeBlue.update(window);
    HardModeBlue.update(window);
    playButton.update(window);
    backButton.update(window);
}

void AIvAIOptionsUI::drawShapes(sf::RenderTarget& target) {
    EasyModeRed.drawShape(target);
    MediumModeRed.drawShape(target);
    HardModeRed.drawShape(target);
    EasyModeBlue.drawShape(target);
    MediumModeBlue.drawShape(target);
    HardModeBlue.drawShape(target);
    playButton.drawShape(target);
    backButton.drawShape(target);
}

void AIvAIOptionsUI::drawTexts(sf::RenderTarget& target) {
    target.draw(titleText);
    target.draw(modeLabel);
    EasyModeRed.drawText(target);
    MediumModeRed.drawText(target);
    HardModeRed.drawText(target);
    EasyModeBlue.drawText(target);
    MediumModeBlue.drawText(target);
    HardModeBlue.drawText(target);
    playButton.drawText(target);
    backButton.drawText(target);
}