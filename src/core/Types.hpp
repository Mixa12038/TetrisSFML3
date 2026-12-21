#pragma once
#include <string>

namespace tetris {

enum class GameState {
    Menu, Playing, Paused, Leaderboard, GameOver,
    LanguageSelect, NameInput, SpeedSelect
};

enum class MenuOption { Start, Leaderboard, Language, Speed, Exit, Count };

struct LeaderboardEntry {
    std::string name;
    int score;
};

} // namespace tetris