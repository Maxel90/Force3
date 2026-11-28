//
// Created by ismail on 11/26/2026.
//

#ifndef FORCE3_GAMECONFIG_H
#define FORCE3_GAMECONFIG_H

#pragma once
#include <string>

enum class GameMode {
    PvP,    // Joueur contre Joueur
    PvAI,   // Joueur contre IA
    AIvAI   // IA contre IA
};

enum class AIDifficulty {
    Easy,
    Medium,
    Hard
};

struct GameConfig {
    GameMode mode = GameMode::PvP;

    // Paramètres Joueur vs Joueur
    std::string redPlayerName = "Rouge";
    std::string bluePlayerName = "Bleu";

    // Paramètres IA
    bool humanIsRed = true;
    AIDifficulty aiRedDifficulty = AIDifficulty::Medium;
    AIDifficulty aiBlueDifficulty = AIDifficulty::Medium;
    float aiMoveDelay = 0.8f; // Temps de réflexion visuel en secondes (PvAI et AIvAI)
};

#endif //FORCE3_GAMECONFIG_H
