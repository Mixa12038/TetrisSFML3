#include <SFML/Graphics.hpp>
#include <vector>
#include <array>
#include <string>
#include <fstream>
#include <algorithm>
#include <random>
#include <optional>
#include <cmath>
#include <cstdint>
#include <deque>

// ==================== Константы ====================
constexpr int COLS = 10;
constexpr int ROWS = 20;
constexpr float CELL_SIZE = 30.f;
constexpr float BOARD_X = 100.f;
constexpr float BOARD_Y = 50.f;
constexpr int WIN_W = 900;
constexpr int WIN_H = 700;

// ==================== Вспомогательные функции ====================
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

// ==================== Типы ====================
enum class GameState {
    Menu, Playing, Paused, Leaderboard, GameOver,
    LanguageSelect, NameInput, SpeedSelect
};
enum class MenuOption { Start, Leaderboard, Language, Speed, Exit, Count };

struct LeaderboardEntry {
    std::string name;
    int score;
};

// ==================== Фигуры ====================
using Shape = std::array<sf::Vector2i, 4>;

const std::array<Shape, 7> SHAPES = {{
    {{{0,0}, {1,0}, {2,0}, {3,0}}},   // I
    {{{0,0}, {1,0}, {0,1}, {1,1}}},   // O
    {{{0,0}, {1,0}, {2,0}, {1,1}}},   // T
    {{{1,0}, {2,0}, {0,1}, {1,1}}},   // S
    {{{0,0}, {1,0}, {1,1}, {2,1}}},   // Z
    {{{0,0}, {0,1}, {1,1}, {2,1}}},   // J
    {{{2,0}, {0,1}, {1,1}, {2,1}}}    // L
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

// ==================== Класс игры ====================
class TetrisGame {
public:
    TetrisGame() : window(sf::VideoMode({WIN_W, WIN_H}), "Tetris SFML3") {
        window.setFramerateLimit(60);
        loadFont();
        loadLeaderboard();
        initMenuTexts();
        initBackground();
        resetGame();
    }

    void run() {
        sf::Clock clock;
        while (window.isOpen()) {
            float dt = clock.restart().asSeconds();
            handleEvents();
            update(dt);
            render();
        }
    }

private:
    sf::RenderWindow window;
    sf::Font font;
    bool fontLoaded = false;

    GameState state = GameState::Menu;
    int menuIndex = 0;
    int languageIndex = 0;
    int speedIndex = 1;
    bool english = false;

    const std::array<float, 4> SPEED_INTERVALS = {1.2f, 0.8f, 0.45f, 0.2f};

    // Игровое поле
    std::array<std::array<int, COLS>, ROWS> board{};
    int currentShapeIdx = 0;
    Shape currentShape;
    sf::Vector2i currentPos{3, 0};
    sf::Color currentColor;
    int nextShapeIdx = 0;

    std::deque<int> shapeHistory;
    const int MAX_REPEAT = 3;

    int score = 0;
    int linesCleared = 0;
    float fallTimer = 0.f;
    float fallInterval = 0.8f;

    struct ClearingRow {
        int row;
        float timer;
    };
    std::vector<ClearingRow> clearingRows;
    bool isClearing = false;
    float clearAnimDuration = 0.4f;

    std::vector<LeaderboardEntry> leaderboard;

    std::vector<sf::Text> menuTexts;
    std::optional<sf::Text> titleText;

    std::string playerName;

    // ===== Анимированный фон меню =====
    struct FallingPiece {
        Shape shape;
        sf::Color color;
        sf::Vector2f pos;
        float speed;
        float scale;
    };
    std::vector<FallingPiece> bgPieces;
    sf::RenderTexture bgTexture;
    bool bgTextureReady = false;
    float bgSpawnTimer = 0.f;
    std::mt19937 bgRng{std::random_device{}()};

    // ==================== Загрузка ====================
    void loadFont() {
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

    void loadLeaderboard() {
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

    void saveLeaderboard() {
        std::ofstream out("leaderboard.txt");
        for (auto& e : leaderboard) {
            out << e.name << " " << e.score << "\n";
        }
    }

    void addScore(const std::string& name, int sc) {
        leaderboard.push_back({name, sc});
        std::sort(leaderboard.begin(), leaderboard.end(),
                  [](auto& a, auto& b) { return a.score > b.score; });
        if (leaderboard.size() > 10) leaderboard.resize(10);
        saveLeaderboard();
    }

    // ==================== Анимированный фон ====================
    void initBackground() {
        if (!bgTexture.resize({WIN_W, WIN_H})) {
            bgTextureReady = false;
            return;
        }
        bgTexture.setSmooth(true);
        bgTextureReady = true;

        std::uniform_int_distribution<int> shapeDist(0, 6);
        std::uniform_real_distribution<float> xDist(0.f, WIN_W);
        std::uniform_real_distribution<float> yDist(-400.f, 0.f);
        std::uniform_real_distribution<float> speedDist(40.f, 120.f);
        std::uniform_real_distribution<float> scaleDist(0.8f, 1.4f);

        for (int i = 0; i < 15; ++i) {
            FallingPiece p;
            int idx = shapeDist(bgRng);
            p.shape = SHAPES[idx];
            p.color = SHAPE_COLORS[idx];
            p.color.a = 70;
            p.pos = {xDist(bgRng), yDist(bgRng)};
            p.speed = speedDist(bgRng);
            p.scale = scaleDist(bgRng);
            bgPieces.push_back(p);
        }
    }

    void updateBackground(float dt) {
        std::uniform_int_distribution<int> shapeDist(0, 6);
        std::uniform_real_distribution<float> xDist(0.f, WIN_W);
        std::uniform_real_distribution<float> speedDist(40.f, 120.f);
        std::uniform_real_distribution<float> scaleDist(0.8f, 1.4f);

        for (auto& p : bgPieces) {
            p.pos.y += p.speed * dt;
        }

        bgPieces.erase(
            std::remove_if(bgPieces.begin(), bgPieces.end(),
                [](const FallingPiece& p) { return p.pos.y > WIN_H + 100.f; }),
            bgPieces.end()
        );

        bgSpawnTimer += dt;
        if (bgSpawnTimer >= 0.6f) {
            bgSpawnTimer = 0.f;
            FallingPiece p;
            int idx = shapeDist(bgRng);
            p.shape = SHAPES[idx];
            p.color = SHAPE_COLORS[idx];
            p.color.a = 70;
            p.pos = {xDist(bgRng), -100.f};
            p.speed = speedDist(bgRng);
            p.scale = scaleDist(bgRng);
            bgPieces.push_back(p);
        }
    }

    void renderBackground() {
        if (!bgTextureReady) {
            window.clear(sf::Color(20, 20, 30));
            return;
        }

        bgTexture.clear(sf::Color(20, 20, 30));

        const float CELL = 22.f;
        for (auto& p : bgPieces) {
            for (auto& cell : p.shape) {
                sf::RectangleShape rect({CELL * p.scale, CELL * p.scale});
                rect.setPosition({
                    p.pos.x + cell.x * CELL * p.scale,
                    p.pos.y + cell.y * CELL * p.scale
                });
                rect.setFillColor(p.color);
                bgTexture.draw(rect);
            }
        }

        bgTexture.display();

        sf::Sprite sprite(bgTexture.getTexture());
        sprite.setScale({1.f, 1.f});
        window.draw(sprite);
    }

    // ==================== Генерация фигур ====================
    int pickRandomShape() {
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
            if (allSame) {
                forbidden = last;
            }
        }

        int idx;
        do {
            idx = dist(bgRng);
        } while (forbidden.has_value() && idx == *forbidden);

        shapeHistory.push_back(idx);
        if (shapeHistory.size() > MAX_REPEAT) {
            shapeHistory.pop_front();
        }
        return idx;
    }

    // ==================== Меню ====================
    void initMenuTexts() {
        if (!fontLoaded) return;

        titleText.emplace(font, "TETRIS", 60);
        titleText->setFillColor(sf::Color::Cyan);
        titleText->setPosition({350, 80});

        updateMenuTexts();
    }

    void updateMenuTexts() {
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

    void updateMenuHighlight() {
        for (size_t i = 0; i < menuTexts.size(); ++i) {
            menuTexts[i].setFillColor(i == static_cast<size_t>(menuIndex)
                                      ? sf::Color::Yellow
                                      : sf::Color::White);
        }
    }

    // ==================== Игровая логика ====================
    void resetGame() {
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

    void spawnPiece() {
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

    bool canPlace(const Shape& shape, sf::Vector2i pos) {
        for (auto& cell : shape) {
            int c = pos.x + cell.x;
            int r = pos.y + cell.y;
            if (c < 0 || c >= COLS || r >= ROWS) return false;
            if (r >= 0 && board[r][c] != 0) return false;
        }
        return true;
    }

    void lockPiece() {
        for (auto& cell : currentShape) {
            int c = currentPos.x + cell.x;
            int r = currentPos.y + cell.y;
            if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
                board[r][c] = currentShapeIdx + 1;
            }
        }
        checkLines();
        if (!isClearing) {
            spawnPiece();
        }
    }

    void checkLines() {
        clearingRows.clear();
        for (int r = 0; r < ROWS; ++r) {
            bool full = true;
            for (int c = 0; c < COLS; ++c) {
                if (board[r][c] == 0) { full = false; break; }
            }
            if (full) {
                clearingRows.push_back({r, 0.f});
            }
        }
        if (!clearingRows.empty()) {
            isClearing = true;
        }
    }

    void finishClearing() {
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

    void movePiece(int dx, int dy) {
        if (isClearing) return;
        sf::Vector2i newPos = currentPos + sf::Vector2i(dx, dy);
        if (canPlace(currentShape, newPos)) {
            currentPos = newPos;
        } else if (dy > 0) {
            lockPiece();
        }
    }

    void rotatePiece() {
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

    void hardDrop() {
        if (isClearing) return;
        while (canPlace(currentShape, currentPos + sf::Vector2i(0, 1))) {
            currentPos.y++;
        }
        lockPiece();
    }

    // ==================== Обновление ====================
    void update(float dt) {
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
            if (allDone) {
                finishClearing();
            }
            return;
        }

        fallTimer += dt;
        if (fallTimer >= fallInterval) {
            fallTimer = 0.f;
            movePiece(0, 1);
        }
    }

    // ==================== Обработка событий ====================
    void handleEvents() {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                return;
            }

            if (event->is<sf::Event::KeyPressed>()) {
                auto key = event->getIf<sf::Event::KeyPressed>()->code;
                handleKey(key);
            }

            if (state == GameState::NameInput) {
                if (event->is<sf::Event::TextEntered>()) {
                    auto ch = event->getIf<sf::Event::TextEntered>()->unicode;
                    if (ch == 8) {
                        if (!playerName.empty()) playerName.pop_back();
                    } else if (ch == 13) {
                        // enter обрабатывается в KeyPressed
                    } else if (ch >= 32 && ch != 127) {
                        if (ch < 128) {
                            playerName.push_back(static_cast<char>(ch));
                        } else {
                            if (ch < 0x800) {
                                playerName.push_back(static_cast<char>(0xC0 | (ch >> 6)));
                                playerName.push_back(static_cast<char>(0x80 | (ch & 0x3F)));
                            } else if (ch < 0x10000) {
                                playerName.push_back(static_cast<char>(0xE0 | (ch >> 12)));
                                playerName.push_back(static_cast<char>(0x80 | ((ch >> 6) & 0x3F)));
                                playerName.push_back(static_cast<char>(0x80 | (ch & 0x3F)));
                            }
                        }
                        if (playerName.size() > 40) playerName.resize(40);
                    }
                }
            }
        }
    }

    void handleKey(sf::Keyboard::Key key) {
        if (state == GameState::Menu) {
            const int menuCount = 5;
            if (key == sf::Keyboard::Key::Up) {
                menuIndex = (menuIndex - 1 + menuCount) % menuCount;
                updateMenuHighlight();
            } else if (key == sf::Keyboard::Key::Down) {
                menuIndex = (menuIndex + 1) % menuCount;
                updateMenuHighlight();
            } else if (key == sf::Keyboard::Key::Enter) {
                switch (static_cast<MenuOption>(menuIndex)) {
                    case MenuOption::Start:
                        resetGame();
                        state = GameState::Playing;
                        break;
                    case MenuOption::Leaderboard:
                        state = GameState::Leaderboard;
                        break;
                    case MenuOption::Language:
                        languageIndex = english ? 1 : 0;
                        state = GameState::LanguageSelect;
                        break;
                    case MenuOption::Speed:
                        state = GameState::SpeedSelect;
                        break;
                    case MenuOption::Exit:
                        window.close();
                        break;
                    default: break;
                }
            }
        } else if (state == GameState::LanguageSelect) {
            if (key == sf::Keyboard::Key::Up) {
                languageIndex = (languageIndex - 1 + 2) % 2;
            } else if (key == sf::Keyboard::Key::Down) {
                languageIndex = (languageIndex + 1) % 2;
            } else if (key == sf::Keyboard::Key::Enter) {
                english = (languageIndex == 1);
                updateMenuTexts();
                state = GameState::Menu;
            } else if (key == sf::Keyboard::Key::Escape) {
                state = GameState::Menu;
            }
        } else if (state == GameState::SpeedSelect) {
            if (key == sf::Keyboard::Key::Up) {
                speedIndex = (speedIndex - 1 + 4) % 4;
            } else if (key == sf::Keyboard::Key::Down) {
                speedIndex = (speedIndex + 1) % 4;
            } else if (key == sf::Keyboard::Key::Enter) {
                fallInterval = SPEED_INTERVALS[speedIndex];
                state = GameState::Menu;
            } else if (key == sf::Keyboard::Key::Escape) {
                state = GameState::Menu;
            }
        } else if (state == GameState::Playing) {
            if (key == sf::Keyboard::Key::Left) movePiece(-1, 0);
            else if (key == sf::Keyboard::Key::Right) movePiece(1, 0);
            else if (key == sf::Keyboard::Key::Down) movePiece(0, 1);
            else if (key == sf::Keyboard::Key::Up) rotatePiece();
            else if (key == sf::Keyboard::Key::Space) hardDrop();
            else if (key == sf::Keyboard::Key::P || key == sf::Keyboard::Key::Escape) {
                state = GameState::Paused;
            }
        } else if (state == GameState::Paused) {
            if (key == sf::Keyboard::Key::P || key == sf::Keyboard::Key::Escape) {
                state = GameState::Playing;
            } else if (key == sf::Keyboard::Key::Q) {
                state = GameState::Menu;
            }
        } else if (state == GameState::Leaderboard) {
            if (key == sf::Keyboard::Key::Escape || key == sf::Keyboard::Key::Enter) {
                state = GameState::Menu;
            }
        } else if (state == GameState::NameInput) {
            if (key == sf::Keyboard::Key::Enter) {
                if (playerName.empty()) playerName = "Player";
                addScore(playerName, score);
                state = GameState::GameOver;
            } else if (key == sf::Keyboard::Key::Escape) {
                state = GameState::Menu;
            }
        } else if (state == GameState::GameOver) {
            if (key == sf::Keyboard::Key::Enter || key == sf::Keyboard::Key::Escape) {
                state = GameState::Menu;
            }
        }
    }

    // ==================== Рендер ====================
    void render() {
        window.clear(sf::Color(20, 20, 30));

        switch (state) {
            case GameState::Menu: renderMenu(); break;
            case GameState::Playing: renderGame(); break;
            case GameState::Paused: renderPaused(); break;
            case GameState::Leaderboard: renderLeaderboard(); break;
            case GameState::GameOver: renderGameOver(); break;
            case GameState::LanguageSelect: renderLanguageSelect(); break;
            case GameState::SpeedSelect: renderSpeedSelect(); break;
            case GameState::NameInput: renderNameInput(); break;
        }

        window.display();
    }

    void renderMenu() {
        renderBackground();
        if (titleText) window.draw(*titleText);
        for (auto& t : menuTexts) window.draw(t);

        if (fontLoaded) {
            std::string hintStr = english
                ? "Arrows: navigate, Enter: select"
                : "Стрелки: выбор, Enter: подтвердить";
            sf::Text hint(font, toSfString(hintStr), 16);
            hint.setFillColor(sf::Color(150, 150, 150));
            hint.setPosition({300, 620});
            window.draw(hint);
        }
    }

    void renderLanguageSelect() {
        if (!fontLoaded) return;

        std::string titleStr = english ? "Select Language" : "Выберите язык";
        sf::Text title(font, toSfString(titleStr), 40);
        title.setFillColor(sf::Color::Cyan);
        title.setPosition({280, 150});
        window.draw(title);

        std::vector<std::string> options = {"Русский", "English"};
        for (size_t i = 0; i < options.size(); ++i) {
            sf::Text t(font, toSfString(options[i]), 32);
            t.setFillColor(i == static_cast<size_t>(languageIndex)
                           ? sf::Color::Yellow
                           : sf::Color::White);
            t.setPosition({380, 300.f + i * 60.f});
            window.draw(t);
        }

        std::string hintStr = english
            ? "Arrows: select, Enter: confirm, ESC: back"
            : "Стрелки: выбор, Enter: подтвердить, ESC: назад";
        sf::Text hint(font, toSfString(hintStr), 16);
        hint.setFillColor(sf::Color(150, 150, 150));
        hint.setPosition({250, 620});
        window.draw(hint);
    }

    void renderSpeedSelect() {
        if (!fontLoaded) return;

        std::string titleStr = english ? "Select Speed" : "Выберите скорость";
        sf::Text title(font, toSfString(titleStr), 40);
        title.setFillColor(sf::Color::Cyan);
        title.setPosition({280, 130});
        window.draw(title);

        std::vector<std::string> options;
        if (!english) {
            options = {"Медленно", "Нормально", "Быстро", "Очень быстро"};
        } else {
            options = {"Slow", "Normal", "Fast", "Very Fast"};
        }

        for (size_t i = 0; i < options.size(); ++i) {
            sf::Text t(font, toSfString(options[i]), 32);
            t.setFillColor(i == static_cast<size_t>(speedIndex)
                           ? sf::Color::Yellow
                           : sf::Color::White);
            t.setPosition({330, 260.f + i * 60.f});
            window.draw(t);
        }

        std::string infoStr = (english ? "Fall interval: " : "Интервал падения: ")
                              + std::to_string(static_cast<int>(SPEED_INTERVALS[speedIndex] * 1000))
                              + " ms";
        sf::Text info(font, toSfString(infoStr), 18);
        info.setFillColor(sf::Color(180, 180, 180));
        info.setPosition({330, 520});
        window.draw(info);

        std::string hintStr = english
            ? "Arrows: select, Enter: confirm, ESC: back"
            : "Стрелки: выбор, Enter: подтвердить, ESC: назад";
        sf::Text hint(font, toSfString(hintStr), 16);
        hint.setFillColor(sf::Color(150, 150, 150));
        hint.setPosition({250, 620});
        window.draw(hint);
    }

    void renderGame() {
        sf::RectangleShape boardBg({COLS * CELL_SIZE, ROWS * CELL_SIZE});
        boardBg.setPosition({BOARD_X, BOARD_Y});
        boardBg.setFillColor(sf::Color(40, 40, 50));
        boardBg.setOutlineColor(sf::Color(80, 80, 100));
        boardBg.setOutlineThickness(2);
        window.draw(boardBg);

        for (int r = 0; r <= ROWS; ++r) {
            sf::RectangleShape line({COLS * CELL_SIZE, 1});
            line.setPosition({BOARD_X, BOARD_Y + r * CELL_SIZE});
            line.setFillColor(sf::Color(60, 60, 70));
            window.draw(line);
        }
        for (int c = 0; c <= COLS; ++c) {
            sf::RectangleShape line({1, ROWS * CELL_SIZE});
            line.setPosition({BOARD_X + c * CELL_SIZE, BOARD_Y});
            line.setFillColor(sf::Color(60, 60, 70));
            window.draw(line);
        }

        for (int r = 0; r < ROWS; ++r) {
            for (int c = 0; c < COLS; ++c) {
                if (board[r][c] == 0) continue;

                float alpha = 255.f;
                for (auto& cr : clearingRows) {
                    if (cr.row == r) {
                        float progress = cr.timer / clearAnimDuration;
                        alpha = 255.f * (1.f - progress);
                        break;
                    }
                }

                sf::RectangleShape cell({CELL_SIZE - 2, CELL_SIZE - 2});
                cell.setPosition(cellToPixel(c, r) + sf::Vector2f(1, 1));
                sf::Color col = SHAPE_COLORS[board[r][c] - 1];
                col.a = static_cast<std::uint8_t>(std::max(0.f, alpha));
                cell.setFillColor(col);
                window.draw(cell);
            }
        }

        if (!isClearing) {
            for (auto& cell : currentShape) {
                int c = currentPos.x + cell.x;
                int r = currentPos.y + cell.y;
                if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
                    sf::RectangleShape rect({CELL_SIZE - 2, CELL_SIZE - 2});
                    rect.setPosition(cellToPixel(c, r) + sf::Vector2f(1, 1));
                    rect.setFillColor(currentColor);
                    window.draw(rect);
                }
            }
        }

        if (fontLoaded) {
            float panelX = BOARD_X + COLS * CELL_SIZE + 30;

            std::string scoreStr = (english ? "Score: " : "Очки: ")
                                   + std::to_string(score);
            sf::Text scoreText(font, toSfString(scoreStr), 24);
            scoreText.setFillColor(sf::Color::White);
            scoreText.setPosition({panelX, 80});
            window.draw(scoreText);

            std::string linesStr = (english ? "Lines: " : "Линии: ")
                                   + std::to_string(linesCleared);
            sf::Text linesText(font, toSfString(linesStr), 24);
            linesText.setFillColor(sf::Color::White);
            linesText.setPosition({panelX, 120});
            window.draw(linesText);

            std::vector<std::string> speedNames;
            if (!english) speedNames = {"Медленно", "Нормально", "Быстро", "Очень быстро"};
            else speedNames = {"Slow", "Normal", "Fast", "Very Fast"};
            std::string speedStr = (english ? "Speed: " : "Скорость: ")
                                   + speedNames[speedIndex];
            sf::Text speedText(font, toSfString(speedStr), 18);
            speedText.setFillColor(sf::Color(180, 180, 180));
            speedText.setPosition({panelX, 160});
            window.draw(speedText);

            std::string nextStr = english ? "Next:" : "Следующая:";
            sf::Text nextLabel(font, toSfString(nextStr), 20);
            nextLabel.setFillColor(sf::Color(200, 200, 200));
            nextLabel.setPosition({panelX, 220});
            window.draw(nextLabel);

            sf::RectangleShape previewBox({130, 130});
            previewBox.setPosition({panelX, 255});
            previewBox.setFillColor(sf::Color(40, 40, 50));
            previewBox.setOutlineColor(sf::Color(80, 80, 100));
            previewBox.setOutlineThickness(2);
            window.draw(previewBox);

            const Shape& nextShape = SHAPES[nextShapeIdx];
            sf::Color nextColor = SHAPE_COLORS[nextShapeIdx];
            const float previewCell = 25.f;
            int minX = 999, minY = 999, maxX = -999, maxY = -999;
            for (auto& cell : nextShape) {
                minX = std::min(minX, cell.x);
                minY = std::min(minY, cell.y);
                maxX = std::max(maxX, cell.x);
                maxY = std::max(maxY, cell.y);
            }
            int w = maxX - minX + 1;
            int h = maxY - minY + 1;
            float offsetX = panelX + (130 - w * previewCell) / 2.f;
            float offsetY = 255 + (130 - h * previewCell) / 2.f;

            for (auto& cell : nextShape) {
                sf::RectangleShape rect({previewCell - 2, previewCell - 2});
                rect.setPosition({
                    offsetX + (cell.x - minX) * previewCell + 1,
                    offsetY + (cell.y - minY) * previewCell + 1
                });
                rect.setFillColor(nextColor);
                window.draw(rect);
            }

            std::string escStr = english ? "P/ESC: Pause" : "P/ESC: Пауза";
            sf::Text escText(font, toSfString(escStr), 16);
            escText.setFillColor(sf::Color(150, 150, 150));
            escText.setPosition({panelX, 620});
            window.draw(escText);
        }
    }

    void renderPaused() {
        renderGame();

        sf::RectangleShape overlay({WIN_W, WIN_H});
        overlay.setFillColor(sf::Color(0, 0, 0, 180));
        window.draw(overlay);

        if (!fontLoaded) return;

        std::string titleStr = english ? "PAUSED" : "ПАУЗА";
        sf::Text title(font, toSfString(titleStr), 64);
        title.setFillColor(sf::Color::Cyan);
        title.setPosition({330, 250});
        window.draw(title);

        std::string hint1 = english
            ? "P / ESC — continue"
            : "P / ESC — продолжить";
        sf::Text h1(font, toSfString(hint1), 24);
        h1.setFillColor(sf::Color::White);
        h1.setPosition({320, 380});
        window.draw(h1);

        std::string hint2 = english
            ? "Q — exit to menu"
            : "Q — выйти в меню";
        sf::Text h2(font, toSfString(hint2), 24);
        h2.setFillColor(sf::Color(200, 200, 200));
        h2.setPosition({320, 430});
        window.draw(h2);
    }

    void renderLeaderboard() {
        if (!fontLoaded) return;

        std::string titleStr = english ? "Leaderboard" : "Таблица лидеров";
        sf::Text title(font, toSfString(titleStr), 40);
        title.setFillColor(sf::Color::Cyan);
        title.setPosition({280, 50});
        window.draw(title);

        std::string str;
        if (leaderboard.empty()) {
            str = english ? "No records yet." : "Пока нет записей.";
        } else {
            for (size_t i = 0; i < leaderboard.size(); ++i) {
                str += std::to_string(i + 1) + ". " + leaderboard[i].name
                       + " - " + std::to_string(leaderboard[i].score) + "\n";
            }
        }
        sf::Text content(font, toSfString(str), 24);
        content.setFillColor(sf::Color::White);
        content.setPosition({150, 150});
        window.draw(content);

        std::string hintStr = english
            ? "Press ESC or Enter to return"
            : "ESC или Enter — назад";
        sf::Text hint(font, toSfString(hintStr), 18);
        hint.setFillColor(sf::Color(150, 150, 150));
        hint.setPosition({250, 620});
        window.draw(hint);
    }

    void renderNameInput() {
        renderGame();

        sf::RectangleShape overlay({WIN_W, WIN_H});
        overlay.setFillColor(sf::Color(0, 0, 0, 200));
        window.draw(overlay);

        if (!fontLoaded) return;

        std::string titleStr = english ? "GAME OVER" : "ИГРА ОКОНЧЕНА";
        sf::Text goText(font, toSfString(titleStr), 56);
        goText.setFillColor(sf::Color::Red);
        goText.setPosition({250, 100});
        window.draw(goText);

        std::string scoreStr = (english ? "Final Score: " : "Итоговый счёт: ")
                               + std::to_string(score);
        sf::Text scoreText(font, toSfString(scoreStr), 32);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition({300, 200});
        window.draw(scoreText);

        std::string promptStr = english
            ? "Enter your name and press Enter:"
            : "Введите ваше имя и нажмите Enter:";
        sf::Text prompt(font, toSfString(promptStr), 24);
        prompt.setFillColor(sf::Color(200, 200, 200));
        prompt.setPosition({250, 300});
        window.draw(prompt);

        sf::RectangleShape inputBox({400, 50});
        inputBox.setPosition({250, 350});
        inputBox.setFillColor(sf::Color(60, 60, 80));
        inputBox.setOutlineColor(sf::Color::Cyan);
        inputBox.setOutlineThickness(2);
        window.draw(inputBox);

        sf::Text nameText(font, toSfString(playerName), 28);
        nameText.setFillColor(sf::Color::White);
        nameText.setPosition({260, 360});
        window.draw(nameText);

        sf::RectangleShape cursor({2, 30});
        cursor.setPosition({260.f + nameText.getLocalBounds().size.x + 4, 360});
        cursor.setFillColor(sf::Color::Cyan);
        window.draw(cursor);

        std::string hintStr = english
            ? "Press Enter to save, ESC to skip"
            : "Enter — сохранить, ESC — пропустить";
        sf::Text hint(font, toSfString(hintStr), 18);
        hint.setFillColor(sf::Color(150, 150, 150));
        hint.setPosition({250, 450});
        window.draw(hint);
    }

    void renderGameOver() {
        renderGame();

        sf::RectangleShape overlay({WIN_W, WIN_H});
        overlay.setFillColor(sf::Color(0, 0, 0, 180));
        window.draw(overlay);

        if (!fontLoaded) return;

        std::string goStr = english ? "GAME OVER" : "ИГРА ОКОНЧЕНА";
        sf::Text goText(font, toSfString(goStr), 56);
        goText.setFillColor(sf::Color::Red);
        goText.setPosition({250, 250});
        window.draw(goText);

        std::string scoreStr = (english ? "Final Score: " : "Итоговый счёт: ")
                               + std::to_string(score);
        sf::Text scoreText(font, toSfString(scoreStr), 32);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition({300, 340});
        window.draw(scoreText);

        std::string hintStr = english
            ? "Press Enter to return to menu"
            : "Нажмите Enter для возврата в меню";
        sf::Text hint(font, toSfString(hintStr), 20);
        hint.setFillColor(sf::Color(200, 200, 200));
        hint.setPosition({280, 450});
        window.draw(hint);
    }
};

// ==================== Точка входа ====================
int main() {
    TetrisGame game;
    game.run();
    return 0;
}