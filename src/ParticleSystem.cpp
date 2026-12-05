#include "ParticleSystem.hpp"
#include <cmath>
#include <vector>

namespace {

float RandUnit() {
    return static_cast<float>(GetRandomValue(0, 10000)) / 10000.0f;
}

float LerpVal(float a, float b, float t) {
    return a + (b - a) * t;
}

}  // namespace

void ParticleSystem::Emit(Vector2 origin, int count, Color color,
                          float minSpeed, float maxSpeed,
                          float minLife, float maxLife,
                          float minRadius, float maxRadius) {
    constexpr float twoPi = 6.2831853f;
    particles.reserve(particles.size() + static_cast<std::size_t>(count));

    for (int i = 0; i < count; ++i) {
        float angle = RandUnit() * twoPi;
        float speed = LerpVal(minSpeed, maxSpeed, RandUnit());
        float life = LerpVal(minLife, maxLife, RandUnit());

        particles.push_back(Particle{
            .pos = origin,
            .vel = {std::cos(angle) * speed, std::sin(angle) * speed},
            .radius = LerpVal(minRadius, maxRadius, RandUnit()),
            .life = life,
            .maxLife = life,
            .color = color,
        });
    }
}

void ParticleSystem::Update(float dt) {
    for (auto& p : particles) {
        p.pos.x += p.vel.x * dt;
        p.pos.y += p.vel.y * dt;
        p.vel.x *= 0.96f;
        p.vel.y *= 0.96f;
        p.life -= dt;
    }

    std::erase_if(particles, [](const Particle& p) { return p.life <= 0.0f; });
}

void ParticleSystem::Draw() const {
    for (const auto& p : particles) {
        float alpha = (p.maxLife > 0.0f) ? (p.life / p.maxLife) : 0.0f;
        DrawCircleV(p.pos, p.radius * (0.4f + 0.6f * alpha), ColorAlpha(p.color, alpha));
    }
}

void ParticleSystem::Clear() noexcept {
    particles.clear();
}
