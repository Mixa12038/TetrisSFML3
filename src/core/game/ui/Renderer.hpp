#pragma once
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#include <optional>
#include "../core/Types.hpp"
#include "../game/GameLogic.hpp"
#include "../game/Leaderboard.hpp"

namespace tetris {

class Renderer {
public:
    explicit Renderer(sf::RenderWindow& window);

    void loadFont();

    void drawMenu(bool english, int menuIndex, const std::vector<sf::Text>& menuTexts,
                  const std::optional<sf::Text>& title);
    void drawLanguageSelect(bool english, int langIndex);
    void drawSpeedSelect(bool english, int speedIndex);
    void drawGame(const GameLogic& logic, bool english, int speedIndex);
    void drawPaused(const GameLogic& logic, bool english, int speedIndex);
    void drawLeaderboard(const Leaderboard& lb, bool english);
    void drawNameInput(const GameLogic& logic, bool english,
                       const std::string& playerName, int speedIndex);
    void drawGameOver(const GameLogic& logic, bool english, int speedIndex);

    const sf::Font& font() const { return font_; }
    bool fontLoaded() const { return fontLoaded_; }

private:
    sf::RenderWindow& window_;
    sf::Font font_;
    bool fontLoaded_ = false;

    void drawOverlay(sf::Uint8 alpha);
    void drawGameInternal(const GameLogic& logic, bool english, int speedIndex);
};

} // namespace tetris