#pragma once
#include <array>
#include <string>

namespace tetris {

// Простой хелпер: возвращает строку по ключу и языку.
class Localization {
public:
    static std::string menuLabel(int index, bool english);
    static std::string speedName(int index, bool english);
    static std::string hintMenu(bool english);
    static std::string hintSelect(bool english);
    static std::string pauseTitle(bool english);
    static std::string pauseHintContinue(bool english);
    static std::string pauseHintQuit(bool english);
    static std::string gameOver(bool english);
    static std::string finalScorePrefix(bool english);
    static std::string namePrompt(bool english);
    static std::string nameHint(bool english);
    static std::string leaderboardTitle(bool english);
    static std::string leaderboardEmpty(bool english);
    static std::string backHint(bool english);
    static std::string languageTitle(bool english);
    static std::string speedTitle(bool english);
    static std::string fallIntervalPrefix(bool english);
    static std::string scoreLabel(bool english);
    static std::string linesLabel(bool english);
    static std::string speedLabel(bool english);
    static std::string nextLabel(bool english);
    static std::string pauseLabel(bool english);
    static std::string gameOverTitle(bool english);
    static std::string backToMenuHint(bool english);
};

} // namespace tetris