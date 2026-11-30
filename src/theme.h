//
// Created by ismail on 11/28/2026.
//

#ifndef FORCE3_THEME_H
#define FORCE3_THEME_H

#include <SFML/Graphics.hpp>
#include <string>

enum class ThemeType {
    DarkRedBlue,      // Thème sombre (Rouge & Bleu)
    LightWhiteBlack   // Thème crème & marron (Blanc & Noir)
};

struct ThemePalette {
    ThemeType type;

    // Dossier racine des SVG propres au thème ("assets/images/red&blue/" ou "assets/images/white&black/")
    std::string imageFolder; // "assets/images/red&blue/" ou "assets/images/white&black/"
    std::string teamAPrefix; // "red" ou "white"
    std::string teamBPrefix; // "blue" ou "black"

    // Couleurs de fond et de panneaux
    sf::Color windowBg;
    sf::Color panelBg;
    sf::Color panelHoverBg;
    sf::Color modalBg;

    // Boutons standards (menus, options, pause, victoire)
    sf::Color btnNormalBg;
    sf::Color btnHoverBg;
    sf::Color btnOutline;
    sf::Color btnText;
    sf::Color btnGlow;

    // Boutons d'action du plateau (Poser, Glisser, Déplacer)
    sf::Color actionInactiveBg;
    sf::Color actionHoverBg;
    sf::Color actionDisabledBg;
    sf::Color actionDisabledText;
    sf::Color actionInactiveText;
    sf::Color actionSelectedBg;
    sf::Color actionSelectedAccent; // Bordure + texte doré

    // Textes et équipes
    sf::Color textPrimary;
    sf::Color teamAColor;   // Rouge ou Blanc
    sf::Color teamBColor;   // Bleu ou Noir
    sf::Color victoryColor; // Vert dans les deux thèmes
};

inline ThemeType& activeThemeRef() {
    static ThemeType current = ThemeType::LightWhiteBlack;
    return current;
}

inline ThemeType getCurrentTheme() {
    return activeThemeRef();
}

inline void setCurrentTheme(ThemeType theme) {
    activeThemeRef() = theme;
}

inline void toggleCurrentTheme() {
    activeThemeRef() = (activeThemeRef() == ThemeType::DarkRedBlue)
        ? ThemeType::LightWhiteBlack
        : ThemeType::DarkRedBlue;
}

inline ThemePalette getThemePalette(ThemeType theme = getCurrentTheme()) {
    if (theme == ThemeType::LightWhiteBlack) {
        // Thème Crème (#DFD0C0) & Marron (#A68057) — Blanc & Noir
        return ThemePalette{
            ThemeType::LightWhiteBlack,
            "assets/images/white&black/",
            "white",
            "black",
            sf::Color(0xC9, 0xB2, 0x99), // windowBg (#C9B299) C9B299
            sf::Color(0xA6, 0x80, 0x57), // panelBg (#A68057)
            sf::Color(0xB8, 0x91, 0x67), // panelHoverBg
            sf::Color(0x8C, 0x6A, 0x45), // modalBg

            sf::Color(112, 85, 57), // btnNormalBg
            sf::Color(0x91, 0x6E, 0x48), // btnHoverBg
            sf::Color(65,65,65), // btnOutline
            sf::Color::White,            // btnText
            sf::Color(65, 65, 65), // btnGlow


            sf::Color(0x6E, 0x51, 0x32), // actionInactiveBg
            sf::Color(0x88, 0x66, 0x42), // actionHoverBg
            sf::Color(0x8E, 0x6B, 0x46), // actionDisabledBg
            sf::Color(0xC2, 0xAA, 0x91), // actionDisabledText
            sf::Color(0xF5, 0xEB, 0xE0), // actionInactiveText
            sf::Color(0x5A, 0x42, 0x28), // actionSelectedBg
            sf::Color(255, 200, 87),     // actionSelectedAccent

            sf::Color::White,            // textPrimary
            sf::Color(245, 245, 245),    // teamAColor (Blanc)
            sf::Color(35, 35, 40),       // teamBColor (Noir)
            sf::Color(46, 204, 113)      // victoryColor (Vert)
        };
    }

    // Thème Sombre exact extrait de boardUI.cpp — Rouge & Bleu
    return ThemePalette{
        ThemeType::DarkRedBlue,
        "assets/images/red&blue/",
        "red",
        "blue",
        sf::Color(0x22, 0x22, 0x27),     // windowBg (#222227)
        sf::Color(24, 24, 24),           // panelBg (#181818)
        sf::Color(40, 40, 45),           // panelHoverBg
        sf::Color(24, 24, 28),           // modalBg

        sf::Color(18, 18, 18),           // btnNormalBg
        sf::Color(50, 50, 58),           // btnHoverBg
        sf::Color::White,                // btnOutline
        sf::Color::White,                // btnText
        sf::Color::White, // btnGlow

        sf::Color(16, 16, 16),           // actionInactiveBg
        sf::Color(38, 38, 42),           // actionHoverBg
        sf::Color(20, 20, 22),           // actionDisabledBg
        sf::Color(65, 68, 78),           // actionDisabledText
        sf::Color(138, 144, 162),        // actionInactiveText
        sf::Color(86, 72, 45),           // actionSelectedBg
        sf::Color(255, 200, 87),         // actionSelectedAccent

        sf::Color::White,                // textPrimary
        sf::Color(229, 72, 77),          // teamAColor (Rouge)
        sf::Color(59, 130, 246),         // teamBColor (Bleu)
        sf::Color(46, 204, 113)          // victoryColor (Vert)
    };
}

#endif //FORCE3_THEME_H