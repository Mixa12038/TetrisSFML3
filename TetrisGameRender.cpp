#include "TetrisGame.hpp"
#include <algorithm>

void TetrisGame::render() {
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

void TetrisGame::renderMenu() {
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

void TetrisGame::renderLanguageSelect() {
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
                       ? sf::Color::Yellow : sf::Color::White);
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

void TetrisGame::renderSpeedSelect() {
    if (!fontLoaded) return;

    std::string titleStr = english ? "Select Speed" : "Выберите скорость";
    sf::Text title(font, toSfString(titleStr), 40);
    title.setFillColor(sf::Color::Cyan);
    title.setPosition({280, 130});
    window.draw(title);

    std::vector<std::string> options;
    if (!english) options = {"Медленно", "Нормально", "Быстро", "Очень быстро"};
    else options = {"Slow", "Normal", "Fast", "Very Fast"};

    for (size_t i = 0; i < options.size(); ++i) {
        sf::Text t(font, toSfString(options[i]), 32);
        t.setFillColor(i == static_cast<size_t>(speedIndex)
                       ? sf::Color::Yellow : sf::Color::White);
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

void TetrisGame::renderGame() {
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

        std::string scoreStr = (english ? "Score: " : "Очки: ") + std::to_string(score);
        sf::Text scoreText(font, toSfString(scoreStr), 24);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition({panelX, 80});
        window.draw(scoreText);

        std::string linesStr = (english ? "Lines: " : "Линии: ") + std::to_string(linesCleared);
        sf::Text linesText(font, toSfString(linesStr), 24);
        linesText.setFillColor(sf::Color::White);
        linesText.setPosition({panelX, 120});
        window.draw(linesText);

        std::vector<std::string> speedNames;
        if (!english) speedNames = {"Медленно", "Нормально", "Быстро", "Очень быстро"};
        else speedNames = {"Slow", "Normal", "Fast", "Very Fast"};
        std::string speedStr = (english ? "Speed: " : "Скорость: ") + speedNames[speedIndex];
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

void TetrisGame::renderPaused() {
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

    std::string hint1 = english ? "P / ESC — continue" : "P / ESC — продолжить";
    sf::Text h1(font, toSfString(hint1), 24);
    h1.setFillColor(sf::Color::White);
    h1.setPosition({320, 380});
    window.draw(h1);

    std::string hint2 = english ? "Q — exit to menu" : "Q — выйти в меню";
    sf::Text h2(font, toSfString(hint2), 24);
    h2.setFillColor(sf::Color(200, 200, 200));
    h2.setPosition({320, 430});
    window.draw(h2);
}

void TetrisGame::renderLeaderboard() {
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

    std::string hintStr = english ? "Press ESC or Enter to return" : "ESC или Enter — назад";
    sf::Text hint(font, toSfString(hintStr), 18);
    hint.setFillColor(sf::Color(150, 150, 150));
    hint.setPosition({250, 620});
    window.draw(hint);
}

void TetrisGame::renderNameInput() {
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

void TetrisGame::renderGameOver() {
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