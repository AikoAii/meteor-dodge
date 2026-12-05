#pragma once

#include "Hazard.hpp"
#include "ParticleSystem.hpp"
#include "Player.hpp"
#include <raylib.h>
#include <vector>

enum class GameState {
    MENU,
    PLAYING,
    GAME_OVER
};

class Game {
public:
    // Initialize Raylib window and run the main game loop until closed
    void Run();

private:
    GameState state{GameState::MENU};
    Player player;
    std::vector<Hazard> hazards;
    ParticleSystem particles;

    float score{0.0f};
    float highScore{0.0f};
    float elapsedTime{0.0f};
    float spawnTimer{0.0f};
    float thrusterTimer{0.0f};

    void Reset();
    void Update(float dt);
    void Draw() const;
    void DrawBackground() const;
    void DrawUI() const;

    [[nodiscard]] Vector2 ReadMovementInput() const;
};
