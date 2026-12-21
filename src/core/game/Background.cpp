#include "Background.hpp"
#include "../core/Constants.hpp"
#include <algorithm>

namespace tetris {

void Background::init() {
    if (!texture_.resize({WIN_W, WIN_H})) {
        ready_ = false;
        return;
    }
    texture_.setSmooth(true);
    ready_ = true;

    std::uniform_int_distribution<int> shapeDist(0, 6);
    std::uniform_real_distribution<float> xDist(0.f, WIN_W);
    std::uniform_real_distribution<float> yDist(-400.f, 0.f);
    std::uniform_real_distribution<float> speedDist(40.f, 120.f);
    std::uniform_real_distribution<float> scaleDist(0.8f, 1.4f);

    for (int i = 0; i < 15; ++i) {
        FallingPiece p;
        int idx = shapeDist(rng_);
        p.shape = SHAPES[idx];
        p.color = SHAPE_COLORS[idx];
        p.color.a = 70;
        p.pos = {xDist(rng_), yDist(rng_)};
        p.speed = speedDist(rng_);
        p.scale = scaleDist(rng_);
        pieces_.push_back(p);
    }
}

void Background::update(float dt) {
    std::uniform_int_distribution<int> shapeDist(0, 6);
    std::uniform_real_distribution<float> xDist(0.f, WIN_W);
    std::uniform_real_distribution<float> speedDist(40.f, 120.f);
    std::uniform_real_distribution<float> scaleDist(0.8f, 1.4f);

    for (auto& p : pieces_) p.pos.y += p.speed * dt;

    pieces_.erase(
        std::remove_if(pieces_.begin(), pieces_.end(),
            [](const FallingPiece& p) { return p.pos.y > WIN_H + 100.f; }),
        pieces_.end()
    );

    spawnTimer_ += dt;
    if (spawnTimer_ >= 0.6f) {
        spawnTimer_ = 0.f;
        FallingPiece p;
        int idx = shapeDist(rng_);
        p.shape = SHAPES[idx];
        p.color = SHAPE_COLORS[idx];
        p.color.a = 70;
        p.pos = {xDist(rng_), -100.f};
        p.speed = speedDist(rng_);
        p.scale = scaleDist(rng_);
        pieces_.push_back(p);
    }
}

void Background::render(sf::RenderWindow& window) {
    if (!ready_) {
        window.clear(sf::Color(20, 20, 30));
        return;
    }

    texture_.clear(sf::Color(20, 20, 30));
    const float CELL = 22.f;
    for (auto& p : pieces_) {
        for (auto& cell : p.shape) {
            sf::RectangleShape rect({CELL * p.scale, CELL * p.scale});
            rect.setPosition({
                p.pos.x + cell.x * CELL * p.scale,
                p.pos.y + cell.y * CELL * p.scale
            });
            rect.setFillColor(p.color);
            texture_.draw(rect);
        }
    }
    texture_.display();

    sf::Sprite sprite(texture_.getTexture());
    window.draw(sprite);
}

} // namespace tetris