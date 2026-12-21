#include "TetrisGame.hpp"
#include <algorithm>
#include <cmath>

TetrisGame::TetrisGame() : window(sf::VideoMode({WIN_W, WIN_H}), "Tetris SFML3") {
    window.setFramerateLimit(60);
    loadFont();
    loadLeaderboard();
    initMenuTexts();
    initBackground();
    resetGame();
}

void TetrisGame::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        handleEvents();
        update(dt);
        render();
    }
}

int TetrisGame::pickRandomShape() {
    std::uniform_int_distribution<int> dist(0, 6);

    std::optional<int> forbidden;
    if (static_cast<int>(shapeHistory.size()) >= MAX_REPEAT) {
        int last = shapeHistory.back();
        bool allSame = true;
        for (int i = 0; i < MAX_REPEAT; ++i) {
            if (shapeHistory[shapeHistory.size() - 1 - i] != last) {
                allSame = false;
                break;
            }
        }
        if (allSame) forbidden = last;
    }

    int idx;
    do {
        idx = dist(bgRng);
    } while (forbidden.has_value() && idx == *forbidden);

    shapeHistory.push_back(idx);
    if (shapeHistory.size() > MAX_REPEAT) shapeHistory.pop_front();
    return idx;
}

void TetrisGame::initMenuTexts() {
    if (!fontLoaded) return;

    titleText.emplace(font, "TETRIS", 60);
    titleText->setFillColor(sf::Color::Cyan);
    titleText->setPosition({350, 80});

    updateMenuTexts();
}

void TetrisGame::updateMenuTexts() {
    menuTexts.clear();
    std::vector<std::string> labels;
    if (!english) {
        labels = {"Начать игру", "Таблица лидеров", "Выбор языка", "Скорость", "Выход"};
    } else {
        labels = {"Start Game", "Leaderboard", "Language", "Speed", "Exit"};
    }

    for (size_t i = 0; i < labels.size(); ++i) {
        menuTexts.emplace_back(font, toSfString(labels[i]), 32);
        menuTexts.back().setPosition({320, 200.f + i * 55.f});
    }
    updateMenuHighlight();
}

void TetrisGame::updateMenuHighlight() {
    for (size_t i = 0; i < menuTexts.size(); ++i) {
        menuTexts[i].setFillColor(i == static_cast<size_t>(menuIndex)
                                  ? sf::Color::Yellow
                                  : sf::Color::White);
    }
}

void TetrisGame::resetGame() {
    for (auto& row : board) row.fill(0);
    score = 0;
    linesCleared = 0;
    fallTimer = 0.f;
    fallInterval = SPEED_INTERVALS[speedIndex];
    clearingRows.clear();
    isClearing = false;
    playerName.clear();
    shapeHistory.clear();

    nextShapeIdx = pickRandomShape();
    spawnPiece();
}

void TetrisGame::spawnPiece() {
    currentShapeIdx = nextShapeIdx;
    currentShape = SHAPES[currentShapeIdx];
    currentColor = SHAPE_COLORS[currentShapeIdx];
    currentPos = {3, 0};

    nextShapeIdx = pickRandomShape();

    if (!canPlace(currentShape, currentPos)) {
        playerName.clear();
        state = GameState::NameInput;
    }
}

bool TetrisGame::canPlace(const Shape& shape, sf::Vector2i pos) {
    for (auto& cell : shape) {
        int c = pos.x + cell.x;
        int r = pos.y + cell.y;
        if (c < 0 || c >= COLS || r >= ROWS) return false;
        if (r >= 0 && board[r][c] != 0) return false;
    }
    return true;
}

void TetrisGame::lockPiece() {
    for (auto& cell : currentShape) {
        int c = currentPos.x + cell.x;
        int r = currentPos.y + cell.y;
        if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
            board[r][c] = currentShapeIdx + 1;
        }
    }
    checkLines();
    if (!isClearing) spawnPiece();
}

void TetrisGame::checkLines() {
    clearingRows.clear();
    for (int r = 0; r < ROWS; ++r) {
        bool full = true;
        for (int c = 0; c < COLS; ++c) {
            if (board[r][c] == 0) { full = false; break; }
        }
        if (full) clearingRows.push_back({r, 0.f});
    }
    if (!clearingRows.empty()) isClearing = true;
}

void TetrisGame::finishClearing() {
    std::sort(clearingRows.begin(), clearingRows.end(),
              [](auto& a, auto& b) { return a.row < b.row; });

    for (auto& cr : clearingRows) {
        for (int r = cr.row; r > 0; --r) {
            board[r] = board[r - 1];
        }
        board[0].fill(0);
    }

    int n = static_cast<int>(clearingRows.size());
    score += n * 100 * n;
    linesCleared += n;

    fallInterval = std::max(0.08f, SPEED_INTERVALS[speedIndex] - linesCleared * 0.015f);

    clearingRows.clear();
    isClearing = false;
    spawnPiece();
}

void TetrisGame::movePiece(int dx, int dy) {
    if (isClearing) return;
    sf::Vector2i newPos = currentPos + sf::Vector2i(dx, dy);
    if (canPlace(currentShape, newPos)) {
        currentPos = newPos;
    } else if (dy > 0) {
        lockPiece();
    }
}

void TetrisGame::rotatePiece() {
    if (isClearing) return;
    Shape rotated = currentShape;
    for (auto& cell : rotated) {
        int x = cell.x, y = cell.y;
        cell.x = -y;
        cell.y = x;
    }
    std::vector<sf::Vector2i> kicks = {{0,0}, {-1,0}, {1,0}, {0,-1}, {-2,0}, {2,0}};
    for (auto& k : kicks) {
        if (canPlace(rotated, currentPos + k)) {
            currentShape = rotated;
            currentPos += k;
            return;
        }
    }
}

void TetrisGame::hardDrop() {
    if (isClearing) return;
    while (canPlace(currentShape, currentPos + sf::Vector2i(0, 1))) {
        currentPos.y++;
    }
    lockPiece();
}

void TetrisGame::update(float dt) {
    if (state == GameState::Menu) {
        updateBackground(dt);
        return;
    }

    if (state != GameState::Playing) return;

    if (isClearing) {
        bool allDone = true;
        for (auto& cr : clearingRows) {
            cr.timer += dt;
            if (cr.timer < clearAnimDuration) allDone = false;
        }
        if (allDone) finishClearing();
        return;
    }

    fallTimer += dt;
    if (fallTimer >= fallInterval) {
        fallTimer = 0.f;
        movePiece(0, 1);
    }
}