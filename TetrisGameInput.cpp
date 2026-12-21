#include "TetrisGame.hpp"

void TetrisGame::handleEvents() {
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
                } else if (ch >= 32 && ch != 127) {
                    if (ch < 128) {
                        playerName.push_back(static_cast<char>(ch));
                    } else if (ch < 0x800) {
                        playerName.push_back(static_cast<char>(0xC0 | (ch >> 6)));
                        playerName.push_back(static_cast<char>(0x80 | (ch & 0x3F)));
                    } else if (ch < 0x10000) {
                        playerName.push_back(static_cast<char>(0xE0 | (ch >> 12)));
                        playerName.push_back(static_cast<char>(0x80 | ((ch >> 6) & 0x3F)));
                        playerName.push_back(static_cast<char>(0x80 | (ch & 0x3F)));
                    }
                    if (playerName.size() > 40) playerName.resize(40);
                }
            }
        }
    }
}

void TetrisGame::handleKey(sf::Keyboard::Key key) {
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