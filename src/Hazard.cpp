#include "Hazard.hpp"
#include "Config.hpp"
#include <array>

namespace {

constexpr std::array<Color, 3> HAZARD_COLORS{
    cfg::HAZARD_CORAL,
    cfg::HAZARD_AMBER,
    cfg::HAZARD_VIOLET,
};

float RandRange(float minVal, float maxVal) {
    float t = static_cast<float>(GetRandomValue(0, 10000)) / 10000.0f;
    return minVal + t * (maxVal - minVal);
}

}  // namespace

void Hazard::Update(float dt) {
    pos.x += vel.x * dt;
    pos.y += vel.y * dt;
    rotation += rotSpeed * dt;
}

void Hazard::Draw() const {
    DrawPoly(pos, sides, radius, rotation, ColorAlpha(color, 0.28f));
    DrawPolyLinesEx(pos, sides, radius, rotation, 2.5f, color);
}

bool Hazard::IsOffScreen(float screenHeight) const noexcept {
    return (pos.y - radius) > screenHeight + 20.0f;
}

Hazard MakeRandomHazard(float difficultyTime) {
    float radius = RandRange(14.0f, 36.0f);
    float spawnX = RandRange(radius, static_cast<float>(cfg::SCREEN_W) - radius);

    // Smaller meteors fall slightly faster; overall speed scales with elapsed time
    float sizeFactor = 1.25f - (radius - 14.0f) / 60.0f;
    float baseSpeed = cfg::HAZARD_BASE_SPEED + difficultyTime * cfg::HAZARD_SPEED_PER_SEC;
    float speedY = baseSpeed * sizeFactor * RandRange(0.90f, 1.20f);
    float driftX = RandRange(-45.0f, 45.0f) * (1.0f + difficultyTime * 0.02f);

    return Hazard{
        .pos = {spawnX, -radius - 10.0f},
        .vel = {driftX, speedY},
        .radius = radius,
        .rotation = RandRange(0.0f, 360.0f),
        .rotSpeed = RandRange(-140.0f, 140.0f),
        .sides = GetRandomValue(5, 8),
        .color = HAZARD_COLORS[static_cast<std::size_t>(GetRandomValue(0, 2))],
    };
}
