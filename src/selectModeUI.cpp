//
// Created by ismail on 11/23/2026.
//

#include "selectModeUI.h"
#include "text.h"

SelectModeUI::SelectModeUI(const sf::Font& fontBold, const sf::Font& fontSemiBold)
    : mode1v1Button(
        sf::Vector2f(276.f, 282.f), sf::Vector2f(226.f, 73.f), 15.f,
        "Joueur vs Joueur", fontSemiBold, 24,
        sf::Color(255, 200, 87), sf::Color(229, 165, 57),
        sf::Color::White, sf::Color::White
    ),
    mode1vAIButton(
        sf::Vector2f(527.f, 282.f), sf::Vector2f(226.f, 73.f), 15.f,
        "Joueur vs IA", fontSemiBold, 24,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color::White, sf::Color::White
    ),
    modeAIButton(
        sf::Vector2f(778.f, 282.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA vs IA", fontSemiBold, 24,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color(20, 20, 20), sf::Color::White
    ),
    selectButton(
        sf::Vector2f(492.f, 380.f), sf::Vector2f(295.f, 84.f), 18.f,
        "Selectionner", fontBold, 40,
        sf::Color(255, 200, 87), sf::Color(229, 165, 57),
        sf::Color(20, 20, 20), sf::Color::White
    ),
    backButton(
        sf::Vector2f(527.f, 489.f), sf::Vector2f(226.f, 73.f), 18.f,
        "Retour", fontSemiBold, 24,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color::White, sf::Color::White
    )
{
    titleText = createText("Mode de jeu", fontBold, 96, sf::Color::White, {326.f, 157.f});
    applyTheme();
}

void SelectModeUI::applyTheme() {
    ThemePalette pal = getThemePalette();
    titleText.setFillColor(pal.textPrimary);
    selectButton.setStyle(sf::Color(255, 200, 87), sf::Color(229, 165, 57), sf::Color(20, 20, 20), pal.btnOutline);
    backButton.setStyle(pal.btnNormalBg, pal.btnHoverBg, pal.btnText, pal.btnOutline);
    refreshSelectionVisuals();
}

void SelectModeUI::refreshSelectionVisuals() {
    ThemePalette pal = getThemePalette();
    sf::Color activeBg(255, 200, 87), activeHover(229, 165, 57), activeText(20, 20, 20);
    sf::Color idleBg = pal.btnNormalBg, idleHover = pal.btnHoverBg, idleText = pal.btnText;

    if (config.VSmode == 1) {
        mode1v1Button.setStyle(activeBg, activeHover, activeText, pal.btnOutline);
        mode1vAIButton.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        modeAIButton.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
    } else if (config.VSmode == 2) {
        mode1v1Button.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        mode1vAIButton.setStyle(activeBg, activeHover, activeText, pal.btnOutline);
        modeAIButton.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
    } else if (config.VSmode == 3) {
        mode1v1Button.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        mode1vAIButton.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        modeAIButton.setStyle(activeBg, activeHover, activeText, pal.btnOutline);
    }
}

void SelectModeUI::handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen) {
    if (mode1v1Button.isClicked(event, window)) {
        config.VSmode = 1;
        refreshSelectionVisuals();
    }
    if (mode1vAIButton.isClicked(event, window)) {
        config.VSmode = 2;
        refreshSelectionVisuals();
    }
    if (modeAIButton.isClicked(event, window)) {
        config.VSmode = 3;
        refreshSelectionVisuals();
    }
    if (backButton.isClicked(event, window)) {
        currentScreen = Screen::Menu; // Ferme les options et revient au menu
    }
    if (selectButton.isClicked(event, window)) {
        if (config.VSmode == 1) {
            currentScreen = Screen::PvPOptions;
        } else if (config.VSmode == 2) {
            currentScreen = Screen::PvAIOptions;
        } else if (config.VSmode == 3) {
            currentScreen = Screen::AIvAIOptions;
        }
    }
}

void SelectModeUI::update(const sf::RenderWindow& window) {
    mode1v1Button.update(window);
    mode1vAIButton.update(window);
    modeAIButton.update(window);
    selectButton.update(window);
    backButton.update(window);
}

void SelectModeUI::drawShapes(sf::RenderTarget& target) {
    mode1v1Button.drawShape(target);
    mode1vAIButton.drawShape(target);
    modeAIButton.drawShape(target);
    selectButton.drawShape(target);
    backButton.drawShape(target);
}

void SelectModeUI::drawTexts(sf::RenderTarget& target) {
    target.draw(titleText);
    target.draw(modeLabel);
    mode1v1Button.drawText(target);
    mode1vAIButton.drawText(target);
    modeAIButton.drawText(target);
    selectButton.drawText(target);
    backButton.drawText(target);
}