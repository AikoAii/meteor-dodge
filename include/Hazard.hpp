#pragma once

#include <raylib.h>

struct Hazard {
    Vector2 pos{};
    Vector2 vel{};
    float radius{20.0f};
    float rotation{0.0f};
    float rotSpeed{0.0f};
    int sides{6};
    Color color{RED};

    void Update(float dt);
    void Draw() const;

    // True once the meteor fully exits the bottom edge
    [[nodiscard]] bool IsOffScreen(float screenHeight) const noexcept;
};

// Spawn a randomized meteor above the top edge scaled by elapsed difficulty time
[[nodiscard]] Hazard MakeRandomHazard(float difficultyTime);
