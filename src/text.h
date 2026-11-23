//
// Created by ismail on 11/23/2026.
//

#ifndef FORCE3_TEXT_H
#define FORCE3_TEXT_H

#include <SFML/Graphics.hpp>
#include <string>

sf::Text createText(const std::string& str, const sf::Font& font, unsigned int size, sf::Color color, sf::Vector2f pos);

#endif //FORCE3_TEXT_H