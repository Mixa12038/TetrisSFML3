#include "TetrisGame.hpp"
#include <algorithm>

void TetrisGame::initBackground() {
    if (!bgTexture.resize({WIN_W, WIN_H})) {
        bgTextureReady = false;
        return;
    }
    bgTexture.setSmooth(true);
    bgTextureReady = true;

    std::uniform_int_distribution<int> shapeDist(0, 6);
    std::uniform_real_distribution<float> xDist(0.f, WIN_W);
    std::uniform_real_distribution<float> yDist(-400.f, 0.f);
    std::uniform_real_distribution<float> speedDist(40.f, 120.f);
    std::uniform_real_distribution<float> scaleDist(0.8f, 1.4f);

    for (int i = 0; i < 15; ++i) {
        FallingPiece p;
        int idx = shapeDist(bgRng);
        p.shape = SHAPES[idx];
        p.color = SHAPE_COLORS[idx];
        p.color.a = 70;
        p.pos = {xDist(bgRng), yDist(bgRng)};
        p.speed = speedDist(bgRng);
        p.scale = scaleDist(bgRng);
        bgPieces.push_back(p);
    }
}

void TetrisGame::updateBackground(float dt) {
    std::uniform_int_distribution<int> shapeDist(0, 6);
    std::uniform_real_distribution<float> xDist(0.f, WIN_W);
    std::uniform_real_distribution<float> speedDist(40.f, 120.f);
    std::uniform_real_distribution<float> scaleDist(0.8f, 1.4f);

    for (auto& p : bgPieces) {
        p.pos.y += p.speed * dt;
    }

    bgPieces.erase(
        std::remove_if(bgPieces.begin(), bgPieces.end(),
            [](const FallingPiece& p) { return p.pos.y > WIN_H + 100.f; }),
        bgPieces.end()
    );

    bgSpawnTimer += dt;
    if (bgSpawnTimer >= 0.6f) {
        bgSpawnTimer = 0.f;
        FallingPiece p;
        int idx = shapeDist(bgRng);
        p.shape = SHAPES[idx];
        p.color = SHAPE_COLORS[idx];
        p.color.a = 70;
        p.pos = {xDist(bgRng), -100.f};
        p.speed = speedDist(bgRng);
        p.scale = scaleDist(bgRng);
        bgPieces.push_back(p);
    }
}

void TetrisGame::renderBackground() {
    if (!bgTextureReady) {
        window.clear(sf::Color(20, 20, 30));
        return;
    }

    bgTexture.clear(sf::Color(20, 20, 30));

    const float CELL = 22.f;
    for (auto& p : bgPieces) {
        for (auto& cell : p.shape) {
            sf::RectangleShape rect({CELL * p.scale, CELL * p.scale});
            rect.setPosition({
                p.pos.x + cell.x * CELL * p.scale,
                p.pos.y + cell.y * CELL * p.scale
            });
            rect.setFillColor(p.color);
            bgTexture.draw(rect);
        }
    }

    bgTexture.display();

    sf::Sprite sprite(bgTexture.getTexture());
    sprite.setScale({1.f, 1.f});
    window.draw(sprite);
}