#include "Player.hpp"
#include <algorithm>
#include <cmath>

Player::Player() {
    Reset();
}

void Player::Reset() {
    pos = {cfg::SCREEN_W * 0.5f, cfg::SCREEN_H - 90.0f};
    vel = {0.0f, 0.0f};
    tilt = 0.0f;
}

void Player::Update(float dt, Vector2 inputDir) {
    // Normalize diagonal input so diagonal speed matches cardinal speed
    float len = std::hypot(inputDir.x, inputDir.y);
    if (len > 1e-4f) {
        inputDir.x /= len;
        inputDir.y /= len;
    }

    vel.x += inputDir.x * cfg::PLAYER_ACCEL * dt;
    vel.y += inputDir.y * cfg::PLAYER_ACCEL * dt;

    // Frame-rate independent exponential damping for crisp deceleration
    float damp = std::exp(-cfg::PLAYER_DAMPING * dt);
    vel.x *= damp;
    vel.y *= damp;

    // Clamp max velocity magnitude
    float speed = std::hypot(vel.x, vel.y);
    if (speed > cfg::PLAYER_MAX_SPEED) {
        float scale = cfg::PLAYER_MAX_SPEED / speed;
        vel.x *= scale;
        vel.y *= scale;
    }

    pos.x = std::clamp(pos.x + vel.x * dt, radius, static_cast<float>(cfg::SCREEN_W) - radius);
    pos.y = std::clamp(pos.y + vel.y * dt, radius, static_cast<float>(cfg::SCREEN_H) - radius);

    // Subtle visual bank angle proportional to horizontal velocity
    float targetTilt = (vel.x / cfg::PLAYER_MAX_SPEED) * 0.35f;
    tilt += (targetTilt - tilt) * std::min(1.0f, dt * 14.0f);
}

void Player::Draw() const {
    float c = std::cos(tilt);
    float s = std::sin(tilt);
    auto toWorld = [&](Vector2 local) -> Vector2 {
        return {pos.x + local.x * c - local.y * s, pos.y + local.x * s + local.y * c};
    };

    // Counter-clockwise vertices in screen space
    Vector2 nose = toWorld({0.0f, -radius * 1.35f});
    Vector2 leftWing = toWorld({-radius, radius * 0.95f});
    Vector2 rightWing = toWorld({radius, radius * 0.95f});

    DrawTriangle(nose, leftWing, rightWing, cfg::PLAYER_COLOR);
    DrawTriangleLines(nose, leftWing, rightWing, cfg::PLAYER_CORE);
    DrawCircleV(pos, radius * 0.32f, cfg::PLAYER_CORE);
}

bool Player::IsMoving() const noexcept {
    return (vel.x * vel.x + vel.y * vel.y) > 400.0f;
}
