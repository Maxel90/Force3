//
// Created by ismail on 11/20/2026.
//

#include "boardUI.h"
#include <cmath>

namespace {
    // Tailles (Largeur X, Hauteur Y) exactement comme sur Figmaq
    const sf::Vector2f CELL_SIZE = {170.f, 170.f};
    const sf::Vector2f PAWN_SIZE = {92.f, 92.f};
    const sf::Vector2f BANNER_SIZE = {226.f, 60.f};

    // Positions (X, Y) exactes de chacune des 9 cases sur la page (1280x720)
    const sf::Vector2f CELL_POS[3][3] = {
        { {385.f, 111.f}, {555.f, 111.f}, {725.f, 111.f} }, // Ligne 0
        { {385.f, 281.f}, {555.f, 281.f}, {725.f, 281.f} }, // Ligne 1
        { {385.f, 451.f}, {555.f, 451.f}, {725.f, 451.f} }  // Ligne 2
    };

    const sf::Vector2f BANNER_POS  = {521.f, 22.f};

    // Positions (X, Y) exactes des 3 emplacements de réserve à gauche (Rouge) et à droite (Bleu)
    const sf::Vector2f LEFT_RESERVE_POS[3]  = { {185.f, 150.f}, {185.f, 320.f}, {185.f, 491.f} };
    const sf::Vector2f RIGHT_RESERVE_POS[3] = { {1002.f, 150.f}, {1002.f, 320.f}, {1002.f, 491.f} };
}

BoardUI::BoardUI(const sf::Font& fontBold, const sf::Font& fontSemiBold)
    : placePawnBtn(
        sf::Vector2f(267.f, 659.f), sf::Vector2f(107.f, 40.f), 22.f,
        "Poser pion", fontSemiBold, 14,
        sf::Color(16, 16, 16), sf::Color(40, 40, 45),
        sf::Color(138, 144, 162), sf::Color(16, 16, 16),false,
        true,sf::Color(40, 40, 45),0.1f
    ),
    slideCellBtn(
        sf::Vector2f(563.f, 659.f), sf::Vector2f(152.f, 40.f), 22.f,
        "Glisser une case", fontSemiBold, 14,
        sf::Color(16, 16, 16), sf::Color(40, 40, 45),
        sf::Color(138, 144, 162), sf::Color(16, 16, 16),false,
        true,sf::Color(40, 40, 45),0.1f
    ),
    movePawnBtn(
        sf::Vector2f(862.f, 659.f), sf::Vector2f(150.f, 40.f), 22.f,
        "Deplacer un pion", fontSemiBold, 14,
        sf::Color(16, 16, 16), sf::Color(255,255, 255),
        sf::Color(138, 144, 162), sf::Color(16, 16, 16),false,
        true,sf::Color(40, 40, 45),0.1f
    )
{
    // 1. Initialisation de la grille (8 cases normales + 1 case vide en bas à droite)
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            cellStates[r][c] = CellHighlight::None;
            pawnStates[r][c] = PawnHighlight::None;
        }
    }
    cellStates[2][2] = CellHighlight::Empty;

    // 2. Chargement des SVG des cases (en 3x)
    unsigned int cellW = static_cast<unsigned int>(CELL_SIZE.x * 3);
    unsigned int cellH = static_cast<unsigned int>(CELL_SIZE.y * 3);
    loadSVG(cellTextures[CellHighlight::None],        "assets/images/cell/cell.svg",                     cellW, cellH);
    loadSVG(cellTextures[CellHighlight::Empty],       "assets/images/cell/empty_cell.svg",               cellW, cellH);
    loadSVG(cellTextures[CellHighlight::Selected],    "assets/images/cell/cell_yellow_glow.svg",         cellW, cellH);
    loadSVG(cellTextures[CellHighlight::DoubleSlide], "assets/images/cell/double_displacement_cell.svg", cellW, cellH);
    loadSVG(cellTextures[CellHighlight::Forbidden],   "assets/images/cell/cell_red_glow.svg",            cellW, cellH);
    loadSVG(cellTextures[CellHighlight::Victory],     "assets/images/cell/cell_green_glow.svg",          cellW, cellH);

    // 3. Chargement des SVG des pions et du trou de réserve (en 3x)
    unsigned int pawnW = static_cast<unsigned int>(PAWN_SIZE.x * 3);
    unsigned int pawnH = static_cast<unsigned int>(PAWN_SIZE.y * 3);
    loadSVG(redPawnTextures[PawnHighlight::None],     "assets/images/pawn/red_pawn.svg",             pawnW, pawnH);
    loadSVG(redPawnTextures[PawnHighlight::Selected], "assets/images/pawn/red_pawn_yellow_glow.svg", pawnW, pawnH);
    loadSVG(redPawnTextures[PawnHighlight::Victory],  "assets/images/pawn/red_pawn_green_glow.svg",  pawnW, pawnH);

    loadSVG(bluePawnTextures[PawnHighlight::None],     "assets/images/pawn/blue_pawn.svg",             pawnW, pawnH);
    loadSVG(bluePawnTextures[PawnHighlight::Selected], "assets/images/pawn/blue_pawn_yellow_glow.svg", pawnW, pawnH);
    loadSVG(bluePawnTextures[PawnHighlight::Victory],  "assets/images/pawn/blue_pawn_green_glow.svg",  pawnW, pawnH);

    loadSVG(holeTexture, "assets/images/pawn/hole.svg", pawnW, pawnH);

    // 4. Chargement des 4 bannières d'annonce en haut (vérifie juste les noms de tes fichiers SVG)
    unsigned int banW = static_cast<unsigned int>(BANNER_SIZE.x * 3);
    unsigned int banH = static_cast<unsigned int>(BANNER_SIZE.y * 3);
    loadSVG(bannerTextures[TurnBanner::RedTurn],  "assets/images/title/red_turn.svg",  banW, banH);
    loadSVG(bannerTextures[TurnBanner::BlueTurn], "assets/images/title/blue_turn.svg", banW, banH);
    loadSVG(bannerTextures[TurnBanner::RedWin],   "assets/images/title/red_win.svg",   banW, banH);
    loadSVG(bannerTextures[TurnBanner::BlueWin],  "assets/images/title/blue_win.svg",  banW, banH);

    // 5. Création des 5 grands panneaux sombres de fond
    sf::Color panelColor(24, 24, 24);
    topBar            = makeRoundedRect({146.f, 14.f},  {987.f, 59.f},  16.f, panelColor);
    leftReservePanel  = makeRoundedRect({146.f, 93.f},  {171.f, 535.f}, 20.f, panelColor);
    boardPanel        = makeRoundedRect({372.f, 93.f},  {535.f, 535.f}, 24.f, panelColor);
    rightReservePanel = makeRoundedRect({962.f, 93.f},  {171.f, 535.f}, 20.f, panelColor);
    bottomBar         = makeRoundedRect({146.f, 649.f}, {987.f, 59.f},  16.f, panelColor);

    refreshActionButtons();
}

sf::ConvexShape BoardUI::makeRoundedRect(sf::Vector2f pos, sf::Vector2f size, float radius, sf::Color fill) {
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

void BoardUI::refreshActionButtons() {
    sf::Color inactiveBg(16, 16, 16), hoverBg(38, 38, 42);
    sf::Color inactiveText(138, 144, 162);
    sf::Color hiddenOutline(16, 16, 16);
    sf::Color gold(255, 200, 87);
    sf::Color goldbg(86, 72, 45);

    // Boutons inactifs : fond subtil, texte gris, bordure invisible (transparente)
    placePawnBtn.setStyle(inactiveBg, hoverBg, inactiveText,hiddenOutline,sf::Color::White,0.1f);
    slideCellBtn.setStyle(inactiveBg, hoverBg, inactiveText,hiddenOutline, sf::Color::White,0.1f);
    movePawnBtn.setStyle(inactiveBg, hoverBg, inactiveText,hiddenOutline, sf::Color::White,0.1f);

    // Bouton actif : texte doré + bordure dorée
    if (currentMode == ActionMode::PlacePawn) {
        placePawnBtn.setStyle(goldbg, hoverBg, gold, gold, sf::Color::White, 0.1f);
    } else if (currentMode == ActionMode::SlideCell) {
        slideCellBtn.setStyle(goldbg, hoverBg, gold, gold, sf::Color::White, 0.1f);
    } else if (currentMode == ActionMode::MovePawn) {
        movePawnBtn.setStyle(goldbg, hoverBg, gold, gold, sf::Color::White, 0.1f);
    }
}
void drawPanelWithShadow(sf::RenderTarget& target, sf::ConvexShape panel, sf::Vector2f shadowOffset = {12.f, 12.f}, float blurRadius = 10.f, sf::Uint8 alpha = 80) {
    sf::Vector2f originalPos = panel.getPosition();
    sf::Color originalFill = panel.getFillColor();
    sf::FloatRect bounds = panel.getLocalBounds();
    sf::Vector2f center(bounds.width / 2.f, bounds.height / 2.f);

    const int layers = 8;
    float baseAlpha = static_cast<float>(alpha) / layers;

    for (int i = layers; i >= 1; --i) {
        float progress = static_cast<float>(i) / layers;
        float expand = blurRadius * progress;

        float scaleX = (bounds.width + expand * 2.f) / bounds.width;
        float scaleY = (bounds.height + expand * 2.f) / bounds.height;

        panel.setOrigin(center);
        panel.setScale(scaleX, scaleY);
        panel.setPosition(originalPos + center + shadowOffset * progress);

        sf::Uint8 layerAlpha = static_cast<sf::Uint8>(baseAlpha * (1.2f - progress * 0.6f));
        panel.setFillColor(sf::Color(0, 0, 0, layerAlpha));
        target.draw(panel);
    }

    panel.setOrigin(0.f, 0.f);
    panel.setScale(1.f, 1.f);
    panel.setPosition(originalPos);
    panel.setFillColor(originalFill);
    target.draw(panel);
}

void BoardUI::handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen) {
    if (placePawnBtn.isClicked(event, window)) {
        currentMode = ActionMode::PlacePawn;
        refreshActionButtons();
    }
    if (slideCellBtn.isClicked(event, window)) {
        currentMode = ActionMode::SlideCell;
        refreshActionButtons();
    }
    if (movePawnBtn.isClicked(event, window)) {
        currentMode = ActionMode::MovePawn;
        refreshActionButtons();
    }

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f mousePos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});

        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                sf::FloatRect cellBounds(CELL_POS[r][c], CELL_SIZE);

                if (cellBounds.contains(mousePos)) {
                    if (currentMode == ActionMode::PlacePawn && cellStates[r][c] != CellHighlight::Empty && grid[r][c] == 0) {
                        if (isRedTurn) {
                            for (int i = 2; i >= 0; --i) {
                                if (redReserve[i] != PawnHighlight::Empty) {
                                    redReserve[i] = PawnHighlight::Empty;
                                    grid[r][c] = 1;
                                    isRedTurn = false;
                                    currentBanner = TurnBanner::BlueTurn;
                                    break;
                                }
                            }
                        } else {
                            for (int i = 2; i >= 0; --i) {
                                if (blueReserve[i] != PawnHighlight::Empty) {
                                    blueReserve[i] = PawnHighlight::Empty;
                                    grid[r][c] = 2;
                                    isRedTurn = true;
                                    currentBanner = TurnBanner::RedTurn;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void BoardUI::update(const sf::RenderWindow& window) {
    placePawnBtn.update(window);
    slideCellBtn.update(window);
    movePawnBtn.update(window);
}

void BoardUI::drawShapes(sf::RenderTarget& target) {
    // 1. Les panneaux de fond (avec ombre portée)
    drawPanelWithShadow(target, topBar);
    drawPanelWithShadow(target, leftReservePanel);
    drawPanelWithShadow(target, boardPanel);
    drawPanelWithShadow(target, rightReservePanel);
    drawPanelWithShadow(target, bottomBar);

    // 2. La grille 3x3 (cases SVG + pions SVG avec leurs ombres Figma natives)
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            sf::Sprite cellSprite(cellTextures[cellStates[r][c]]);
            cellSprite.setScale(1.f / 3.f, 1.f / 3.f);
            cellSprite.setPosition(CELL_POS[r][c]);
            target.draw(cellSprite);

            if (grid[r][c] != 0) {
                sf::Texture& tex = (grid[r][c] == 1)
                    ? redPawnTextures[pawnStates[r][c]]
                    : bluePawnTextures[pawnStates[r][c]];

                sf::Sprite pawnSprite(tex);
                pawnSprite.setScale(1.f / 3.f, 1.f / 3.f);
                sf::Vector2f offset = (CELL_SIZE - PAWN_SIZE) / 2.f;
                pawnSprite.setPosition(CELL_POS[r][c] + offset);
                target.draw(pawnSprite);
            }
        }
    }

    // 3. Les réserves latérales
    for (int i = 0; i < 3; ++i) {
        if (redReserve[i] == PawnHighlight::Empty) {
            sf::Sprite holeSprite(holeTexture);
            holeSprite.setScale(1.f / 3.f, 1.f / 3.f);
            holeSprite.setPosition(LEFT_RESERVE_POS[i]);
            target.draw(holeSprite);
        } else {
            sf::Sprite redSprite(redPawnTextures[redReserve[i]]);
            redSprite.setScale(1.f / 3.f, 1.f / 3.f);
            redSprite.setPosition(LEFT_RESERVE_POS[i]);
            target.draw(redSprite);
        }

        if (blueReserve[i] == PawnHighlight::Empty) {
            sf::Sprite holeSprite(holeTexture);
            holeSprite.setScale(1.f / 3.f, 1.f / 3.f);
            holeSprite.setPosition(RIGHT_RESERVE_POS[i]);
            target.draw(holeSprite);
        } else {
            sf::Sprite blueSprite(bluePawnTextures[blueReserve[i]]);
            blueSprite.setScale(1.f / 3.f, 1.f / 3.f);
            blueSprite.setPosition(RIGHT_RESERVE_POS[i]);
            target.draw(blueSprite);
        }
    }

    // 4. La bannière SVG d'annonce
    sf::Sprite bannerSprite(bannerTextures[currentBanner]);
    bannerSprite.setScale(1.f / 3.f, 1.f / 3.f);
    bannerSprite.setPosition(BANNER_POS);
    target.draw(bannerSprite);

    // 5. Les 3 boutons d'action en bas
    placePawnBtn.drawShape(target);
    slideCellBtn.drawShape(target);
    movePawnBtn.drawShape(target);
}

void BoardUI::drawTexts(sf::RenderTarget& target) {
    placePawnBtn.drawText(target);
    slideCellBtn.drawText(target);
    movePawnBtn.drawText(target);
}

