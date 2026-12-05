//
// Created by ismail on 11/20/2026.
//

#ifndef FORCE3_BOARDUI_H
#define FORCE3_BOARDUI_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <array>
#include "button.h"
#include "svg.h"
#include "text.h"
#include "screen.h"
#include "theme.h"

enum class CellHighlight {
    None,
    Empty,
    Selected,
    DoubleSlide,
    Forbidden,
    Victory
};

enum class PawnHighlight {
    None,
    Empty,
    Selected,
    Victory
};

enum class TurnBanner {
    TeamATurn,
    TeamBTurn,
    TeamAWin,
    TeamBWin
};

enum class ActionMode {
    PlacePawn,
    SlideCell,
    MovePawn
};

enum class WinLineType {
    None,
    Horizontal,
    Vertical,
    DiagMain,
    DiagAnti
};

struct BoardState {
    int grid[3][3] = {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };
    int emptyR = 1;
    int emptyC = 1;
    int forbiddenR = -1;
    int forbiddenC = -1;
    int teamAReserveCount = 3;
    int teamBReserveCount = 3;
    bool isTeamATurn = true;
    int winner = 0; // 0 = en cours, 1 = Team A (Rouge/Blanc), 2 = Team B (Bleu/Noir)
    WinLineType winLineType = WinLineType::None;
    int winLineIndex = -1;
    int winCells[3][2] = { {-1, -1}, {-1, -1}, {-1, -1} };
};

struct PlayerMove {
    bool hasMove = false;
    ActionMode type = ActionMode::PlacePawn;
    int fromR = -1;
    int fromC = -1;
    int toR = -1;
    int toC = -1;
};

class BoardUI {
private:
    sf::ConvexShape topBar;
    sf::ConvexShape leftReservePanel;
    sf::ConvexShape boardPanel;
    sf::ConvexShape rightReservePanel;
    sf::ConvexShape bottomBar;

    std::map<CellHighlight, sf::Texture> cellTextures;
    std::map<PawnHighlight, sf::Texture> teamAPawnTextures;
    std::map<PawnHighlight, sf::Texture> teamBPawnTextures;
    sf::Texture holeTexture;
    std::map<TurnBanner, sf::Texture> bannerTextures;
    std::map<WinLineType, sf::Texture> winLineTextures;
    sf::Texture doubleSlideArrowTexture;

    int grid[3][3] = {{0}};
    CellHighlight cellStates[3][3];
    PawnHighlight pawnStates[3][3];
    PawnHighlight teamAReserve[3] = { PawnHighlight::None, PawnHighlight::None, PawnHighlight::None };
    PawnHighlight teamBReserve[3] = { PawnHighlight::None, PawnHighlight::None, PawnHighlight::None };

    TurnBanner currentBanner = TurnBanner::TeamATurn;
    ActionMode currentMode = ActionMode::PlacePawn;
    bool isTeamATurn = true;
    int selectedR = -1, selectedC = -1;

    BoardState state;

    Button placePawnBtn;
    Button slideCellBtn;
    Button movePawnBtn;

    sf::Clock blinkClock;
    sf::Clock aiThinkClock;
    float aiMoveDelay = 2.f;

    sf::Text player1NameText;
    sf::Text player2NameText;
    const sf::Font* boldFontPtr = nullptr;

    // Bouton Pause (hamburger en haut à gauche)
    sf::ConvexShape pauseBtnBg;
    sf::ConvexShape pauseBar1;
    sf::ConvexShape pauseBar2;
    sf::ConvexShape pauseBar3;
    bool pauseHovered = false;

    // Menu Pause
    bool isPaused = false;
    sf::ConvexShape pauseModalPanel;
    sf::Text pauseTitleText;
    Button resumeBtn;
    Button restartBtn;
    Button menuBtn;

    // Fenêtre de fin de partie (Victoire)
    sf::Clock winDelayClock;
    float winModalDelay = 2.5f;
    bool showWinModal = false;
    bool winModalDismissed = false;
    sf::ConvexShape winModalPanel;
    sf::Text winTitleText;
    sf::Text winSubtitleText;
    Button winReplayBtn;
    Button winViewBoardBtn;
    Button winMenuBtn;

    // Effets sonores
    sf::SoundBuffer placeBuffer;
    sf::SoundBuffer slideBuffer;
    sf::SoundBuffer moveBuffer;
    sf::SoundBuffer winBuffer;

    sf::Sound placeSound;
    sf::Sound slideSound;
    sf::Sound moveSound;
    sf::Sound winSound;

    bool ignoreNextSound = true;

    sf::ConvexShape makeRoundedRect(sf::Vector2f pos, sf::Vector2f size, float radius, sf::Color fill);
    void refreshActionButtons();
    void refreshHighlights();
    void updateWinTexts();

public:
    GameConfig config;
    PlayerMove pendingMove;
    bool readyForAIMove = false;
    bool resetRequested = false;

    BoardUI(const sf::Font& fontBold, const sf::Font& fontSemiBold);

    void applyTheme();
    void setConfig(const GameConfig& cfg);
    bool isAITurn() const;
    void syncFromPython(const BoardState& st, bool playAudio = true);
    void handleEvent(const sf::Event& event, sf::RenderWindow& window, Screen& currentScreen);
    void update(const sf::RenderWindow& window);
    void drawShapes(sf::RenderTarget& target);
    void drawTexts(sf::RenderTarget& target);
};

#endif //FORCE3_BOARDUI_H