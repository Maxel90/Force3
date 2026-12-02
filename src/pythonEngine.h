//
// Created by ismail on 11/30/2026.
//

#ifndef FORCE3_PYTHONENGINE_H
#define FORCE3_PYTHONENGINE_H

#include <pybind11/embed.h>
#include <string>
#include "boardUI.h"

namespace py = pybind11;

class PythonEngine {
private:
    py::scoped_interpreter guard{};
    py::module_ force3Module;
    py::object gameInstance;
    py::module_ iaModule;
    py::object iaInstance;


    void computeWinLine(BoardState& st);

public:
    PythonEngine();

    void resetGame();
    bool applyPlayerMove(const PlayerMove& move);
    bool playAIMove(int difficulty);
    bool playRandomAIMove(); // Permet de tester 1vIA / IAvIA en attendant son IA
    BoardState getBoardState();
};

#endif //FORCE3_PYTHONENGINE_H