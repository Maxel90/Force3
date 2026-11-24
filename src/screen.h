//
// Created by ismail on 11/23/2026.
//

#ifndef FORCE3_SCREEN_H
#define FORCE3_SCREEN_H

enum class Screen {
    Menu,
    SelectMode,
    PvPOptions,
    PvAIOptions,
    AIvAIOptions,
    Game
};

struct GameConfig {
    int VSmode = 1;      // 1 = 1V1 , 2= 1vsIA, 3 = IAvIA

    int AILevel = 1;      // 1 = facile , 2 = moyen, 3 = difficile
    int AILevel2 = 1;    // pour l'IA n°2 IAvsIA (IA bleu) 1 = facile , 2 = moyen, 3 = difficile

    bool playTheX = false; // false = red true = blue pour Joueur vs IA

    std::string player1Name = "Joueur 1";
    std::string player2Name = "Joueur 2";
};

#endif //FORCE3_SCREEN_H
