//
// Created by ismail on 11/20/2026.
//

#ifndef FORCE3_BOARD_H
#define FORCE3_BOARD_H

#include <SFML/Graphics.hpp>
#include <map>
#include "button.h"
#include "screen.h"
#include "svg.h"

enum class ActionMode {
    PlacePawn,   // Poser pion
    SlideCell,   // Glisser une case
    MovePawn     // Déplacer un pion
};

enum class CellHighlight {
    None,        // Case normale
    Selected,    // Bordure jaune simple
    DoubleSlide, // Bordure jaune + badge "x2"
    Forbidden,   // Bordure rouge + croix "X"
    Victory,     // Bordure verte
    Empty        // Case libre en pointillés
};

enum class PawnHighlight {
    None,      // Pion normal
    Empty,     // Emplacement vide (hole.svg pour les réserves)
    Selected,  // Halo jaune
    Victory    // Halo vert
};

enum class TurnBanner {
    RedTurn,   // Tour : Rouge
    BlueTurn,  // Tour : Bleu
    RedWin,    // Victoire des Rouges
    BlueWin    // Victoire des Bleus
};

class BoardUI {
private:
    // Données de la grille (0 = vide, 1 = Rouge, 2 = Bleu)
    int grid[3][3] = { {0, 0, 0}, {0, 0, 0}, {0, 0, 0} };
    CellHighlight cellStates[3][3];
    PawnHighlight pawnStates[3][3];

    // État des 3 emplacements de réserve sur les côtés
    PawnHighlight redReserve[3]  = { PawnHighlight::None, PawnHighlight::None, PawnHighlight::None };
    PawnHighlight blueReserve[3] = { PawnHighlight::None, PawnHighlight::None, PawnHighlight::None };

    bool isRedTurn = true;
    ActionMode currentMode = ActionMode::PlacePawn;
    TurnBanner currentBanner = TurnBanner::RedTurn;

    // Textures SVG (chargées en 3x pour la netteté 4K)
    std::map<CellHighlight, sf::Texture> cellTextures;
    std::map<PawnHighlight, sf::Texture> redPawnTextures;
    std::map<PawnHighlight, sf::Texture> bluePawnTextures;
    std::map<TurnBanner, sf::Texture> bannerTextures;
    sf::Texture holeTexture;

    // Panneaux de fond
    sf::ConvexShape topBar;
    sf::ConvexShape leftReservePanel;
    sf::ConvexShape boardPanel;
    sf::ConvexShape rightReservePanel;
    sf::ConvexShape bottomBar;

    // Boutons d'action en bas
    Button placePawnBtn;
    Button slideCellBtn;
    Button movePawnBtn;

    // Helpers internes
    sf::ConvexShape makeRoundedRect(sf::Vector2f pos, sf::Vector2f size, float radius, sf::Color fill);
    void refreshActionButtons();

public:
    BoardUI(const sf::Font& fontBold, const sf::Font& fontSemiBold);

    void handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen);
    void update(const sf::RenderWindow& window);
    void drawShapes(sf::RenderTarget& target);
    void drawTexts(sf::RenderTarget& target);
};

#endif //FORCE3_BOARD_H
