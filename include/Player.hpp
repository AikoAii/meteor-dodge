#pragma once

#include "Config.hpp"
#include <raylib.h>

class Player {
public:
    Player();

    // Reset player back to starting position and zero velocity
    void Reset();

    // Apply acceleration, damping, and screen boundary clamping
    void Update(float dt, Vector2 inputDir);

    // Draw player ship using primitive shapes
    void Draw() const;

    [[nodiscard]] Vector2 Position() const noexcept { return pos; }
    [[nodiscard]] float Radius() const noexcept { return radius; }
    [[nodiscard]] bool IsMoving() const noexcept;

private:
    Vector2 pos{};
    Vector2 vel{};
    float radius{cfg::PLAYER_RADIUS};
    float tilt{0.0f};
};
