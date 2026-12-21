#pragma once

namespace tetris {

constexpr int COLS = 10;
constexpr int ROWS = 20;
constexpr float CELL_SIZE = 30.f;
constexpr float BOARD_X = 100.f;
constexpr float BOARD_Y = 50.f;
constexpr int WIN_W = 900;
constexpr int WIN_H = 700;

// Интервалы падения (секунды) для 4 уровней скорости.
constexpr float SPEED_INTERVALS[4] = {1.2f, 0.8f, 0.45f, 0.2f};

} // namespace tetris