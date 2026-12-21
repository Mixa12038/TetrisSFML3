#include "Localization.hpp"

namespace tetris {

namespace {
    const std::array<std::string, 5> MENU_RU =
        {"Начать игру", "Таблица лидеров", "Выбор языка", "Скорость", "Выход"};
    const std::array<std::string, 5> MENU_EN =
        {"Start Game", "Leaderboard", "Language", "Speed", "Exit"};

    const std::array<std::string, 4> SPEED_RU =
        {"Медленно", "Нормально", "Быстро", "Очень быстро"};
    const std::array<std::string, 4> SPEED_EN =
        {"Slow", "Normal", "Fast", "Very Fast"};
}

std::string Localization::menuLabel(int index, bool english) {
    return english ? MENU_EN[index] : MENU_RU[index];
}
std::string Localization::speedName(int index, bool english) {
    return english ? SPEED_EN[index] : SPEED_RU[index];
}
std::string Localization::hintMenu(bool en) {
    return en ? "Arrows: navigate, Enter: select"
              : "Стрелки: выбор, Enter: подтвердить";
}
std::string Localization::hintSelect(bool en) {
    return en ? "Arrows: select, Enter: confirm, ESC: back"
              : "Стрелки: выбор, Enter: подтвердить, ESC: назад";
}
std::string Localization::pauseTitle(bool en) { return en ? "PAUSED" : "ПАУЗА"; }
std::string Localization::pauseHintContinue(bool en) {
    return en ? "P / ESC — continue" : "P / ESC — продолжить";
}
std::string Localization::pauseHintQuit(bool en) {
    return en ? "Q — exit to menu" : "Q — выйти в меню";
}
std::string Localization::gameOver(bool en) { return en ? "GAME OVER" : "ИГРА ОКОНЧЕНА"; }
std::string Localization::finalScorePrefix(bool en) {
    return en ? "Final Score: " : "Итоговый счёт: ";
}
std::string Localization::namePrompt(bool en) {
    return en ? "Enter your name and press Enter:"
              : "Введите ваше имя и нажмите Enter:";
}
std::string Localization::nameHint(bool en) {
    return en ? "Press Enter to save, ESC to skip"
              : "Enter — сохранить, ESC — пропустить";
}
std::string Localization::leaderboardTitle(bool en) {
    return en ? "Leaderboard" : "Таблица лидеров";
}
std::string Localization::leaderboardEmpty(bool en) {
    return en ? "No records yet." : "Пока нет записей.";
}
std::string Localization::backHint(bool en) {
    return en ? "Press ESC or Enter to return" : "ESC или Enter — назад";
}
std::string Localization::languageTitle(bool en) {
    return en ? "Select Language" : "Выберите язык";
}
std::string Localization::speedTitle(bool en) {
    return en ? "Select Speed" : "Выберите скорость";
}
std::string Localization::fallIntervalPrefix(bool en) {
    return en ? "Fall interval: " : "Интервал падения: ";
}
std::string Localization::scoreLabel(bool en) { return en ? "Score: " : "Очки: "; }
std::string Localization::linesLabel(bool en) { return en ? "Lines: " : "Линии: "; }
std::string Localization::speedLabel(bool en) { return en ? "Speed: " : "Скорость: "; }
std::string Localization::nextLabel(bool en) { return en ? "Next:" : "Следующая:"; }
std::string Localization::pauseLabel(bool en) { return en ? "P/ESC: Pause" : "P/ESC: Пауза"; }
std::string Localization::gameOverTitle(bool en) { return en ? "GAME OVER" : "ИГРА ОКОНЧЕНА"; }
std::string Localization::backToMenuHint(bool en) {
    return en ? "Press Enter to return to menu"
              : "Нажмите Enter для возврата в меню";
}

} // namespace tetris