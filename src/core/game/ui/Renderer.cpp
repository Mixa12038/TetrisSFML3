#include "Renderer.hpp"
#include "Localization.hpp"
#include "../core/Utils.hpp"
#include "../core/Constants.hpp"
#include <algorithm>
#include <string>

namespace tetris {

Renderer::Renderer(sf::RenderWindow& window) : window_(window) {}

void Renderer::loadFont() {
    std::vector<std::string> paths = {
        "assets/font.ttf", "font.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
    };
    for (auto& p : paths) {
        if (font_.openFromFile(p)) { fontLoaded_ = true; return; }
    }
}

void Renderer::drawOverlay(sf::Uint8 alpha) {
    sf::RectangleShape overlay({static_cast<float>(WIN_W), static_cast<float>(WIN_H)});
    overlay.setFillColor(sf::Color(0, 0, 0, alpha));
    window_.draw(overlay);
}

void Renderer::drawMenu(bool english, int menuIndex,
                        const std::vector<sf::Text>& menuTexts,
                        const std::optional<sf::Text>& title) {
    if (title) window_.draw(*title);
    for (auto& t : menuTexts) window_.draw(t);
    if (!fontLoaded_) return;

    sf::Text hint(font_, toSfString(Localization::hintMenu(english)), 16);
    hint.setFillColor(sf::Color(150, 150, 150));
    hint.setPosition({300, 620});
    window_.draw(hint);
}

void Renderer::drawLanguageSelect(bool english, int langIndex) {
    if (!fontLoaded_) return;

    sf::Text title(font_, toSfString(Localization::languageTitle(english)), 40);
    title.setFillColor(sf::Color::Cyan);
    title.setPosition({280, 150});
    window_.draw(title);

    const char* options[2] = {"Русский", "English"};
    for (int i = 0; i < 2; ++i) {
        sf::Text t(font_, toSfString(options[i]), 32);
        t.setFillColor(i == langIndex ? sf::Color::Yellow : sf::Color::White);
        t.setPosition({380, 300.f + i * 60.f});
        window_.draw(t);
    }

    sf::Text hint(font_, toSfString(Localization::hintSelect(english)), 16);
    hint.setFillColor(sf::Color(150, 150, 150));
    hint.setPosition({250, 620});
    window_.draw(hint);
}

void Renderer::drawSpeedSelect(bool english, int speedIndex) {
    if (!fontLoaded_) return;

    sf::Text title(font_, toSfString(Localization::speedTitle(english)), 40);
    title.setFillColor(sf::Color::Cyan);
    title.setPosition({280, 130});
    window_.draw(title);

    for (int i = 0; i < 4; ++i) {
        sf::Text t(font_, toSfString(Localization::speedName(i, english)), 32);
        t.setFillColor(i == speedIndex ? sf::Color::Yellow : sf::Color::White);
        t.setPosition({330, 260.f + i * 60.f});
        window_.draw(t);
    }

    std::string infoStr = Localization::fallIntervalPrefix(english)
        + std::to_string(static_cast<int>(SPEED_INTERVALS[speedIndex] * 1000)) + " ms";
    sf::Text info(font_, toSfString(infoStr), 18);
    info.setFillColor(sf::Color(180, 180, 180));
    info.setPosition({330, 520});
    window_.draw(info);

    sf::Text hint(font_, toSfString(Localization::hintSelect(english)), 16);
    hint.setFillColor(sf::Color(150, 150, 150));
    hint.setPosition({250, 620});
    window_.draw(hint);
}

void Renderer::drawGameInternal(const GameLogic& logic, bool english, int speedIndex) {
    // Фон поля.
    sf::RectangleShape boardBg({COLS * CELL_SIZE, ROWS * CELL_SIZE});
    boardBg.setPosition({BOARD_X, BOARD_Y});
    boardBg.setFillColor(sf::Color(40, 40, 50));
    boardBg.setOutlineColor(sf::Color(80, 80, 100));
    boardBg.setOutlineThickness(2);
    window_.draw(boardBg);

    // Сетка.
    for (int r = 0; r <= ROWS; ++r) {
        sf::RectangleShape line({COLS * CELL_SIZE, 1});
        line.setPosition({BOARD_X, BOARD_Y + r * CELL_SIZE});
        line.setFillColor(sf::Color(60, 60, 70));
        window_.draw(line);
    }
    for (int c = 0; c <= COLS; ++c) {
        sf::RectangleShape line({1, ROWS * CELL_SIZE});
        line.setPosition({BOARD_X + c * CELL_SIZE, BOARD_Y});
        line.setFillColor(sf::Color(60, 60, 70));
        window_.draw(line);
    }

    // Заблокированные клетки с затуханием при очистке.
    const auto& board = logic.board();
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            if (board[r][c] == 0) continue;

            float alpha = 255.f;
            for (auto& cr : logic.clearingRows()) {
                if (cr.first == r) {
                    float progress = cr.second / logic.clearAnimDuration();
                    alpha = 255.f * (1.f - progress);
                    break;
                }
            }

            sf::RectangleShape cell({CELL_SIZE - 2, CELL_SIZE - 2});
            cell.setPosition(cellToPixel(c, r) + sf::Vector2f(1, 1));
            sf::Color col = SHAPE_COLORS[board[r][c] - 1];
            col.a = static_cast<std::uint8_t>(std::max(0.f, alpha));
            cell.setFillColor(col);
            window_.draw(cell);
        }
    }

    // Текущая фигура.
    if (!logic.isClearing()) {
        for (auto& cell : logic.currentShape()) {
            int c = logic.currentPos().x + cell.x;
            int r = logic.currentPos().y + cell.y;
            if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
                sf::RectangleShape rect({CELL_SIZE - 2, CELL_SIZE - 2});
                rect.setPosition(cellToPixel(c, r) + sf::Vector2f(1, 1));
                rect.setFillColor(logic.currentColor());
                window_.draw(rect);
            }
        }
    }

    // Правая панель.
    if (!fontLoaded_) return;
    float panelX = BOARD_X + COLS * CELL_SIZE + 30;

    sf::Text scoreText(font_,
        toSfString(Localization::scoreLabel(english) + std::to_string(logic.score())), 24);
    scoreText.setPosition({panelX, 80});
    window_.draw(scoreText);

    sf::Text linesText(font_,
        toSfString(Localization::linesLabel(english) + std::to_string(logic.linesCleared())), 24);
    linesText.setPosition({panelX, 120});
    window