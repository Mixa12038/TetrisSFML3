#pragma once
#include <array>
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>

namespace tetris {

using Shape = std::array<sf::Vector2i, 4>;

inline const std::array<Shape, 7> SHAPES = {{
    {{{0,0}, {1,0}, {2,0}, {3,0}}},   // I
    {{{0,0}, {1,0}, {0,1}, {1,1}}},   // O
    {{{0,0}, {1,0}, {2,0}, {1,1}}},   // T
    {{{1,0}, {2,0}, {0,1}, {1,1}}},   // S
    {{{0,0}, {1,0}, {1,1}, {2,1}}},   // Z
    {{{0,0}, {0,1}, {1,1}, {2,1}}},   // J
    {{{2,0}, {0,1}, {1,1}, {2,1}}}    // L
}};

inline const std::array<sf::Color, 7> SHAPE_COLORS = {
    sf::Color(0, 255, 255),
    sf::Color(255, 255, 0),
    sf::Color(128, 0, 128),
    sf::Color(0, 255, 0),
    sf::Color(255, 0, 0),
    sf::Color(0, 0, 255),
    sf::Color(255, 165, 0)
};

} // namespace tetris