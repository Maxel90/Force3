//
// Created by ismail on 11/20/2026.
//
#include <SFML/Graphics.hpp>
#include <iostream>
#include "button.h"
#include "screen.h"
#include "menuUI.h"
#include "selectModeUI.h"
#include "pvAIOptionsUI.h"
#include "AIvAIOptionsUI.h"
#include "boardUI.h"
#include "pvpOptionsUI.h"


sf::View getLetterboxView(sf::View view, int windowWidth, int windowHeight) {
    float windowRatio = static_cast<float>(windowWidth) / static_cast<float>(windowHeight);
    float viewRatio = view.getSize().x / view.getSize().y; // 1280 / 720 = 1.777
    float sizeX = 1.f;
    float sizeY = 1.f;
    float posX = 0.f;
    float posY = 0.f;

    if (windowRatio > viewRatio) {
        // Fenêtre trop large -> bandes noires à gauche et à droite
        sizeX = viewRatio / windowRatio;
        posX = (1.f - sizeX) / 2.f;
    } else {
        // Fenêtre trop haute -> bandes noires en haut et en bas
        sizeY = windowRatio / viewRatio;
        posY = (1.f - sizeY) / 2.f;
    }

    view.setViewport(sf::FloatRect(posX, posY, sizeX, sizeY));
    return view;
}

int main() {
    //Création de la fenêtre
    sf::RenderWindow window(sf::VideoMode(1280, 720), "Force 3");
    sf::View windowView(sf::FloatRect(0.f, 0.f, 1280.f, 720.f));
    window.setView(windowView);
    window.setFramerateLimit(60);

    window.clear(sf::Color(34, 34, 39));
    window.display();

    //Toile x3 pour lisser les courbes des boutons (Supersampling)
    sf::RenderTexture canvas;
    canvas.create(3840, 2160); // 3x plus grand que 1280x720
    canvas.setSmooth(true);
    canvas.setView(sf::View(sf::FloatRect(0.f, 0.f, 1280.f, 720.f)));

    //Chargement de la police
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
    //couleur du fond
    sf::Color bgColor(34, 34, 39);

    //variable pour savoir dans quel page on est
    Screen currentScreen = Screen::Menu;

    sf::Sprite screenSprite(canvas.getTexture());
    screenSprite.setScale(1.f / 3.f, 1.f / 3.f);


    //--------------------------------------------------------------------------------------------------------

    //Création page Menu
    MenuUI menuUI(fontBold, fontSemiBold);

    //Création page Option
    SelectModeUI  selectmodeUI(fontBold, fontSemiBold);
    PvAIOptionsUI pviaoptionsUI(fontBold, fontSemiBold);
    AIvAIOptionsUI aiviaoptionsUI(fontBold, fontSemiBold);
    PvPOptionsUI pvpoptionsUI(fontBold, fontSemiBold);

    //Création page Board

    BoardUI boardUI(fontBold, fontSemiBold);
    boardUI.syncFromPython(BoardState{});


    //--------------------------------------------------------------------------------------------------------

    // ==========================================
    // BOUCLE PRINCIPALE
    // ==========================================
    while (window.isOpen()) {
        sf::Event event;//Écouter les actions du joueur (clics, fermeture)
        while (window.pollEvent(event)) {

            if (event.type == sf::Event::Resized) {
                unsigned int width = std::max(1280u, event.size.width);
                unsigned int height = std::max(720u, event.size.height);

                if (width != event.size.width || height != event.size.height) {
                    window.setSize({width, height});
                }

                window.setView(getLetterboxView(window.getView(), width, height));
            }


            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::Resized) {
                window.setView(getLetterboxView(window.getView(), event.size.width, event.size.height));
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
                    boardUI.setConfig(pvpoptionsUI.getConfig());
                }
            }
            else if (currentScreen == Screen::PvAIOptions) {
                pviaoptionsUI.handleEvent(event, window, currentScreen);
                if (currentScreen == Screen::Game) {
                    boardUI.setConfig(pviaoptionsUI.getConfig());
                }
            }
            else if (currentScreen == Screen::AIvAIOptions) {
                aiviaoptionsUI.handleEvent(event, window, currentScreen);
                if (currentScreen == Screen::Game) {
                    boardUI.setConfig(aiviaoptionsUI.getConfig());
                }
            }
            else if (currentScreen == Screen::Game) {
                boardUI.handleEvent(event, window, currentScreen);
            }
        }

        //--------------------------------------------------------------------------------------------------------

        // Mise à jour les animations (update)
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

        //Dessin des formes sur le canvas 4K
        canvas.clear(bgColor); // Couleur du fond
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
        canvas.display();

        //--------------------------------------------------------------------------------------------------------

        //Dessin final sur la fenêtre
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