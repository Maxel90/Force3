//
// Created by ismail on 11/20/2026.
//
#include <SFML/Graphics.hpp>
#include <iostream>
#include "button.h"
#include "screen.h"
#include "menuUI.h"
#include "optionsUI.h"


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
    OptionsUI  optionsUI(fontBold, fontSemiBold);
    //Création page Board


    //--------------------------------------------------------------------------------------------------------

    // ==========================================
    // BOUCLE PRINCIPALE
    // ==========================================
    while (window.isOpen()) {
        sf::Event event;//Écouter les actions du joueur (clics, fermeture)
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::Resized) {
                window.setView(getLetterboxView(window.getView(), event.size.width, event.size.height));
            }
            //-----------------------------------------------------------------------------------------------------

            if (currentScreen == Screen::Menu) {
                menuUI.handleEvent(event, window, currentScreen);
            }
            else if (currentScreen == Screen::Options) {
                optionsUI.handleEvent(event, window, currentScreen);
            }
            else if (currentScreen == Screen::Game) {
            }
        }

        //--------------------------------------------------------------------------------------------------------

        // Mise à jour les animations (update)
        if (currentScreen == Screen::Menu) {
            menuUI.update(window);
        }
        else if (currentScreen == Screen::Options) {
            optionsUI.update(window);
        }
        else if (currentScreen == Screen::Game) {
        }

        //--------------------------------------------------------------------------------------------------------

        //Dessin des formes sur le canvas 4K
        canvas.clear(bgColor); // Couleur du fond
        if (currentScreen == Screen::Menu) {
            menuUI.drawShapes(canvas);
        }
        else if (currentScreen == Screen::Options) {
            optionsUI.drawShapes(canvas);
        }
        else if (currentScreen == Screen::Game) {
        }
        canvas.display();

        //--------------------------------------------------------------------------------------------------------

        //Dessin final sur la fenêtre
        window.clear(bgColor);
        window.draw(screenSprite);
        if (currentScreen == Screen::Menu) {
            menuUI.drawTexts(window);
        }
        else if (currentScreen == Screen::Options) {
            optionsUI.drawTexts(window);
        }
        else if (currentScreen == Screen::Game) {
        }
        window.display();
    }
    return 0;
}