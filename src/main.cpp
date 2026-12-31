//
// Created by ismail on 11/20/2026.
//
#include <SFML/Graphics.hpp>
#include <iostream>
#include <algorithm>
#include <cmath>
#include "button.h"
#include "screen.h"
#include "theme.h"
#include "menuUI.h"
#include "selectModeUI.h"
#include "pvAIOptionsUI.h"
#include "AIvAIOptionsUI.h"
#include "boardUI.h"
#include "pvpOptionsUI.h"
#include "pythonEngine.h"
#include <cstdlib>



sf::View getLetterboxView(sf::View view, int windowWidth, int windowHeight) {
    float windowRatio = static_cast<float>(windowWidth) / static_cast<float>(windowHeight);
    float viewRatio = view.getSize().x / view.getSize().y; // 1280 / 720 = 1.777
    float sizeX = 1.f;
    float sizeY = 1.f;
    float posX = 0.f;
    float posY = 0.f;

    if (windowRatio > viewRatio) {
        sizeX = viewRatio / windowRatio;
        posX = (1.f - sizeX) / 2.f;
    } else {
        sizeY = windowRatio / viewRatio;
        posY = (1.f - sizeY) / 2.f;
    }

    view.setViewport(sf::FloatRect(posX, posY, sizeX, sizeY));
    return view;
}

sf::ConvexShape makeThemeBtnRect(sf::Vector2f pos, sf::Vector2f size, float radius, sf::Color fill) {
    sf::ConvexShape shape;
    const int pts = 12;
    shape.setPointCount(pts * 4);
    sf::Vector2f centers[4] = {
        {size.x - radius, radius},
        {radius, radius},
        {radius, size.y - radius},
        {size.x - radius, size.y - radius}
    };
    int idx = 0;
    for (int corner = 0; corner < 4; ++corner) {
        float startAngle = corner * 90.f;
        for (int i = 0; i < pts; ++i) {
            float angle = (startAngle + (i * 90.f) / (pts - 1)) * 3.14159265f / 180.f;
            shape.setPoint(idx++, {
                centers[corner].x + std::cos(angle) * radius,
                centers[corner].y - std::sin(angle) * radius
            });
        }
    }
    shape.setPosition(pos);
    shape.setFillColor(fill);
    return shape;
}

int main() {

    #ifdef _WIN32
        _putenv("PYTHONHOME=.");
    #endif

    
    // Initialisation du moteur Python (charge ia/projet.py)
    pythonEngine pythonEngine;

    // Création de la fenêtre
    sf::RenderWindow window(sf::VideoMode(1280, 720), "Force 3");
    sf::Image appIcon;
    if (appIcon.loadFromFile("assets/icon.png")) {
        window.setIcon(appIcon.getSize().x, appIcon.getSize().y, appIcon.getPixelsPtr());
    }
    sf::View windowView(sf::FloatRect(0.f, 0.f, 1280.f, 720.f));
    window.setView(windowView);
    window.setFramerateLimit(60);

    window.clear(getThemePalette().windowBg);
    window.display();

    // Toile x3 pour lisser les courbes des boutons (Supersampling)
    sf::RenderTexture canvas;
    canvas.create(3840, 2160);
    canvas.setSmooth(true);
    canvas.setView(sf::View(sf::FloatRect(0.f, 0.f, 1280.f, 720.f)));

    // Chargement de la police
    sf::Font fontBold;
    if (!fontBold.loadFromFile("assets/fonts/montserrat_extra_bold.ttf")) {
        std::cerr << "Erreur chargement police" << std::endl;
        return -1;
    }
    sf::Font fontSemiBold;
    if (!fontSemiBold.loadFromFile("assets/fonts/montserrat_semi_bold.ttf")) {
        std::cerr << "Erreur chargement police" << std::endl;
        return -1;
    }

    // Couleur du fond
    sf::Color bgColor = getThemePalette().windowBg;

    // Variable pour savoir dans quelle page on est
    Screen currentScreen = Screen::Menu;

    sf::Sprite screenSprite(canvas.getTexture());
    screenSprite.setScale(1.f / 3.f, 1.f / 3.f);

    //--------------------------------------------------------------------------------------------------------

    // Création page Menu
    MenuUI menuUI(fontBold, fontSemiBold);

    // Création page Option
    SelectModeUI selectmodeUI(fontBold, fontSemiBold);
    PvAIOptionsUI pviaoptionsUI(fontBold, fontSemiBold);
    AIvAIOptionsUI aiviaoptionsUI(fontBold, fontSemiBold);
    PvPOptionsUI pvpoptionsUI(fontBold, fontSemiBold);

    // Création page Board
    BoardUI boardUI(fontBold, fontSemiBold);
    boardUI.syncFromPython(pythonEngine.getBoardState(), false);

    //--------------------------------------------------------------------------------------------------------

    // Bouton global de changement de thème en haut à droite (symétrique au bouton Pause à {32, 14})
    sf::FloatRect themeBtnBounds(1189.f, 14.f, 59.f, 59.f);
    sf::ConvexShape themeBtnBg = makeThemeBtnRect({1189.f, 14.f}, {59.f, 59.f}, 16.f, getThemePalette().panelBg);
    bool themeBtnHovered = false;

    // Deux pastilles indiquant les couleurs d'équipes du thème vers lequel on bascule
    sf::CircleShape themeDot1(10.f);
    themeDot1.setOrigin(10.f, 10.f);
    themeDot1.setPosition(1189.f + 22.f, 14.f + 23.f);

    sf::CircleShape themeDot2(10.f);
    themeDot2.setOrigin(10.f, 10.f);
    themeDot2.setPosition(1189.f + 37.f, 14.f + 36.f);

    auto refreshThemeVisuals = [&]() {
        ThemePalette pal = getThemePalette();
        bgColor = pal.windowBg;
        themeBtnBg.setFillColor(themeBtnHovered ? pal.panelHoverBg : pal.panelBg);

        ThemePalette nextPal = getThemePalette(
            pal.type == ThemeType::DarkRedBlue ? ThemeType::LightWhiteBlack : ThemeType::DarkRedBlue
        );
        themeDot1.setFillColor(nextPal.teamAColor);
        themeDot2.setFillColor(nextPal.teamBColor);
    };
    refreshThemeVisuals();

    int ai1Difficulty = 1;
    int ai2Difficulty = 1;


    // ==========================================
    // BOUCLE PRINCIPALE
    // ==========================================
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::Resized) {
                unsigned int width = std::max(1280u, event.size.width);
                unsigned int height = std::max(720u, event.size.height);

                if (width != event.size.width || height != event.size.height) {
                    window.setSize({width, height});
                }

                window.setView(getLetterboxView(window.getView(), width, height));
            }

            // Clic sur le bouton permanent de changement de thème (en haut à droite)
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mousePos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
                if (themeBtnBounds.contains(mousePos)) {
                    toggleCurrentTheme();
                    refreshThemeVisuals();
                    menuUI.applyTheme();
                    selectmodeUI.applyTheme();
                    pvpoptionsUI.applyTheme();
                    pviaoptionsUI.applyTheme();
                    aiviaoptionsUI.applyTheme();
                    boardUI.applyTheme();
                    continue;
                }
            }

            //-----------------------------------------------------------------------------------------------------

            if (currentScreen == Screen::Menu) {
                menuUI.handleEvent(event, window, currentScreen);
            }
            else if (currentScreen == Screen::SelectMode) {
                selectmodeUI.handleEvent(event, window, currentScreen);
            }
            else if (currentScreen == Screen::PvPOptions) {
                pvpoptionsUI.handleEvent(event, window, currentScreen);
                if (currentScreen == Screen::Game) {
                    pythonEngine.resetGame();
                    boardUI.setConfig(pvpoptionsUI.getConfig());
                    boardUI.syncFromPython(pythonEngine.getBoardState(), false);
                }
            }
            else if (currentScreen == Screen::PvAIOptions) {
                pviaoptionsUI.handleEvent(event, window, currentScreen);
                if (currentScreen == Screen::Game) {
                    auto cfg = pviaoptionsUI.getConfig();
                    ai1Difficulty = cfg.AILevel;
                    ai2Difficulty = cfg.AILevel;
                    pythonEngine.resetGame();
                    boardUI.setConfig(cfg);
                    boardUI.syncFromPython(pythonEngine.getBoardState(), false);
                }
            }
            else if (currentScreen == Screen::AIvAIOptions) {
                aiviaoptionsUI.handleEvent(event, window, currentScreen);
                if (currentScreen == Screen::Game) {
                    auto cfg = aiviaoptionsUI.getConfig();
                    ai1Difficulty = cfg.AILevel;
                    ai2Difficulty = cfg.AILevel2;
                    pythonEngine.resetGame();
                    boardUI.setConfig(cfg);
                    boardUI.syncFromPython(pythonEngine.getBoardState(), false);
                }
            }
            else if (currentScreen == Screen::Game) {
                boardUI.handleEvent(event, window, currentScreen);
            }
        }

        //--------------------------------------------------------------------------------------------------------

        // Dialogue C++ <-> Python pendant la partie
        if (currentScreen == Screen::Game) {
            if (boardUI.resetRequested) {
                boardUI.resetRequested = false;
                pythonEngine.resetGame();
                boardUI.syncFromPython(pythonEngine.getBoardState(), false);
            }

            if (boardUI.pendingMove.hasMove) {
                PlayerMove move = boardUI.pendingMove;
                boardUI.pendingMove.hasMove = false;
                if (pythonEngine.applyPlayerMove(move)) {
                    boardUI.syncFromPython(pythonEngine.getBoardState());
                }
            }

            if (boardUI.readyForAIMove) {
                boardUI.readyForAIMove = false;
                BoardState curState = pythonEngine.getBoardState();
                int diff = curState.isTeamATurn ? ai1Difficulty : ai2Difficulty;
                if (pythonEngine.playAIMove(diff)) {
                    boardUI.syncFromPython(pythonEngine.getBoardState());
                }
            }
        }

        //--------------------------------------------------------------------------------------------------------

        // Mise à jour des animations (update)
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        themeBtnHovered = themeBtnBounds.contains(mousePos);
        ThemePalette curPal = getThemePalette();
        themeBtnBg.setFillColor(themeBtnHovered ? curPal.panelHoverBg : curPal.panelBg);

        if (currentScreen == Screen::Menu) {
            menuUI.update(window);
        }
        else if (currentScreen == Screen::SelectMode) {
            selectmodeUI.update(window);
        }
        else if (currentScreen == Screen::PvPOptions) {
            pvpoptionsUI.update(window);
        }
        else if (currentScreen == Screen::PvAIOptions) {
            pviaoptionsUI.update(window);
        }
        else if (currentScreen == Screen::AIvAIOptions) {
            aiviaoptionsUI.update(window);
        }
        else if (currentScreen == Screen::Game) {
            boardUI.update(window);
        }

        //--------------------------------------------------------------------------------------------------------

        // Dessin des formes sur le canvas 4K
        canvas.clear(bgColor);
        if (currentScreen == Screen::Menu) {
            menuUI.drawShapes(canvas);
        }
        else if (currentScreen == Screen::SelectMode) {
            selectmodeUI.drawShapes(canvas);
        }
        else if (currentScreen == Screen::PvPOptions) {
            pvpoptionsUI.drawShapes(canvas);
        }
        else if (currentScreen == Screen::PvAIOptions) {
            pviaoptionsUI.drawShapes(canvas);
        }
        else if (currentScreen == Screen::AIvAIOptions) {
            aiviaoptionsUI.drawShapes(canvas);
        }
        else if (currentScreen == Screen::Game) {
            boardUI.drawShapes(canvas);
        }

        // Bouton permanent de thème en haut à droite (sur toutes les pages)
        canvas.draw(themeBtnBg);
        canvas.draw(themeDot1);
        canvas.draw(themeDot2);
        canvas.display();

        //--------------------------------------------------------------------------------------------------------

        // Dessin final sur la fenêtre
        window.clear(bgColor);
        window.draw(screenSprite);
        if (currentScreen == Screen::Menu) {
            menuUI.drawTexts(window);
        }
        else if (currentScreen == Screen::SelectMode) {
            selectmodeUI.drawTexts(window);
        }
        else if (currentScreen == Screen::PvPOptions) {
            pvpoptionsUI.drawTexts(window);
        }
        else if (currentScreen == Screen::PvAIOptions) {
            pviaoptionsUI.drawTexts(window);
        }
        else if (currentScreen == Screen::AIvAIOptions) {
            aiviaoptionsUI.drawTexts(window);
        }
        else if (currentScreen == Screen::Game) {
            boardUI.drawTexts(window);
        }

        window.display();
    }
    return 0;
}
