//
// Created by ismail on 11/20/2026.
//

#ifndef FORCE3_BUTTON_H
#define FORCE3_BUTTON_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Button {
public:
    Button(
        sf::Vector2f position,
        sf::Vector2f size,
        float cornerRadius,
        const std::string& text,
        const sf::Font& font,
        unsigned int charSize,
        sf::Color bgColor,
        sf::Color hoverColor,
        sf::Color textColor,
        sf::Color outlineColor,
        bool glowAlways = false,
        bool hasGlow = true
    );

    void update(const sf::RenderWindow& window);
    void drawShape(sf::RenderTarget& target); // Dessine uniquement le halo, le contour et le fond
    void drawText(sf::RenderTarget& target);  // Dessine uniquement le texte
    bool isClicked(const sf::Event& event, const sf::RenderWindow& window);

    // Permet de changer l'apparence d'un bouton (sélectionné, non sélectionné, grisé)
    void setStyle(sf::Color bgColor, sf::Color hoverColor, sf::Color textColor, sf::Color outlineColor);
    void setEnabled(bool enabled);

private:
    sf::ConvexShape shape;
    sf::ConvexShape outlineShape;
    std::vector<sf::ConvexShape> glowLayers;
    sf::Text label;

    sf::Color defaultColor;
    sf::Color hoverColor;
    bool glowAlways;
    bool hasGlow;
    bool showGlow;
    bool isEnabled = true;

    bool isMouseOver(const sf::RenderWindow& window);
    sf::ConvexShape createRoundedRect(sf::Vector2f pos, sf::Vector2f size, float radius);
};

#endif //FORCE3_BUTTON_H
