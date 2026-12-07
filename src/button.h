//
// Created by ismail on 11/20/2026.
//

#ifndef FORCE3_BUTTON_H
#define FORCE3_BUTTON_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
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
        bool hasGlow = true,
        sf::Color glowColor = sf::Color::Transparent, // Si Transparent, prend outlineColor par défaut
        float glowIntensity = 1.0f                    // Puissance du halo (0.0f à 2.0f+)
    );

    void update(const sf::RenderWindow& window);
    void drawShape(sf::RenderTarget& target);
    void drawText(sf::RenderTarget& target);
    bool isClicked(const sf::Event& event, const sf::RenderWindow& window);
    static void playClickSound();

    void setStyle(
        sf::Color bgColor,
        sf::Color hoverColor,
        sf::Color textColor,
        sf::Color outlineColor,
        sf::Color glowColor = sf::Color::Transparent,
        float glowIntensity = 1.0f
    );
    void setEnabled(bool enabled);
    void setText(const std::string& newText);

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

    void updateGlow(sf::Color color, float intensity); // Helper interne
    bool isMouseOver(const sf::RenderWindow& window);
    sf::ConvexShape createRoundedRect(sf::Vector2f pos, sf::Vector2f size, float radius);
};

#endif //FORCE3_BUTTON_H