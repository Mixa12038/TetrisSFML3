#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <array>
#include <string>
#include <random>
#include <optional>
#include <deque>
#include <cstdint>

// ==================== Константы ====================
constexpr int COLS = 10;
constexpr int ROWS = 20;
constexpr float CELL_SIZE = 30.f;
constexpr float BOARD_X = 100.f;
constexpr float BOARD_Y = 50.f;
constexpr int WIN_W = 900;
constexpr int WIN_H = 700;

// ==================== Вспомогательные функции ====================
sf::String toSfString(const std::string& s);
sf::String toSfString(const char* s);
sf::Vector2f cellToPixel(int col, int row);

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

using Shape = std::array<sf::Vector2i, 4>;

// Объявлены в TetrisGameData.cpp
extern const std::array<Shape, 7> SHAPES;
extern const std::array<sf::Color, 7> SHAPE_COLORS;

// ==================== Класс игры ====================
class TetrisGame {
public:
    TetrisGame();
    void run();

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

    // TetrisGameData.cpp
    void loadFont();
    void loadLeaderboard();
    void saveLeaderboard();
    void addScore(const std::string& name, int sc);

    // TetrisGameBackground.cpp
    void initBackground();
    void updateBackground(float dt);
    void renderBackground();

    // TetrisGame.cpp
    int pickRandomShape();
    void initMenuTexts();
    void updateMenuTexts();
    void updateMenuHighlight();
    void resetGame();
    void spawnPiece();
    bool canPlace(const Shape& shape, sf::Vector2i pos);
    void lockPiece();
    void checkLines();
    void finishClearing();
    void movePiece(int dx, int dy);
    void rotatePiece();
    void hardDrop();
    void update(float dt);

    // TetrisGameInput.cpp
    void handleEvents();
    void handleKey(sf::Keyboard::Key key);

    // TetrisGameRender.cpp
    void render();
    void renderMenu();
    void renderLanguageSelect();
    void renderSpeedSelect();
    void renderGame();
    void renderPaused();
    void renderLeaderboard();
    void renderNameInput();
    void renderGameOver();
};