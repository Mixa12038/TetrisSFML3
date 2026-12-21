#pragma once
#include <array>
#include <deque>
#include <random>
#include <vector>
#include "../core/Constants.hpp"
#include "../core/Shapes.hpp"

namespace tetris {

class GameLogic {
public:
    GameLogic();

    void reset(int speedIndex, float fallInterval);

    // Вызывается из update() каждый кадр.
    // Возвращает true, если игра закончилась (нужно перейти в NameInput).
    bool tick(float dt);

    void movePiece(int dx, int dy);
    void rotatePiece();
    void hardDrop();

    // Доступ для рендера (только чтение).
    const auto& board() const { return board_; }
    const Shape& currentShape() const { return currentShape_; }
    sf::Vector2i currentPos() const { return currentPos_; }
    sf::Color currentColor() const { return currentColor_; }
    int nextShapeIdx() const { return nextShapeIdx_; }
    int score() const { return score_; }
    int linesCleared() const { return linesCleared_; }
    bool isClearing() const { return isClearing_; }
    const std::vector<std::pair<int, float>>& clearingRows() const { return clearingRows_; }
    float clearAnimDuration() const { return clearAnimDuration_; }

    // Для отложенного сохранения рекорда после game over.
    int finalScore() const { return score_; }

private:
    std::array<std::array<int, COLS>, ROWS> board_{};
    int currentShapeIdx_ = 0;
    Shape currentShape_{};
    sf::Vector2i currentPos_{3, 0};
    sf::Color currentColor_{};
    int nextShapeIdx_ = 0;

    std::deque<int> shapeHistory_;
    static constexpr int MAX_REPEAT = 3;

    int score_ = 0;
    int linesCleared_ = 0;
    float fallTimer_ = 0.f;
    float fallInterval_ = 0.8f;

    // row + таймер анимации очистки
    std::vector<std::pair<int, float>> clearingRows_;
    bool isClearing_ = false;
    float clearAnimDuration_ = 0.4f;

    int speedIndex_ = 1;
    std::mt19937 rng_{std::random_device{}()};

    bool canPlace(const Shape& s, sf::Vector2i pos) const;
    void lockPiece();
    void spawnPiece(bool& gameOver);
    void checkLines();
    void finishClearing(bool& gameOver);
    int pickRandomShape();
};

} // namespace tetris