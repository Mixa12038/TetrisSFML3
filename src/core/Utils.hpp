#pragma once
#include <SFML/Graphics/String.hpp>
#include <SFML/System/Vector2.hpp>
#include <string>
#include "Constants.hpp"

namespace tetris {

inline sf::String toSfString(const std::string& s) {
    return sf::String::fromUtf8(s.begin(), s.end());
}

inline sf::String toSfString(const char* s) {
    std::string str(s);
    return sf::String::fromUtf8(str.begin(), str.end());
}

inline sf::Vector2f cellToPixel(int col, int row) {
    return {BOARD_X + col * CELL_SIZE, BOARD_Y + row * CELL_SIZE};
}

} // namespace tetris