#include "GameLogic.hpp"
#include <algorithm>

namespace tetris {

GameLogic::GameLogic() {
    reset(1, SPEED_INTERVALS[1]);
}

void GameLogic::reset(int speedIndex, float fallInterval) {
    for (auto& row : board_) row.fill(0);
    score_ = 0;
    linesCleared_ = 0;
    fallTimer_ = 0.f;
    fallInterval_ = fallInterval;
    speedIndex_ = speedIndex;
    clearingRows_.clear();
    isClearing_ = false;
    shapeHistory_.clear();

    nextShapeIdx_ = pickRandomShape();
    bool dummy = false;
    spawnPiece(dummy);
}

bool GameLogic::tick(float dt) {
    if (isClearing_) {
        bool allDone = true;
        for (auto& cr : clearingRows_) {
            cr.second += dt;
            if (cr.second < clearAnimDuration_) allDone = false;
        }
        if (allDone) {
            bool gameOver = false;
            finishClearing(gameOver);
            return gameOver;
        }
        return false;
    }

    fallTimer_ += dt;
    if (fallTimer_ >= fallInterval_) {
        fallTimer_ = 0.f;
        // ВНИМАНИЕ: lockPiece/spawnPiece могут сигналить о game over.
        if (!canPlace(currentShape_, currentPos_ + sf::Vector2i(0, 1))) {
            lockPiece();
            if (!isClearing_) {
                bool gameOver = false;
                spawnPiece(gameOver);
                return gameOver;
            }
        } else {
            currentPos_.y++;
        }
    }
    return false;
}

bool GameLogic::canPlace(const Shape& s, sf::Vector2i pos) const {
    for (auto& cell : s) {
        int c = pos.x + cell.x;
        int r = pos.y + cell.y;
        if (c < 0 || c >= COLS || r >= ROWS) return false;
        if (r >= 0 && board_[r][c] != 0) return false;
    }
    return true;
}

void GameLogic::lockPiece() {
    for (auto& cell : currentShape_) {
        int c = currentPos_.x + cell.x;
        int r = currentPos_.y + cell.y;
        if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
            board_[r][c] = currentShapeIdx_ + 1;
        }
    }
    checkLines();
}

void GameLogic::spawnPiece(bool& gameOver) {
    currentShapeIdx_ = nextShapeIdx_;
    currentShape_ = SHAPES[currentShapeIdx_];
    currentColor_ = SHAPE_COLORS[currentShapeIdx_];
    currentPos_ = {3, 0};
    nextShapeIdx_ = pickRandomShape();

    if (!canPlace(currentShape_, currentPos_)) {
        gameOver = true;
    }
}

void GameLogic::checkLines() {
    clearingRows_.clear();
    for (int r = 0; r < ROWS; ++r) {
        bool full = true;
        for (int c = 0; c < COLS; ++c) {
            if (board_[r][c] == 0) { full = false; break; }
        }
        if (full) clearingRows_.push_back({r, 0.f});
    }
    isClearing_ = !clearingRows_.empty();
}

void GameLogic::finishClearing(bool& gameOver) {
    std::sort(clearingRows_.begin(), clearingRows_.end(),
              [](auto& a, auto& b) { return a.first < b.first; });

    for (auto& cr : clearingRows_) {
        for (int r = cr.first; r > 0; --r) {
            board_[r] = board_[r - 1];
        }
        board_[0].fill(0);
    }

    int n = static_cast<int>(clearingRows_.size());
    score_ += n * 100 * n;
    linesCleared_ += n;

    fallInterval_ = std::max(0.08f, SPEED_INTERVALS[speedIndex_] - linesCleared_ * 0.015f);

    clearingRows_.clear();
    isClearing_ = false;
    spawnPiece(gameOver);
}

void GameLogic::movePiece(int dx, int dy) {
    if (isClearing_) return;
    sf::Vector2i newPos = currentPos_ + sf::Vector2i(dx, dy);
    if (canPlace(currentShape_, newPos)) {
        currentPos_ = newPos;
    } else if (dy > 0) {
        lockPiece();
        if (!isClearing_) {
            bool gameOver = false;
            spawnPiece(gameOver);
        }
    }
}

void GameLogic::rotatePiece() {
    if (isClearing_) return;
    Shape rotated = currentShape_;
    for (auto& cell : rotated) {
        int x = cell.x, y = cell.y;
        cell.x = -y;
        cell.y = x;
    }
    std::vector<sf::Vector2i> kicks = {{0,0}, {-1,0}, {1,0}, {0,-1}, {-2,0}, {2,0}};
    for (auto& k : kicks) {
        if (canPlace(rotated, currentPos_ + k)) {
            currentShape_ = rotated;
            currentPos_ += k;
            return;
        }
    }
}

void GameLogic::hardDrop() {
    if (isClearing_) return;
    while (canPlace(currentShape_, currentPos_ + sf::Vector2i(0, 1))) {
        currentPos_.y++;
    }
    lockPiece();
    if (!isClearing_) {
        bool gameOver = false;
        spawnPiece(gameOver);
    }
}

int GameLogic::pickRandomShape() {
    std::uniform_int_distribution<int> dist(0, 6);
    std::optional<int> forbidden;
    if (static_cast<int>(shapeHistory_.size()) >= MAX_REPEAT) {
        int last = shapeHistory_.back();
        bool allSame = true;
        for (int i = 0; i < MAX_REPEAT; ++i) {
            if (shapeHistory_[shapeHistory_.size() - 1 - i] != last) {
                allSame = false;
                break;
            }
        }
        if (allSame) forbidden = last;
    }
    int idx;
    do { idx = dist(rng_); }
    while (forbidden.has_value() && idx == *forbidden);

    shapeHistory_.push_back(idx);
    if (shapeHistory_.size() > MAX_REPEAT) shapeHistory_.pop_front();
    return idx;
}

} // namespace tetris