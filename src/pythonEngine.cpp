//
// Created by ismail on 11/30/2026.
//

#include "pythonEngine.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

PythonEngine::PythonEngine() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    try {
        py::module_ sys = py::module_::import("sys");
        sys.attr("path").attr("insert")(0, "IA");
        force3Module = py::module_::import("projet");
        iaModule     = py::module_::import("IA");
        iaInstance   = iaModule.attr("IA")();
        resetGame();
    } catch (const py::error_already_set& e) {
        std::cerr << "[PythonEngine] Erreur initialisation Python : " << e.what() << std::endl;
    }
}

void PythonEngine::resetGame() {
    try {
        gameInstance = force3Module.attr("Force3")();
    } catch (const py::error_already_set& e) {
        std::cerr << "[PythonEngine] Erreur resetGame : " << e.what() << std::endl;
    }
}

bool PythonEngine::applyPlayerMove(const PlayerMove& move) {
    if (!move.hasMove || gameInstance.is_none()) return false;

    try {
        bool success = false;
        if (move.type == ActionMode::PlacePawn) {
            int idx = move.toR * 3 + move.toC;
            success = gameInstance.attr("place_pawn")(idx).cast<bool>();
        }
        else if (move.type == ActionMode::MovePawn) {
            int fromIdx = move.fromR * 3 + move.fromC;
            int toIdx = move.toR * 3 + move.toC;
            success = gameInstance.attr("move_pawn")(fromIdx, toIdx).cast<bool>();
        }
        else if (move.type == ActionMode::SlideCell) {
            int dr = std::abs(move.fromR - move.toR);
            int dc = std::abs(move.fromC - move.toC);

            if (dr + dc == 2 && (dr == 0 || dc == 0)) {
                // Double glissement : on passe l'indice de la case intermédiaire ("first")
                int midR = (move.fromR + move.toR) / 2;
                int midC = (move.fromC + move.toC) / 2;
                int firstIdx = midR * 3 + midC;
                success = gameInstance.attr("double_move_square")(firstIdx).cast<bool>();
            } else {
                // Glissement simple
                int fromIdx = move.fromR * 3 + move.fromC;
                success = gameInstance.attr("move_square")(fromIdx).cast<bool>();
            }
        }
        return success;
    } catch (const py::error_already_set& e) {
        std::cerr << "[PythonEngine] Erreur applyPlayerMove : " << e.what() << std::endl;
        return false;
    }
}

bool PythonEngine::playAIMove(int difficulty) {
    if (gameInstance.is_none() || iaInstance.is_none()) return false;

    try {
        if (gameInstance.attr("game_over")().cast<bool>()) return false;

        int depth = 3; // 1 = Facile
        if (difficulty == 2) depth = 5;      // 2 = Moyen
        else if (difficulty == 3) depth = 7; // 3 = Difficile

        std::string curPlayer = gameInstance.attr("current_player").cast<std::string>();
        py::object chosenMove = py::none();

        if (curPlayer == "white") {
            chosenMove = iaInstance.attr("MinMax")(gameInstance, depth);
        } else {
            py::tuple res = iaInstance.attr("MinValue")(gameInstance, depth, -1e9, 1e9);
            chosenMove = res[1];
        }

        std::cout << "[IA] Joueur=" << curPlayer
                  << " | Diff=" << difficulty << " (depth=" << depth << ")"
                  << " | Coup=" << std::string(py::str(chosenMove)) << std::endl;

        if (chosenMove.is_none()) return false;

        return gameInstance.attr("play_move")(chosenMove).cast<bool>();
    } catch (const py::error_already_set& e) {
        std::cerr << "[PythonEngine] Erreur playAIMove : " << e.what() << std::endl;
        return false;
    }
}

bool PythonEngine::playRandomAIMove() {
    if (gameInstance.is_none()) return false;

    try {
        if (gameInstance.attr("game_over")().cast<bool>()) return false;

        py::list moves = gameInstance.attr("possible_moves")();
        if (moves.empty()) return false;

        size_t randomIdx = static_cast<size_t>(std::rand()) % moves.size();
        py::object chosenMove = moves[randomIdx];
        return gameInstance.attr("play_move")(chosenMove).cast<bool>();
    } catch (const py::error_already_set& e) {
        std::cerr << "[PythonEngine] Erreur playRandomAIMove : " << e.what() << std::endl;
        return false;
    }
}

void PythonEngine::computeWinLine(BoardState& st) {
    if (st.winner == 0) return;

    const int lines[8][3][2] = {
        {{0,0}, {0,1}, {0,2}}, // Horizontal 0
        {{1,0}, {1,1}, {1,2}}, // Horizontal 1
        {{2,0}, {2,1}, {2,2}}, // Horizontal 2
        {{0,0}, {1,0}, {2,0}}, // Vertical 0
        {{0,1}, {1,1}, {2,1}}, // Vertical 1
        {{0,2}, {1,2}, {2,2}}, // Vertical 2
        {{0,0}, {1,1}, {2,2}}, // DiagMain
        {{0,2}, {1,1}, {2,0}}  // DiagAnti
    };

    for (int i = 0; i < 8; ++i) {
        int a = st.grid[lines[i][0][0]][lines[i][0][1]];
        int b = st.grid[lines[i][1][0]][lines[i][1][1]];
        int c = st.grid[lines[i][2][0]][lines[i][2][1]];
        if (a == st.winner && b == st.winner && c == st.winner) {
            for (int k = 0; k < 3; ++k) {
                st.winCells[k][0] = lines[i][k][0];
                st.winCells[k][1] = lines[i][k][1];
            }
            if (i < 3) {
                st.winLineType = WinLineType::Horizontal;
                st.winLineIndex = i;
            } else if (i < 6) {
                st.winLineType = WinLineType::Vertical;
                st.winLineIndex = i - 3;
            } else if (i == 6) {
                st.winLineType = WinLineType::DiagMain;
                st.winLineIndex = 0;
            } else {
                st.winLineType = WinLineType::DiagAnti;
                st.winLineIndex = 0;
            }
            return;
        }
    }
}

BoardState PythonEngine::getBoardState() {
    BoardState st;
    if (gameInstance.is_none()) return st;

    try {
        py::list board = gameInstance.attr("get_board")();
        for (int i = 0; i < 9; ++i) {
            int r = i / 3;
            int c = i % 3;
            py::object cell = board[i];
            bool hasSquare = cell.attr("square").cast<bool>();

            if (!hasSquare) {
                st.grid[r][c] = -1;
                st.emptyR = r;
                st.emptyC = c;
            } else {
                py::object pawnObj = cell.attr("pawn");
                if (pawnObj.is_none()) {
                    st.grid[r][c] = 0;
                } else {
                    std::string pawnStr = pawnObj.cast<std::string>();
                    st.grid[r][c] = (pawnStr == "white") ? 1 : 2;
                }
            }
        }

        int whitePlaced = gameInstance.attr("number_white_pawn").cast<int>();
        int blackPlaced = gameInstance.attr("number_black_pawn").cast<int>();
        st.teamAReserveCount = std::max(0, 3 - whitePlaced);
        st.teamBReserveCount = std::max(0, 3 - blackPlaced);

        std::string curPlayer = gameInstance.attr("current_player").cast<std::string>();
        st.isTeamATurn = (curPlayer == "white");

        if (py::hasattr(gameInstance, "forbidden_double_move")) {
            py::object forbiddenObj = gameInstance.attr("forbidden_double_move");
            if (!forbiddenObj.is_none()) {
                py::tuple forb = forbiddenObj.cast<py::tuple>();
                int emptyIdx = forb[0].cast<int>();
                int firstIdx = forb[1].cast<int>();
                int forbiddenDestIdx = 2 * firstIdx - emptyIdx;
                st.forbiddenR = forbiddenDestIdx / 3;
                st.forbiddenC = forbiddenDestIdx % 3;
            }
        }

        if (st.forbiddenR == -1 && py::hasattr(gameInstance, "forbidden_simple_move")) {
            py::object forbiddenSimpleObj = gameInstance.attr("forbidden_simple_move");
            if (!forbiddenSimpleObj.is_none()) {
                py::tuple forb = forbiddenSimpleObj.cast<py::tuple>();
                int forbiddenStartIdx = forb[1].cast<int>();
                st.forbiddenR = forbiddenStartIdx / 3;
                st.forbiddenC = forbiddenStartIdx % 3;
            }
        }

        py::object winnerObj = gameInstance.attr("get_winner")();
        if (!winnerObj.is_none()) {
            std::string winStr = winnerObj.cast<std::string>();
            st.winner = (winStr == "white") ? 1 : 2;
            computeWinLine(st);
        } else {
            st.winner = 0;
        }
    } catch (const py::error_already_set& e) {
        std::cerr << "[PythonEngine] Erreur getBoardState : " << e.what() << std::endl;
    }
    return st;
}