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
    PlayTheTeamA(
        sf::Vector2f(276.f, 343.f), sf::Vector2f(226.f, 73.f), 18.f,
        "Jouer les Rouges", fontSemiBold, 24,
        sf::Color(18, 18, 20), sf::Color(229, 165, 57),
        sf::Color::White, sf::Color::White
    ),
    PlayTheTeamB(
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
    applyTheme();
}

void PvAIOptionsUI::applyTheme() {
    ThemePalette pal = getThemePalette();
    titleText.setFillColor(pal.textPrimary);
    playButton.setStyle(sf::Color(255, 200, 87), sf::Color(229, 165, 57), sf::Color(20, 20, 20), pal.btnOutline);
    backButton.setStyle(pal.btnNormalBg, pal.btnHoverBg, pal.btnText, pal.btnOutline);

    if (pal.type == ThemeType::LightWhiteBlack) {
        PlayTheTeamA.setText("Jouer les Blancs");
        PlayTheTeamB.setText("Jouer les Noirs");
    } else {
        PlayTheTeamA.setText("Jouer les Rouges");
        PlayTheTeamB.setText("Jouer les Bleus");
    }

    refreshSelectionVisuals();
}

void PvAIOptionsUI::refreshSelectionVisuals() {
    ThemePalette pal = getThemePalette();
    sf::Color activeBg(255, 200, 87), activeHover(229, 165, 57), activeText(20, 20, 20);
    sf::Color idleBg = pal.btnNormalBg, idleHover = pal.btnHoverBg, idleText = pal.btnText;

    if (config.AILevel == 1) {
        EasyMode.setStyle(activeBg, activeHover, activeText, pal.btnOutline);
        MediumMode.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        HardMode.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
    } else if (config.AILevel == 2) {
        EasyMode.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        MediumMode.setStyle(activeBg, activeHover, activeText, pal.btnOutline);
        HardMode.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
    } else if (config.AILevel == 3) {
        EasyMode.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        MediumMode.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        HardMode.setStyle(activeBg, activeHover, activeText, pal.btnOutline);
    }

    sf::Color activeBgTeamA = pal.teamAColor;
    sf::Color activeHoverTeamA = (pal.type == ThemeType::LightWhiteBlack) ? sf::Color(225, 225, 225) : sf::Color(196, 39, 44);
    sf::Color activeTextTeamA = (pal.type == ThemeType::LightWhiteBlack) ? sf::Color(30, 30, 35) : sf::Color::White;

    sf::Color activeBgTeamB = pal.teamBColor;
    sf::Color activeHoverTeamB = (pal.type == ThemeType::LightWhiteBlack) ? sf::Color(55, 55, 62) : sf::Color(26, 97, 213);
    sf::Color activeTextTeamB = sf::Color::White;

    if (config.playTheX == false) {
        PlayTheTeamA.setStyle(activeBgTeamA, activeHoverTeamA, activeTextTeamA, pal.btnOutline);
        PlayTheTeamB.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
    } else {
        PlayTheTeamA.setStyle(idleBg, idleHover, idleText, pal.btnOutline);
        PlayTheTeamB.setStyle(activeBgTeamB, activeHoverTeamB, activeTextTeamB, pal.btnOutline);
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
    if (PlayTheTeamA.isClicked(event, window)) {
        config.playTheX = false;
        refreshSelectionVisuals();
    }
    if (PlayTheTeamB.isClicked(event, window)) {
        config.playTheX = true;
        refreshSelectionVisuals();
    }
    if (backButton.isClicked(event, window)) {
        currentScreen = Screen::SelectMode;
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
    PlayTheTeamA.update(window);
    PlayTheTeamB.update(window);
    playButton.update(window);
    backButton.update(window);
}

void PvAIOptionsUI::drawShapes(sf::RenderTarget& target) {
    EasyMode.drawShape(target);
    MediumMode.drawShape(target);
    HardMode.drawShape(target);
    PlayTheTeamA.drawShape(target);
    PlayTheTeamB.drawShape(target);
    playButton.drawShape(target);
    backButton.drawShape(target);
}

void PvAIOptionsUI::drawTexts(sf::RenderTarget& target) {
    target.draw(titleText);
    target.draw(modeLabel);
    EasyMode.drawText(target);
    MediumMode.drawText(target);
    HardMode.drawText(target);
    PlayTheTeamA.drawText(target);
    PlayTheTeamB.drawText(target);
    playButton.drawText(target);
    backButton.drawText(target);
}