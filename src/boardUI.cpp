//
// Created by ismail on 11/20/2026.
//

#include "boardUI.h"
#include <cmath>

namespace {
    const sf::Vector2f CELL_SIZE = {170.f, 170.f};
    const sf::Vector2f PAWN_SIZE = {92.f, 92.f};
    const sf::Vector2f BANNER_SIZE = {226.f, 60.f};
    const sf::Vector2f BANNER_SIZE_WIN = {316.f, 60.f};

    const sf::Vector2f CELL_POS[3][3] = {
        { {385.f, 111.f}, {555.f, 111.f}, {725.f, 111.f} },
        { {385.f, 281.f}, {555.f, 281.f}, {725.f, 281.f} },
        { {385.f, 451.f}, {555.f, 451.f}, {725.f, 451.f} }
    };

    const sf::Vector2f BANNER_POS = {521.f, 22.f};
    const sf::Vector2f BANNER_POS_WIN = {488.f, 22.f};

    // Réserve gauche = Team A (Rouge / Blanc), Réserve droite = Team B (Bleu / Noir)
    const sf::Vector2f LEFT_RESERVE_POS[3]  = { {185.f, 150.f}, {185.f, 320.f}, {185.f, 491.f} };
    const sf::Vector2f RIGHT_RESERVE_POS[3] = { {1002.f, 150.f}, {1002.f, 320.f}, {1002.f, 491.f} };
}

BoardUI::BoardUI(const sf::Font& fontBold, const sf::Font& fontSemiBold)
    : placePawnBtn(
        sf::Vector2f(267.f, 659.f), sf::Vector2f(107.f, 40.f), 22.f,
        "Poser pion", fontSemiBold, 14,
        sf::Color(16, 16, 16), sf::Color(40, 40, 45),
        sf::Color(138, 144, 162), sf::Color(16, 16, 16), false,
        true, sf::Color(40, 40, 45), 0.1f
    ),
    slideCellBtn(
        sf::Vector2f(563.f, 659.f), sf::Vector2f(152.f, 40.f), 22.f,
        "Glisser une case", fontSemiBold, 14,
        sf::Color(16, 16, 16), sf::Color(40, 40, 45),
        sf::Color(138, 144, 162), sf::Color(16, 16, 16), false,
        true, sf::Color(40, 40, 45), 0.1f
    ),
    movePawnBtn(
        sf::Vector2f(862.f, 659.f), sf::Vector2f(150.f, 40.f), 22.f,
        "Deplacer un pion", fontSemiBold, 14,
        sf::Color(16, 16, 16), sf::Color(255, 255, 255),
        sf::Color(138, 144, 162), sf::Color(16, 16, 16), false,
        true, sf::Color(40, 40, 45), 0.1f
    ),
    resumeBtn(
        sf::Vector2f(492.f, 290.f), sf::Vector2f(296.f, 64.f), 16.f,
        "Reprendre", fontBold, 24,
        sf::Color(255, 200, 87), sf::Color(229, 165, 57),
        sf::Color(20, 20, 20), sf::Color::White
    ),
    restartBtn(
        sf::Vector2f(492.f, 372.f), sf::Vector2f(296.f, 64.f), 16.f,
        "Recommencer", fontSemiBold, 22,
        sf::Color(35, 35, 40), sf::Color(50, 50, 58),
        sf::Color::White, sf::Color::White
    ),
    menuBtn(
        sf::Vector2f(492.f, 454.f), sf::Vector2f(296.f, 64.f), 16.f,
        "Menu principal", fontSemiBold, 22,
        sf::Color(35, 35, 40), sf::Color(50, 50, 58),
        sf::Color::White, sf::Color::White
    ),
    winReplayBtn(
        sf::Vector2f(492.f, 325.f), sf::Vector2f(296.f, 60.f), 16.f,
        "Rejouer", fontBold, 23,
        sf::Color(255, 200, 87), sf::Color(229, 165, 57),
        sf::Color(20, 20, 20), sf::Color::White
    ),
    winViewBoardBtn(
        sf::Vector2f(492.f, 400.f), sf::Vector2f(296.f, 60.f), 16.f,
        "Voir le plateau", fontSemiBold, 21,
        sf::Color(35, 35, 40), sf::Color(50, 50, 58),
        sf::Color::White, sf::Color::White
    ),
    winMenuBtn(
        sf::Vector2f(492.f, 475.f), sf::Vector2f(296.f, 60.f), 16.f,
        "Menu principal", fontSemiBold, 21,
        sf::Color(35, 35, 40), sf::Color(50, 50, 58),
        sf::Color::White, sf::Color::White
    )
{
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            cellStates[r][c] = CellHighlight::None;
            pawnStates[r][c] = PawnHighlight::None;
        }
    }
    cellStates[1][1] = CellHighlight::Empty;

    ThemePalette pal = getThemePalette();

    // Création des 5 grands panneaux
    topBar            = makeRoundedRect({146.f, 14.f},  {987.f, 59.f},  16.f, pal.panelBg);
    leftReservePanel  = makeRoundedRect({146.f, 93.f},  {171.f, 535.f}, 20.f, pal.panelBg);
    boardPanel        = makeRoundedRect({372.f, 93.f},  {535.f, 535.f}, 24.f, pal.panelBg);
    rightReservePanel = makeRoundedRect({962.f, 93.f},  {171.f, 535.f}, 20.f, pal.panelBg);
    bottomBar         = makeRoundedRect({146.f, 649.f}, {987.f, 59.f},  16.f, pal.panelBg);

    // Bouton Pause (hamburger en haut à gauche : 59x59 à {32, 14})
    pauseBtnBg = makeRoundedRect({32.f, 14.f}, {59.f, 59.f}, 16.f, pal.panelBg);
    float barW = 29.f, barH = 4.5f, barR = 2.25f;
    float barX = 32.f + (59.f - barW) / 2.f;
    pauseBar1 = makeRoundedRect({barX, 14.f + 17.f}, {barW, barH}, barR, pal.textPrimary);
    pauseBar2 = makeRoundedRect({barX, 14.f + 27.f}, {barW, barH}, barR, pal.textPrimary);
    pauseBar3 = makeRoundedRect({barX, 14.f + 37.f}, {barW, barH}, barR, pal.textPrimary);

    // Fenêtre modale Pause
    pauseModalPanel = makeRoundedRect({440.f, 180.f}, {400.f, 370.f}, 24.f, pal.modalBg);
    pauseTitleText = createText("PAUSE", fontBold, 42, pal.textPrimary, {0.f, 0.f});
    sf::FloatRect ptb = pauseTitleText.getGlobalBounds();
    pauseTitleText.setPosition(640.f - (ptb.left + ptb.width / 2.f), 225.f - (ptb.top + ptb.height / 2.f));

    // Fenêtre modale Victoire
    winModalPanel = makeRoundedRect({415.f, 165.f}, {450.f, 405.f}, 24.f, pal.modalBg);

    player1NameText.setFont(fontBold);
    player1NameText.setCharacterSize(24);
    player1NameText.setFillColor(pal.textPrimary);

    player2NameText.setFont(fontBold);
    player2NameText.setCharacterSize(24);
    player2NameText.setFillColor(pal.textPrimary);

    boldFontPtr = &fontBold;

    if (placeBuffer.loadFromFile("assets/sounds/place.wav")) placeSound.setBuffer(placeBuffer);
    if (slideBuffer.loadFromFile("assets/sounds/slide.wav")) slideSound.setBuffer(slideBuffer);
    if (moveBuffer.loadFromFile("assets/sounds/move.wav"))   moveSound.setBuffer(moveBuffer);
    if (winBuffer.loadFromFile("assets/sounds/win.wav"))     winSound.setBuffer(winBuffer);

    applyTheme();
}


void BoardUI::applyTheme() {
    ThemePalette pal = getThemePalette();
    std::string dir = pal.imageFolder;

    // 1. Chargement des SVG des cases (en 3x)
    unsigned int cellW = static_cast<unsigned int>(CELL_SIZE.x * 3);
    unsigned int cellH = static_cast<unsigned int>(CELL_SIZE.y * 3);
    loadSVG(cellTextures[CellHighlight::None],        dir + "cell/cell.svg",                     cellW, cellH);
    loadSVG(cellTextures[CellHighlight::Empty],       dir + "cell/empty_cell.svg",               cellW, cellH);
    loadSVG(cellTextures[CellHighlight::Selected],    dir + "cell/cell_yellow_glow.svg",         cellW, cellH);
    loadSVG(cellTextures[CellHighlight::DoubleSlide], dir + "cell/double_displacement_cell.svg", cellW, cellH);
    loadSVG(cellTextures[CellHighlight::Forbidden],   dir + "cell/cell_red_glow.svg",            cellW, cellH);
    loadSVG(cellTextures[CellHighlight::Victory],     dir + "cell/cell_green_glow.svg",          cellW, cellH);

    // 2. Chargement des SVG des pions Team A & Team B et du trou (en 3x)
    unsigned int pawnW = static_cast<unsigned int>(PAWN_SIZE.x * 3);
    unsigned int pawnH = static_cast<unsigned int>(PAWN_SIZE.y * 3);
    loadSVG(teamAPawnTextures[PawnHighlight::None],     dir + "pawn/" + pal.teamAPrefix + "_pawn.svg",             pawnW, pawnH);
    loadSVG(teamAPawnTextures[PawnHighlight::Selected], dir + "pawn/" + pal.teamAPrefix + "_pawn_yellow_glow.svg", pawnW, pawnH);
    loadSVG(teamAPawnTextures[PawnHighlight::Victory],  dir + "pawn/" + pal.teamAPrefix + "_pawn_green_glow.svg",  pawnW, pawnH);

    loadSVG(teamBPawnTextures[PawnHighlight::None],     dir + "pawn/" + pal.teamBPrefix + "_pawn.svg",             pawnW, pawnH);
    loadSVG(teamBPawnTextures[PawnHighlight::Selected], dir + "pawn/" + pal.teamBPrefix + "_pawn_yellow_glow.svg", pawnW, pawnH);
    loadSVG(teamBPawnTextures[PawnHighlight::Victory],  dir + "pawn/" + pal.teamBPrefix + "_pawn_green_glow.svg",  pawnW, pawnH);

    loadSVG(holeTexture, dir + "pawn/hole.svg", pawnW, pawnH);

    // 3. Chargement des 4 bannières d'annonce en haut
    unsigned int banW = static_cast<unsigned int>(BANNER_SIZE.x * 3);
    unsigned int banH = static_cast<unsigned int>(BANNER_SIZE.y * 3);
    loadSVG(bannerTextures[TurnBanner::TeamATurn], dir + "title/" + pal.teamAPrefix + "_turn.svg", banW, banH);
    loadSVG(bannerTextures[TurnBanner::TeamBTurn], dir + "title/" + pal.teamBPrefix + "_turn.svg", banW, banH);
    unsigned int banW_W = static_cast<unsigned int>(BANNER_SIZE_WIN.x * 3);
    unsigned int banW_H = static_cast<unsigned int>(BANNER_SIZE_WIN.y * 3);
    loadSVG(bannerTextures[TurnBanner::TeamAWin],  dir + "title/" + pal.teamAPrefix + "_win.svg",  banW_W, banW_H);
    loadSVG(bannerTextures[TurnBanner::TeamBWin],  dir + "title/" + pal.teamBPrefix + "_win.svg",  banW_W, banW_H);

    // 4. Chargement des 4 traits de victoire et de la flèche de double glissement
    loadSVG(winLineTextures[WinLineType::Horizontal], dir + "lines/win_line_horizontal.svg", 357 * 3, 30 * 3);
    loadSVG(winLineTextures[WinLineType::Vertical],   dir + "lines/win_line_vertical.svg",   30 * 3, 357 * 3);
    loadSVG(winLineTextures[WinLineType::DiagMain],   dir + "lines/win_line_diag_main.svg",  370 * 3, 365 * 3);
    loadSVG(winLineTextures[WinLineType::DiagAnti],   dir + "lines/win_line_diag_anti.svg",  370 * 3, 365 * 3);
    loadSVG(doubleSlideArrowTexture,                  dir + "lines/double_displacement_arrow.svg", 310 * 3, 48 * 3);

    // 5. Mise à jour des couleurs des panneaux et modales
    topBar.setFillColor(pal.panelBg);
    leftReservePanel.setFillColor(pal.panelBg);
    boardPanel.setFillColor(pal.panelBg);
    rightReservePanel.setFillColor(pal.panelBg);
    bottomBar.setFillColor(pal.panelBg);
    pauseBtnBg.setFillColor(pauseHovered ? pal.panelHoverBg : pal.panelBg);
    pauseModalPanel.setFillColor(pal.modalBg);
    winModalPanel.setFillColor(pal.modalBg);
    winViewBoardBtn.setStyle(pal.btnNormalBg, pal.btnHoverBg, pal.btnText, pal.btnOutline);

    // 6. Mise à jour des boutons des modales Pause & Victoire
    resumeBtn.setStyle(sf::Color(255, 200, 87), sf::Color(229, 165, 57), sf::Color(20, 20, 20), pal.btnOutline);
    winReplayBtn.setStyle(sf::Color(255, 200, 87), sf::Color(229, 165, 57), sf::Color(20, 20, 20), pal.btnOutline);
    restartBtn.setStyle(pal.btnNormalBg, pal.btnHoverBg, pal.btnText, pal.btnOutline);
    menuBtn.setStyle(pal.btnNormalBg, pal.btnHoverBg, pal.btnText, pal.btnOutline);
    winMenuBtn.setStyle(pal.btnNormalBg, pal.btnHoverBg, pal.btnText, pal.btnOutline);

    if (state.winner != 0) {
        updateWinTexts();
    }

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

void BoardUI::updateWinTexts() {
    if (state.winner == 0 || boldFontPtr == nullptr) return;

    ThemePalette pal = getThemePalette();
    std::string winnerLabel;
    sf::Color winnerColor = (state.winner == 1) ? pal.teamAColor : pal.teamBColor;

    if (config.VSmode == 1) {
        winnerLabel = (state.winner == 1) ? config.player1Name : config.player2Name;
    } else if (pal.type == ThemeType::LightWhiteBlack) {
        winnerLabel = (state.winner == 1) ? "Equipe Blanche" : "Equipe Noire";
    } else {
        winnerLabel = (state.winner == 1) ? "Equipe Rouge" : "Equipe Bleue";
    }

    winTitleText = createText("VICTOIRE !", *boldFontPtr, 38, pal.victoryColor, {0.f, 0.f});
    sf::FloatRect wtb = winTitleText.getGlobalBounds();
    winTitleText.setPosition(640.f - (wtb.left + wtb.width / 2.f), 215.f - (wtb.top + wtb.height / 2.f));

    winSubtitleText = createText(winnerLabel, *boldFontPtr, 26, winnerColor, {0.f, 0.f});
    sf::FloatRect wsb = winSubtitleText.getGlobalBounds();
    winSubtitleText.setPosition(640.f - (wsb.left + wsb.width / 2.f), 265.f - (wsb.top + wsb.height / 2.f));
}

void BoardUI::syncFromPython(const BoardState& st, bool playAudio) {
    if (playAudio) {
        bool boardChanged = (st.emptyR != state.emptyR || st.emptyC != state.emptyC ||
                             st.teamAReserveCount != state.teamAReserveCount ||
                             st.teamBReserveCount != state.teamBReserveCount);
        if (!boardChanged) {
            for (int r = 0; r < 3; ++r) {
                for (int c = 0; c < 3; ++c) {
                    if (st.grid[r][c] != state.grid[r][c]) {
                        boardChanged = true;
                    }
                }
            }
        }

        if (boardChanged) {
            if (st.winner != 0 && state.winner == 0) {
                winSound.play();
            } else if (st.emptyR != state.emptyR || st.emptyC != state.emptyC) {
                slideSound.play();
            } else if (st.teamAReserveCount < state.teamAReserveCount || st.teamBReserveCount < state.teamBReserveCount) {
                placeSound.play();
            } else {
                moveSound.play();
            }
        }
    }

    state = st;
    selectedR = -1;
    selectedC = -1;

    // 1. Grille et Case libre
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            grid[r][c] = state.grid[r][c];
            cellStates[r][c] = (r == state.emptyR && c == state.emptyC)
                ? CellHighlight::Empty
                : CellHighlight::None;
            pawnStates[r][c] = PawnHighlight::None;
        }
    }

    // 2. Réserves latérales
    for (int i = 0; i < 3; ++i) {
        teamAReserve[i] = (i < state.teamAReserveCount) ? PawnHighlight::None : PawnHighlight::Empty;
        teamBReserve[i] = (i < state.teamBReserveCount) ? PawnHighlight::None : PawnHighlight::Empty;
    }

    // 3. Bannière et tour
    isTeamATurn = state.isTeamATurn;
    if (state.winner == 1)      currentBanner = TurnBanner::TeamAWin;
    else if (state.winner == 2) currentBanner = TurnBanner::TeamBWin;
    else                        currentBanner = isTeamATurn ? TurnBanner::TeamATurn : TurnBanner::TeamBTurn;

    // 4. Ajustement automatique du mode d'action selon la réserve
    int activeReserve = isTeamATurn ? state.teamAReserveCount : state.teamBReserveCount;
    if (activeReserve == 0 && currentMode == ActionMode::PlacePawn) {
        currentMode = ActionMode::SlideCell;
    }
    if (activeReserve == 3 && currentMode == ActionMode::MovePawn) {
        currentMode = ActionMode::PlacePawn;
    }

    // 5. Fenêtre de victoire
    showWinModal = false;
    winModalDismissed = false;
    if (state.winner != 0) {
        winDelayClock.restart();
        updateWinTexts();
    }

    readyForAIMove = false;
    if (isAITurn()) {
        aiThinkClock.restart();
    }

    blinkClock.restart();
    refreshActionButtons();
    refreshHighlights();
}

void BoardUI::refreshHighlights() {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (cellStates[r][c] != CellHighlight::Empty) cellStates[r][c] = CellHighlight::None;
            pawnStates[r][c] = PawnHighlight::None;
        }
    }

    if (state.winner != 0) {
        for (int k = 0; k < 3; ++k) {
            int r = state.winCells[k][0], c = state.winCells[k][1];
            if (r >= 0 && c >= 0) {
                cellStates[r][c] = CellHighlight::Victory;
                pawnStates[r][c] = PawnHighlight::Victory;
            }
        }
        return;
    }

    if (currentMode == ActionMode::SlideCell) {
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (r == state.emptyR && c == state.emptyC) continue;

                if (r == state.forbiddenR && c == state.forbiddenC) {
                    cellStates[r][c] = CellHighlight::Forbidden;
                    continue;
                }

                if (r == state.emptyR || c == state.emptyC) {
                    int dist = std::abs(state.emptyR - r) + std::abs(state.emptyC - c);
                    if (dist == 1) {
                        cellStates[r][c] = CellHighlight::Selected;
                    } else if (dist == 2) {
                        cellStates[r][c] = CellHighlight::DoubleSlide;
                    }
                }
            }
        }
        return;
    }

    if (currentMode == ActionMode::MovePawn && selectedR != -1 && selectedC != -1) {
        pawnStates[selectedR][selectedC] = PawnHighlight::Selected;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (cellStates[r][c] != CellHighlight::Empty && grid[r][c] == 0) {
                    cellStates[r][c] = CellHighlight::Selected;
                }
            }
        }
    }
}

void BoardUI::refreshActionButtons() {
    ThemePalette pal = getThemePalette();

    if (isAITurn() || state.winner != 0) {
        placePawnBtn.setStyle(pal.actionDisabledBg, pal.actionDisabledBg, pal.actionDisabledText, pal.actionDisabledBg, pal.actionDisabledText, 0.1f);
        slideCellBtn.setStyle(pal.actionDisabledBg, pal.actionDisabledBg, pal.actionDisabledText, pal.actionDisabledBg, pal.actionDisabledText, 0.1f);
        movePawnBtn.setStyle(pal.actionDisabledBg, pal.actionDisabledBg, pal.actionDisabledText, pal.actionDisabledBg, pal.actionDisabledText, 0.1f);
        return;
    }

    int activeReserve = isTeamATurn ? state.teamAReserveCount : state.teamBReserveCount;
    bool canPlace = (activeReserve > 0);
    bool canMove  = (activeReserve < 3);

    if (!canPlace) {
        placePawnBtn.setStyle(pal.actionDisabledBg, pal.actionDisabledBg, pal.actionDisabledText, pal.actionDisabledBg, pal.actionDisabledText, 0.1f);
    } else if (currentMode == ActionMode::PlacePawn) {
        placePawnBtn.setStyle(pal.actionSelectedBg, pal.actionHoverBg, pal.actionSelectedAccent, pal.actionSelectedAccent, pal.textPrimary, 0.1f);
    } else {
        placePawnBtn.setStyle(pal.actionInactiveBg, pal.actionHoverBg, pal.actionInactiveText, pal.actionInactiveBg, pal.textPrimary, 0.1f);
    }

    if (currentMode == ActionMode::SlideCell) {
        slideCellBtn.setStyle(pal.actionSelectedBg, pal.actionHoverBg, pal.actionSelectedAccent, pal.actionSelectedAccent, pal.textPrimary, 0.1f);
    } else {
        slideCellBtn.setStyle(pal.actionInactiveBg, pal.actionHoverBg, pal.actionInactiveText, pal.actionInactiveBg, pal.textPrimary, 0.1f);
    }

    if (!canMove) {
        movePawnBtn.setStyle(pal.actionDisabledBg, pal.actionDisabledBg, pal.actionDisabledText, pal.actionDisabledBg, pal.actionDisabledText, 0.1f);
    } else if (currentMode == ActionMode::MovePawn) {
        movePawnBtn.setStyle(pal.actionSelectedBg, pal.actionHoverBg, pal.actionSelectedAccent, pal.actionSelectedAccent, pal.textPrimary, 0.1f);
    } else {
        movePawnBtn.setStyle(pal.actionInactiveBg, pal.actionHoverBg, pal.actionInactiveText, pal.actionInactiveBg, pal.textPrimary, 0.1f);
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
    if (state.winner != 0) {
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
            showWinModal = !showWinModal;
            winModalDismissed = !showWinModal;
            return;
        }

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
            if (sf::FloatRect(32.f, 14.f, 59.f, 59.f).contains(mousePos)) {
                showWinModal = !showWinModal;
                winModalDismissed = !showWinModal;
                return;
            }
        }

        if (showWinModal) {
            if (winReplayBtn.isClicked(event, window)) {
                showWinModal = false;
                winModalDismissed = false;
                resetRequested = true;
            }
            else if (winViewBoardBtn.isClicked(event, window)) {
                showWinModal = false;
                winModalDismissed = true;
            }
            else if (winMenuBtn.isClicked(event, window)) {
                showWinModal = false;
                winModalDismissed = false;
                currentScreen = Screen::Menu;
            }
        }
        return;
    }

    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
        isPaused = !isPaused;
        return;
    }

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f mousePos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
        if (sf::FloatRect(32.f, 14.f, 59.f, 59.f).contains(mousePos)) {
            isPaused = !isPaused;
            return;
        }
    }

    if (isPaused) {
        if (resumeBtn.isClicked(event, window)) {
            isPaused = false;
        }
        else if (restartBtn.isClicked(event, window)) {
            isPaused = false;
            resetRequested = true;
        }
        else if (menuBtn.isClicked(event, window)) {
            isPaused = false;
            currentScreen = Screen::Menu;
        }
        return;
    }

    if (state.winner != 0 || isAITurn()) return;

    if (state.winner != 0 || isAITurn()) return;
    int activeReserve = isTeamATurn ? state.teamAReserveCount : state.teamBReserveCount;

    if (placePawnBtn.isClicked(event, window) && activeReserve > 0) {
        selectedR = selectedC = -1;
        currentMode = ActionMode::PlacePawn;
        refreshActionButtons();
        refreshHighlights();
        return;
    }
    if (slideCellBtn.isClicked(event, window)) {
        selectedR = selectedC = -1;
        currentMode = ActionMode::SlideCell;
        blinkClock.restart();
        refreshActionButtons();
        refreshHighlights();
        return;
    }
    if (movePawnBtn.isClicked(event, window) && activeReserve < 3) {
        selectedR = selectedC = -1;
        currentMode = ActionMode::MovePawn;
        refreshActionButtons();
        refreshHighlights();
        return;
    }

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f mousePos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});

        int r = -1, c = -1;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (sf::FloatRect(CELL_POS[i][j], CELL_SIZE).contains(mousePos)) { r = i; c = j; }
        if (r == -1) return;

        int activePlayer = isTeamATurn ? 1 : 2;

        if (currentMode == ActionMode::PlacePawn) {
            if (activeReserve > 0 && cellStates[r][c] != CellHighlight::Empty && grid[r][c] == 0) {
                pendingMove = {true, ActionMode::PlacePawn, -1, -1, r, c};
            }
        }
        else if (currentMode == ActionMode::MovePawn) {
            if (cellStates[r][c] != CellHighlight::Empty && grid[r][c] == activePlayer) {
                selectedR = r; selectedC = c;
                refreshHighlights();
            } else if (selectedR != -1 && cellStates[r][c] != CellHighlight::Empty && grid[r][c] == 0) {
                pendingMove = {true, ActionMode::MovePawn, selectedR, selectedC, r, c};
                selectedR = selectedC = -1;
            }
        }
        else if (currentMode == ActionMode::SlideCell) {
            if (cellStates[r][c] == CellHighlight::Selected || cellStates[r][c] == CellHighlight::DoubleSlide) {
                pendingMove = {true, ActionMode::SlideCell, r, c, state.emptyR, state.emptyC};
            }
        }
    }
}

void BoardUI::update(const sf::RenderWindow& window) {
    ThemePalette pal = getThemePalette();
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    pauseHovered = sf::FloatRect(32.f, 14.f, 59.f, 59.f).contains(mousePos);
    pauseBtnBg.setFillColor(pauseHovered ? pal.panelHoverBg : pal.panelBg);

    if (isPaused) {
        resumeBtn.update(window);
        restartBtn.update(window);
        menuBtn.update(window);
        return;
    }

    if (state.winner != 0) {
        if (!showWinModal && !winModalDismissed && winDelayClock.getElapsedTime().asSeconds() >= winModalDelay) {
            showWinModal = true;
        }
        if (showWinModal) {
            winReplayBtn.update(window);
            winViewBoardBtn.update(window);
            winMenuBtn.update(window);
        }
        return;
    }

    if (isAITurn()) {
        if (!readyForAIMove && aiThinkClock.getElapsedTime().asSeconds() >= aiMoveDelay) {
            readyForAIMove = true;
        }
        return;
    }

    placePawnBtn.update(window);
    slideCellBtn.update(window);
    movePawnBtn.update(window);
}

void BoardUI::drawShapes(sf::RenderTarget& target) {
    drawPanelWithShadow(target, topBar);
    drawPanelWithShadow(target, leftReservePanel);
    drawPanelWithShadow(target, boardPanel);
    drawPanelWithShadow(target, rightReservePanel);
    drawPanelWithShadow(target, bottomBar);

    float t = blinkClock.getElapsedTime().asSeconds();
    float blinkSpeed = 2.5f;
    float fade = 0.5f - 0.5f * std::cos(t * blinkSpeed);
    sf::Uint8 fadeAlpha = static_cast<sf::Uint8>(fade * 255.f);

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (cellStates[r][c] == CellHighlight::DoubleSlide) {
                sf::Sprite baseSprite(cellTextures[CellHighlight::None]);
                baseSprite.setScale(1.f / 3.f, 1.f / 3.f);
                baseSprite.setPosition(CELL_POS[r][c]);
                target.draw(baseSprite);

                sf::Sprite x2Sprite(cellTextures[CellHighlight::DoubleSlide]);
                x2Sprite.setScale(1.f / 3.f, 1.f / 3.f);
                x2Sprite.setPosition(CELL_POS[r][c]);
                x2Sprite.setColor(sf::Color(255, 255, 255, fadeAlpha));
                target.draw(x2Sprite);
            } else {
                sf::Sprite cellSprite(cellTextures[cellStates[r][c]]);
                cellSprite.setScale(1.f / 3.f, 1.f / 3.f);
                cellSprite.setPosition(CELL_POS[r][c]);
                target.draw(cellSprite);
            }

            if (grid[r][c] > 0) {
                sf::Texture& tex = (grid[r][c] == 1)
                    ? teamAPawnTextures[pawnStates[r][c]]
                    : teamBPawnTextures[pawnStates[r][c]];

                sf::Sprite pawnSprite(tex);
                pawnSprite.setScale(1.f / 3.f, 1.f / 3.f);
                sf::Vector2f offset = (CELL_SIZE - PAWN_SIZE) / 2.f;
                pawnSprite.setPosition(CELL_POS[r][c] + offset);
                target.draw(pawnSprite);
            }
        }
    }

    if (state.winner == 0 && currentMode == ActionMode::SlideCell) {
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (cellStates[r][c] == CellHighlight::DoubleSlide) {
                    int dr = state.emptyR - r;
                    int dc = state.emptyC - c;

                    sf::Sprite arrowSprite(doubleSlideArrowTexture);
                    sf::FloatRect local = arrowSprite.getLocalBounds();

                    arrowSprite.setOrigin(local.width / 2.f, local.height / 2.f);
                    arrowSprite.setScale(1.f / 3.f, 1.f / 3.f);
                    arrowSprite.setColor(sf::Color(255, 255, 255, fadeAlpha));

                    int midR = (r + state.emptyR) / 2;
                    int midC = (c + state.emptyC) / 2;
                    arrowSprite.setPosition(CELL_POS[midR][midC] + CELL_SIZE / 2.f);

                    if (dc == 2)       arrowSprite.setRotation(0.f);
                    else if (dc == -2) arrowSprite.setRotation(180.f);
                    else if (dr == 2)  arrowSprite.setRotation(90.f);
                    else if (dr == -2) arrowSprite.setRotation(-90.f);

                    target.draw(arrowSprite);
                }
            }
        }
    }

    if (state.winner != 0 && state.winLineType != WinLineType::None) {
        sf::Sprite lineSprite(winLineTextures[state.winLineType]);
        lineSprite.setScale(1.f / 3.f, 1.f / 3.f);

        sf::FloatRect lb = lineSprite.getGlobalBounds();
        if (state.winLineType == WinLineType::Horizontal && state.winLineIndex >= 0 && state.winLineIndex < 3) {
            sf::Vector2f rowCenter = CELL_POS[state.winLineIndex][1] + CELL_SIZE / 2.f;
            lineSprite.setPosition(rowCenter.x - lb.width / 2.f, rowCenter.y - lb.height / 2.f);
        } else if (state.winLineType == WinLineType::Vertical && state.winLineIndex >= 0 && state.winLineIndex < 3) {
            sf::Vector2f colCenter = CELL_POS[1][state.winLineIndex] + CELL_SIZE / 2.f;
            lineSprite.setPosition(colCenter.x - lb.width / 2.f, colCenter.y - lb.height / 2.f);
        } else {
            sf::Vector2f boardCenter = CELL_POS[1][1] + CELL_SIZE / 2.f;
            lineSprite.setPosition(boardCenter.x - lb.width / 2.f, boardCenter.y - lb.height / 2.f);
        }
        target.draw(lineSprite);
    }

    for (int i = 0; i < 3; ++i) {
        if (teamAReserve[i] == PawnHighlight::Empty) {
            sf::Sprite holeSprite(holeTexture);
            holeSprite.setScale(1.f / 3.f, 1.f / 3.f);
            holeSprite.setPosition(LEFT_RESERVE_POS[i]);
            target.draw(holeSprite);
        } else {
            sf::Sprite teamASprite(teamAPawnTextures[teamAReserve[i]]);
            teamASprite.setScale(1.f / 3.f, 1.f / 3.f);
            teamASprite.setPosition(LEFT_RESERVE_POS[i]);
            target.draw(teamASprite);
        }

        if (teamBReserve[i] == PawnHighlight::Empty) {
            sf::Sprite holeSprite(holeTexture);
            holeSprite.setScale(1.f / 3.f, 1.f / 3.f);
            holeSprite.setPosition(RIGHT_RESERVE_POS[i]);
            target.draw(holeSprite);
        } else {
            sf::Sprite teamBSprite(teamBPawnTextures[teamBReserve[i]]);
            teamBSprite.setScale(1.f / 3.f, 1.f / 3.f);
            teamBSprite.setPosition(RIGHT_RESERVE_POS[i]);
            target.draw(teamBSprite);
        }
    }

    sf::Sprite bannerSprite(bannerTextures[currentBanner]);
    bannerSprite.setScale(1.f / 3.f, 1.f / 3.f);
    bool isWinBanner = (currentBanner == TurnBanner::TeamAWin || currentBanner == TurnBanner::TeamBWin);
    bannerSprite.setPosition(isWinBanner ? BANNER_POS_WIN : BANNER_POS);
    target.draw(bannerSprite);

    placePawnBtn.drawShape(target);
    slideCellBtn.drawShape(target);
    movePawnBtn.drawShape(target);

    drawPanelWithShadow(target, pauseBtnBg);
    target.draw(pauseBar1);
    target.draw(pauseBar2);
    target.draw(pauseBar3);

    if (isPaused) {
        drawPanelWithShadow(target, pauseModalPanel);
        resumeBtn.drawShape(target);
        restartBtn.drawShape(target);
        menuBtn.drawShape(target);
    }

    if (showWinModal) {
        drawPanelWithShadow(target, winModalPanel);
        winReplayBtn.drawShape(target);
        winMenuBtn.drawShape(target);
        winViewBoardBtn.drawShape(target);
    }
}

void BoardUI::drawTexts(sf::RenderTarget& target) {
    ThemePalette pal = getThemePalette();

    if (config.VSmode == 1) {
        player1NameText.setFillColor(pal.textPrimary);
        player2NameText.setFillColor(pal.textPrimary);
        target.draw(player1NameText);
        target.draw(player2NameText);
    }

    placePawnBtn.drawText(target);
    slideCellBtn.drawText(target);
    movePawnBtn.drawText(target);

    if (isPaused) {
        target.draw(pauseTitleText);
        resumeBtn.drawText(target);
        restartBtn.drawText(target);
        menuBtn.drawText(target);
    }

    if (showWinModal) {
        target.draw(winTitleText);
        target.draw(winSubtitleText);
        winReplayBtn.drawText(target);
        winMenuBtn.drawText(target);
        winViewBoardBtn.drawText(target);
    }
}

void BoardUI::setConfig(const GameConfig& cfg) {
    isPaused = false;
    showWinModal = false;
    winModalDismissed = false;
    config = cfg;

    ThemePalette pal = getThemePalette();

    if (config.VSmode == 1 && boldFontPtr != nullptr) {
        player1NameText = createText(config.player1Name, *boldFontPtr, 24, pal.textPrimary, {0.f, 0.f});
        sf::FloatRect g1 = player1NameText.getGlobalBounds();
        player1NameText.setPosition(170.f - g1.left, 43.5f - (g1.top + g1.height / 2.f));

        player2NameText = createText(config.player2Name, *boldFontPtr, 24, pal.textPrimary, {0.f, 0.f});
        sf::FloatRect g2 = player2NameText.getGlobalBounds();
        player2NameText.setPosition(1109.f - (g2.left + g2.width), 43.5f - (g2.top + g2.height / 2.f));
    }

    ignoreNextSound = true;
    syncFromPython(BoardState{}, false);
}

bool BoardUI::isAITurn() const {
    if (state.winner != 0) return false;
    if (config.VSmode == 1) return false;
    if (config.VSmode == 3) return true;
    return config.playTheX ? isTeamATurn : !isTeamATurn;
}