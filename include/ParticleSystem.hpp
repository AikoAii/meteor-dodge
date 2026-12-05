#pragma once

#include <cstddef>
#include <raylib.h>
#include <vector>

struct Particle {
    Vector2 pos{};
    Vector2 vel{};
    float radius{3.0f};
    float life{0.0f};
    float maxLife{0.5f};
    Color color{WHITE};
};

class ParticleSystem {
public:
    // Emit a burst of particles with randomized direction, speed, size, and lifetime
    void Emit(Vector2 origin, int count, Color color,
              float minSpeed, float maxSpeed,
              float minLife, float maxLife,
              float minRadius, float maxRadius);

    void Update(float dt);
    void Draw() const;
    void Clear() noexcept;

    [[nodiscard]] std::size_t Count() const noexcept { return particles.size(); }

private:
    std::vector<Particle> particles;
};
