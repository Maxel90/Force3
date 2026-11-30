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

TextInput::TextInput(sf::Vector2f position, sf::Vector2f size, float radius,
    const std::string& label, const std::string& placeholderText,
    sf::Color themeColor, const sf::Font& labelFont, const sf::Font& inputFont)
    : placeholder(placeholderText), accentColor(themeColor)
{
    createRoundedBox(size, radius);
    box.setPosition(position);
    box.setFillColor(sf::Color(18, 18, 20, 200));
    box.setOutlineThickness(2.f);
    box.setOutlineColor(sf::Color(themeColor.r, themeColor.g, themeColor.b, 160));

    // Pastille de couleur à gauche du champ
    float dotRadius = 7.f;
    colorDot.setRadius(dotRadius);
    colorDot.setFillColor(themeColor);
    colorDot.setPosition(position.x + 20.f, position.y + (size.y - dotRadius * 2.f) / 2.f);

    // Petit titre au-dessus du champ ("NOM DU JOUEUR ROUGE" / "BLEU")
    labelText.setFont(labelFont);
    labelText.setString(label);
    labelText.setCharacterSize(13 * 3);
    labelText.setScale(1.f / 3.f, 1.f / 3.f);
    labelText.setFillColor(themeColor);
    labelText.setPosition(position.x + 4.f, position.y - 24.f);

    // Texte tapé à l'intérieur du champ
    inputText.setFont(inputFont);
    inputText.setCharacterSize(18 * 3);
    inputText.setScale(1.f / 3.f, 1.f / 3.f);
    inputText.setPosition(position.x + 46.f, position.y + (size.y - 22.f) / 2.f);
    updateDisplayText();
}

void TextInput::setTheme(const std::string& label, sf::Color newAccentColor, sf::Color newBoxFill, sf::Color newTextColor) {
    accentColor = newAccentColor;
    activeTextColor = newTextColor;

    labelText.setString(label);
    labelText.setFillColor(accentColor);
    colorDot.setFillColor(accentColor);

    box.setFillColor(sf::Color(newBoxFill.r, newBoxFill.g, newBoxFill.b, 220));
    box.setOutlineColor(isFocused
        ? accentColor
        : sf::Color(accentColor.r, accentColor.g, accentColor.b, 180));

    updateDisplayText();
}

void TextInput::createRoundedBox(sf::Vector2f size, float radius) {
    const int pointsPerCorner = 12;
    box.setPointCount(pointsPerCorner * 4);
    int index = 0;

    sf::Vector2f centers[4] = {
        {size.x - radius, radius},
        {radius, radius},
        {radius, size.y - radius},
        {size.x - radius, size.y - radius}
    };

    for (int corner = 0; corner < 4; ++corner) {
        float startAngle = corner * 90.f;
        for (int i = 0; i < pointsPerCorner; ++i) {
            float angle = (startAngle + (i * 90.f) / (pointsPerCorner - 1)) * 3.14159265f / 180.f;
            box.setPoint(index++, {
                centers[corner].x + std::cos(angle) * radius,
                centers[corner].y - std::sin(angle) * radius
            });
        }
    }
}

void TextInput::updateDisplayText() {
    if (value.empty()) {
        inputText.setString(isFocused ? "|" : placeholder);
        inputText.setFillColor(sf::Color(210, 210, 215, 190));
    } else {
        inputText.setString(isFocused ? value + "|" : value);
        inputText.setFillColor(activeTextColor);
    }
}

void TextInput::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f mousePos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
        isFocused = box.getGlobalBounds().contains(mousePos);

        box.setOutlineThickness(isFocused ? 3.f : 2.f);
        box.setOutlineColor(isFocused
            ? accentColor
            : sf::Color(accentColor.r, accentColor.g, accentColor.b, 180));
        updateDisplayText();
    }

    if (isFocused && event.type == sf::Event::TextEntered) {
        sf::Uint32 unicode = event.text.unicode;
        if (unicode == 8) {
            if (!value.empty()) value.pop_back();
        } else if (unicode >= 32 && unicode < 127 && value.size() < maxLength) {
            value += static_cast<char>(unicode);
        }
        updateDisplayText();
    }
}

void TextInput::drawShape(sf::RenderTarget& target) {
    target.draw(box);
    target.draw(colorDot);
}

void TextInput::drawText(sf::RenderTarget& target) {
    target.draw(labelText);
    target.draw(inputText);
}