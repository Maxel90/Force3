//
// Created by ismail on 11/24/2026.
//

#ifndef FORCE3_SVG_H
#define FORCE3_SVG_H

#include <SFML/Graphics.hpp>
#include <string>

// Charge un fichier SVG et le convertit en sf::Texture aux dimensions souhaitées (en pixels)
bool loadSVG(sf::Texture& texture, const std::string& filepath, unsigned int targetWidth, unsigned int targetHeight);

#endif //FORCE3_SVG_H
