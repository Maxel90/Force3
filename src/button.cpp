//
// Created by ismail on 11/20/2026.
//

#include "button.h"
#include "theme.h"
#include <cmath>

Button::Button(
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
    bool glowAlways,
    bool hasGlow,
    sf::Color glowColor,
    float glowIntensity
) : defaultColor(bgColor),
    hoverColor(hoverColor),
    glowAlways(glowAlways),
    hasGlow(hasGlow),
    showGlow(glowAlways && hasGlow) {

    // 1. Contour lisse derrière le bouton
    float border = 3.f;
    outlineShape = createRoundedRect(
        sf::Vector2f(position.x - border, position.y - border),
        sf::Vector2f(size.x + border * 2.f, size.y + border * 2.f),
        cornerRadius + border
    );
    outlineShape.setFillColor(outlineColor);

    // 2. Corps principal arrondi
    shape = createRoundedRect(position, size, cornerRadius);
    shape.setFillColor(defaultColor);

    // 3. Halo lumineux (si activé)
    if (hasGlow) {
        for (int i = 1; i <= 6; ++i) {
            float expand = i * 2.5f;
            sf::Vector2f glowPos(position.x - expand, position.y - expand);
            sf::Vector2f glowSize(size.x + expand * 2.f, size.y + expand * 2.f);
            glowLayers.push_back(createRoundedRect(glowPos, glowSize, cornerRadius + expand));
        }
        sf::Color finalGlow = (glowColor == sf::Color::Transparent) ? outlineColor : glowColor;
        updateGlow(finalGlow, glowIntensity);
    }

    // 4. Texte centré
    label.setFont(font);
    label.setString(text);
    label.setCharacterSize(charSize * 2);
    label.setScale(0.5f, 0.5f);
    label.setFillColor(textColor);

    sf::FloatRect bounds = label.getLocalBounds();
    label.setOrigin(
        std::round(bounds.left + bounds.width / 2.0f),
        std::round(bounds.top + bounds.height / 2.0f)
    );
    label.setPosition(
        std::round(position.x + size.x / 2.0f),
        std::round(position.y + size.y / 2.0f)
    );
}

void Button::playClickSound() {
    static sf::SoundBuffer clickBuffer;
    static sf::Sound clickSound;
    static bool initialized = false;

    if (!initialized) {
        initialized = true;
        if (clickBuffer.loadFromFile("assets/sounds/click.wav")) {
            clickSound.setBuffer(clickBuffer);
        }
    }
    if (clickSound.getBuffer() != nullptr) {
        clickSound.play();
    }
}

void Button::updateGlow(sf::Color color, float intensity) {
    for (size_t i = 0; i < glowLayers.size(); ++i) {
        float baseAlpha = (45.f - ((i + 1) * 6.f)) * intensity;
        if (baseAlpha > 255.f) baseAlpha = 255.f;
        if (baseAlpha < 0.f)   baseAlpha = 0.f;

        sf::Uint8 alpha = (color.a == 0) ? 0 : static_cast<sf::Uint8>(baseAlpha);
        glowLayers[i].setFillColor(sf::Color(color.r, color.g, color.b, alpha));
    }
}

sf::ConvexShape Button::createRoundedRect(sf::Vector2f pos, sf::Vector2f size, float radius) {
    const int cornerPoints = 200;
    sf::ConvexShape roundedRect;
    roundedRect.setPointCount(cornerPoints * 4);

    if (radius > size.x / 2.f) radius = size.x / 2.f;
    if (radius > size.y / 2.f) radius = size.y / 2.f;

    sf::Vector2f centers[4] = {
        {pos.x + size.x - radius, pos.y + size.y - radius},
        {pos.x + radius,          pos.y + size.y - radius},
        {pos.x + radius,          pos.y + radius},
        {pos.x + size.x - radius, pos.y + radius}
    };

    int index = 0;
    for (int corner = 0; corner < 4; ++corner) {
        float startAngle = corner * 90.f;
        for (int i = 0; i < cornerPoints; ++i) {
            float angle = (startAngle + (i * 90.f / (cornerPoints - 1))) * 3.14159265f / 180.f;
            float x = centers[corner].x + std::cos(angle) * radius;
            float y = centers[corner].y + std::sin(angle) * radius;
            roundedRect.setPoint(index++, sf::Vector2f(x, y));
        }
    }
    return roundedRect;
}

bool Button::isMouseOver(const sf::RenderWindow& window) {
    sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
    sf::Vector2f worldPos = window.mapPixelToCoords(pixelPos);
    return shape.getGlobalBounds().contains(worldPos);
}

void Button::update(const sf::RenderWindow& window) {
    if (!isEnabled) {
        showGlow = false;
        return;
    }

    if (isMouseOver(window)) {
        showGlow = hasGlow;

        if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
            shape.setFillColor(hoverColor);
        } else {
            shape.setFillColor(defaultColor);
        }
    } else {
        shape.setFillColor(defaultColor);
        showGlow = glowAlways && hasGlow;
    }
}

void Button::drawShape(sf::RenderTarget& target) {
    if (showGlow) {
        for (const auto& layer : glowLayers) {
            target.draw(layer);
        }
    }
    target.draw(outlineShape);
    target.draw(shape);
}

void Button::drawText(sf::RenderTarget& target) {
    target.draw(label);
}

bool Button::isClicked(const sf::Event& event, const sf::RenderWindow& window) {
    if (!isEnabled) return false;

    if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
        if (isMouseOver(window)) {
            playClickSound();
            return true;
        }
    }
    return false;
}

void Button::setStyle(sf::Color newBg, sf::Color newHover, sf::Color newText, sf::Color newOutline, sf::Color newGlowColor, float newGlowIntensity) {
    defaultColor = newBg;
    hoverColor = newHover;
    shape.setFillColor(defaultColor);
    outlineShape.setFillColor(newOutline);
    label.setFillColor(newText);

    sf::Color finalGlow = (newGlowColor == sf::Color::Transparent)
        ? getThemePalette().btnGlow
        : newGlowColor;
    updateGlow(finalGlow, newGlowIntensity);
}

void Button::setEnabled(bool enabled) {
    isEnabled = enabled;
}

void Button::setText(const std::string& newText) {
    label.setString(newText);
    sf::FloatRect bounds = label.getLocalBounds();
    label.setOrigin(
        std::round(bounds.left + bounds.width / 2.0f),
        std::round(bounds.top + bounds.height / 2.0f)
    );
}