#pragma once
#include <SFML/Graphics/RenderTexture.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <random>
#include <vector>
#include "../core/Shapes.hpp"

namespace tetris {

class Background {
public:
    void init();
    void update(float dt);
    void render(sf::RenderWindow& window);

private:
    struct FallingPiece {
        Shape shape;
        sf::Color color;
        sf::Vector2f pos;
        float speed;
        float scale;
    };
    std::vector<FallingPiece> pieces_;
    sf::RenderTexture texture_;
    bool ready_ = false;
    float spawnTimer_ = 0.f;
    std::mt19937 rng_{std::random_device{}()};
};

} // namespace tetris