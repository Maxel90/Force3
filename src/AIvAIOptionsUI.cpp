//
// Created by ismail on 11/23/2026.
//

#include "AIvAIOptionsUI.h"
#include "text.h"

AIvAIOptionsUI::AIvAIOptionsUI(const sf::Font& fontBold, const sf::Font& fontSemiBold)
    : EasyModeTeamA(
        sf::Vector2f(276.f, 245.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA Rouge facile", fontSemiBold, 20,
        sf::Color(255, 200, 87), sf::Color(229, 165, 57),
        sf::Color::White, sf::Color::White
    ),
    MediumModeTeamA(
        sf::Vector2f(527.f, 245.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA Rouge moyenne", fontSemiBold, 20,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color::White, sf::Color::White
    ),
    HardModeTeamA(
        sf::Vector2f(778.f, 245.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA Rouge difficile", fontSemiBold, 20,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color(20, 20, 20), sf::Color::White
    ),
    EasyModeTeamB(
        sf::Vector2f(276.f, 343.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA Bleu facile", fontSemiBold, 20,
        sf::Color(255, 200, 87), sf::Color(229, 165, 57),
        sf::Color::White, sf::Color::White
    ),
    MediumModeTeamB(
        sf::Vector2f(527.f, 343.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA Bleu moyenne", fontSemiBold, 20,
        sf::Color(18, 18, 20), sf::Color(35, 35, 40),
        sf::Color::White, sf::Color::White
    ),
    HardModeTeamB(
        sf::Vector2f(778.f, 343.f), sf::Vector2f(226.f, 73.f), 15.f,
        "IA Bleu difficile", fontSemiBold, 20,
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
    applyTheme();
}

void AIvAIOptionsUI::applyTheme() {
    ThemePalette pal = getThemePalette();
    titleText.setFillColor(pal.textPrimary);
    playButton.setStyle(sf::Color(255, 200, 87), sf::Color(229, 165, 57), sf::Color(20, 20, 20), pal.btnOutline);
    backButton.setStyle(pal.btnNormalBg, pal.btnHoverBg, pal.btnText, pal.btnOutline);

    if (pal.type == ThemeType::LightWhiteBlack) {
        EasyModeTeamA.setText("IA Blanche facile");
        MediumModeTeamA.setText("IA Blanche moyenne");
        HardModeTeamA.setText("IA Blanche difficile");

        EasyModeTeamB.setText("IA Noire facile");
        MediumModeTeamB.setText("IA Noire moyenne");
        HardModeTeamB.setText("IA Noire difficile");
    } else {
        EasyModeTeamA.setText("IA Rouge facile");
        MediumModeTeamA.setText("IA Rouge moyenne");
        HardModeTeamA.setText("IA Rouge difficile");

        EasyModeTeamB.setText("IA Bleu facile");
        MediumModeTeamB.setText("IA Bleu moyenne");
        HardModeTeamB.setText("IA Bleu difficile");
    }

    refreshSelectionVisuals();
}

void AIvAIOptionsUI::refreshSelectionVisuals() {
    ThemePalette pal = getThemePalette();
    sf::Color idleBg = pal.btnNormalBg, idleHover = pal.btnHoverBg, idleText = pal.btnText;

    sf::Color activeBgTeamA = pal.teamAColor;
    sf::Color activeHoverTeamA = (pal.type == ThemeType::LightWhiteBlack) ? sf::Color(225, 225, 225) : sf::Color(196, 39, 44);
    sf::Color activeTextTeamA = (pal.type == ThemeType::LightWhiteBlack) ? sf::Color(30, 30, 35) : sf::Color::White;

    sf::Color activeBgTeamB = pal.teamBColor;
    sf::Color activeHoverTeamB = (pal.type == ThemeType::LightWhiteBlack) ? sf::Color(55, 55, 62) : sf::Color(26, 97, 213);
    sf::Color activeTextTeamB = sf::Color::White;

    if (config.AILevel == 1) {
        EasyModeTeamA.setStyle(activeBgTeamA, activeHoverTeamA, activeTextTeamA, pal.btnOutline);
        MediumModeTeamA.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        HardModeTeamA.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
    } else if (config.AILevel == 2) {
        EasyModeTeamA.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        MediumModeTeamA.setStyle(activeBgTeamA, activeHoverTeamA, activeTextTeamA, pal.btnOutline);
        HardModeTeamA.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
    } else if (config.AILevel == 3) {
        EasyModeTeamA.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        MediumModeTeamA.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        HardModeTeamA.setStyle(activeBgTeamA, activeHoverTeamA, activeTextTeamA, pal.btnOutline);
    }

    if (config.AILevel2 == 1) {
        EasyModeTeamB.setStyle(activeBgTeamB, activeHoverTeamB, activeTextTeamB, pal.btnOutline);
        MediumModeTeamB.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        HardModeTeamB.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
    } else if (config.AILevel2 == 2) {
        EasyModeTeamB.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        MediumModeTeamB.setStyle(activeBgTeamB, activeHoverTeamB, activeTextTeamB, pal.btnOutline);
        HardModeTeamB.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
    } else if (config.AILevel2 == 3) {
        EasyModeTeamB.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        MediumModeTeamB.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        HardModeTeamB.setStyle(activeBgTeamB, activeHoverTeamB, activeTextTeamB, pal.btnOutline);
    }
}

void AIvAIOptionsUI::handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen) {
    if (EasyModeTeamA.isClicked(event, window)) {
        config.AILevel = 1;
        refreshSelectionVisuals();
    }
    if (MediumModeTeamA.isClicked(event, window)) {
        config.AILevel = 2;
        refreshSelectionVisuals();
    }
    if (HardModeTeamA.isClicked(event, window)) {
        config.AILevel = 3;
        refreshSelectionVisuals();
    }
    if (EasyModeTeamB.isClicked(event, window)) {
        config.AILevel2 = 1;
        refreshSelectionVisuals();
    }
    if (MediumModeTeamB.isClicked(event, window)) {
        config.AILevel2 = 2;
        refreshSelectionVisuals();
    }
    if (HardModeTeamB.isClicked(event, window)) {
        config.AILevel2 = 3;
        refreshSelectionVisuals();
    }
    if (backButton.isClicked(event, window)) {
        currentScreen = Screen::SelectMode;
    }
    if (playButton.isClicked(event, window)) {
        config.VSmode = 3;
        currentScreen = Screen::Game;
    }
}

void AIvAIOptionsUI::update(const sf::RenderWindow& window) {
    EasyModeTeamA.update(window);
    MediumModeTeamA.update(window);
    HardModeTeamA.update(window);
    EasyModeTeamB.update(window);
    MediumModeTeamB.update(window);
    HardModeTeamB.update(window);
    playButton.update(window);
    backButton.update(window);
}

void AIvAIOptionsUI::drawShapes(sf::RenderTarget& target) {
    EasyModeTeamA.drawShape(target);
    MediumModeTeamA.drawShape(target);
    HardModeTeamA.drawShape(target);
    EasyModeTeamB.drawShape(target);
    MediumModeTeamB.drawShape(target);
    HardModeTeamB.drawShape(target);
    playButton.drawShape(target);
    backButton.drawShape(target);
}

void AIvAIOptionsUI::drawTexts(sf::RenderTarget& target) {
    target.draw(titleText);
    target.draw(modeLabel);
    EasyModeTeamA.drawText(target);
    MediumModeTeamA.drawText(target);
    HardModeTeamA.drawText(target);
    EasyModeTeamB.drawText(target);
    MediumModeTeamB.drawText(target);
    HardModeTeamB.drawText(target);
    playButton.drawText(target);
    backButton.drawText(target);
}