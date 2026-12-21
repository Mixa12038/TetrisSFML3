#include "TetrisGame.hpp"
#include <fstream>
#include <algorithm>

const std::array<Shape, 7> SHAPES = {{
    {{{0,0}, {1,0}, {2,0}, {3,0}}},
    {{{0,0}, {1,0}, {0,1}, {1,1}}},
    {{{0,0}, {1,0}, {2,0}, {1,1}}},
    {{{1,0}, {2,0}, {0,1}, {1,1}}},
    {{{0,0}, {1,0}, {1,1}, {2,1}}},
    {{{0,0}, {0,1}, {1,1}, {2,1}}},
    {{{2,0}, {0,1}, {1,1}, {2,1}}}
}};

const std::array<sf::Color, 7> SHAPE_COLORS = {
    sf::Color(0, 255, 255),
    sf::Color(255, 255, 0),
    sf::Color(128, 0, 128),
    sf::Color(0, 255, 0),
    sf::Color(255, 0, 0),
    sf::Color(0, 0, 255),
    sf::Color(255, 165, 0)
};

sf::String toSfString(const std::string& s) {
    return sf::String::fromUtf8(s.begin(), s.end());
}
sf::String toSfString(const char* s) {
    std::string str(s);
    return sf::String::fromUtf8(str.begin(), str.end());
}
sf::Vector2f cellToPixel(int col, int row) {
    return {BOARD_X + col * CELL_SIZE, BOARD_Y + row * CELL_SIZE};
}

void TetrisGame::loadFont() {
    std::vector<std::string> paths = {
        "assets/font.ttf",
        "font.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
    };
    for (auto& p : paths) {
        if (font.openFromFile(p)) {
            fontLoaded = true;
            return;
        }
    }
}

void TetrisGame::loadLeaderboard() {
    std::ifstream in("leaderboard.txt");
    if (!in) return;
    std::string name;
    int sc;
    while (in >> name >> sc) {
        leaderboard.push_back({name, sc});
    }
    std::sort(leaderboard.begin(), leaderboard.end(),
              [](auto& a, auto& b) { return a.score > b.score; });
    if (leaderboard.size() > 10) leaderboard.resize(10);
}

void TetrisGame::saveLeaderboard() {
    std::ofstream out("leaderboard.txt");
    for (auto& e : leaderboard) {
        out << e.name << " " << e.score << "\n";
    }
}

void TetrisGame::addScore(const std::string& name, int sc) {
    leaderboard.push_back({name, sc});
    std::sort(leaderboard.begin(), leaderboard.end(),
              [](auto& a, auto& b) { return a.score > b.score; });
    if (leaderboard.size() > 10) leaderboard.resize(10);
    saveLeaderboard();
}