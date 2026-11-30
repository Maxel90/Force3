//
// Created by ismail on 11/23/2026.
//

#ifndef FORCE3_TEXT_H
#define FORCE3_TEXT_H

#include <SFML/Graphics.hpp>
#include <string>

sf::Text createText(const std::string& str, const sf::Font& font, unsigned int size, sf::Color color, sf::Vector2f pos);

class TextInput {
private:
    sf::ConvexShape box;
    sf::CircleShape colorDot;
    sf::Text labelText;
    sf::Text inputText;

    std::string value;
    std::string placeholder;
    sf::Color accentColor;
    sf::Color activeTextColor = sf::Color::White;
    bool isFocused = false;
    size_t maxLength = 16;

    void createRoundedBox(sf::Vector2f size, float radius);
    void updateDisplayText();

public:
    TextInput(sf::Vector2f position, sf::Vector2f size, float radius,
        const std::string& label, const std::string& placeholderText,
        sf::Color themeColor, const sf::Font& labelFont, const sf::Font& inputFont);

    void setTheme(const std::string& label, sf::Color newAccentColor, sf::Color newBoxFill, sf::Color newTextColor);
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void drawShape(sf::RenderTarget& target);
    void drawText(sf::RenderTarget& target);

    std::string getValue() const { return value.empty() ? placeholder : value; }
};

#endif //FORCE3_TEXT_H