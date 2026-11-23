//
// Created by ismail on 11/23/2026.
//
#include "text.h"
#include <cmath>

sf::Text createText(const std::string& str, const sf::Font& font, unsigned int size, sf::Color color, sf::Vector2f pos) {
    sf::Text text(str, font, size * 2); // Taille x2 pour la netteté
    text.setScale(0.5f, 0.5f);          // Réduit à la taille normale
    text.setFillColor(color);

    // On cale l'origine sur le vrai haut-gauche des lettres (sans la marge invisible de SFML)
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(std::round(bounds.left), std::round(bounds.top));

    // Tu mets directement les chiffres X et Y de Figma !
    text.setPosition(std::round(pos.x), std::round(pos.y));
    return text;
}