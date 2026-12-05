#include "Config.hpp"
#include "Hazard.hpp"
#include "ParticleSystem.hpp"
#include "Player.hpp"
#include <cassert>
#include <cmath>

int main() {
    // 1. Player movement, diagonal normalization, and screen clamping
    Player player;
    Vector2 start = player.Position();
    player.Update(0.1f, {1.0f, 0.0f});
    assert(player.Position().x > start.x);

    player.Reset();
    assert(std::abs(player.Position().x - start.x) < 1e-4f);
    assert(std::abs(player.Position().y - start.y) < 1e-4f);

    for (int i = 0; i < 200; ++i) {
        player.Update(0.05f, {1.0f, 1.0f});
    }
    assert(player.Position().x <= static_cast<float>(cfg::SCREEN_W) - player.Radius() + 1e-4f);
    assert(player.Position().y <= static_cast<float>(cfg::SCREEN_H) - player.Radius() + 1e-4f);

    // 2. Hazard update and off-screen boundary check
    Hazard h{
        .pos = {100.0f, static_cast<float>(cfg::SCREEN_H) + 5.0f},
        .vel = {0.0f, 200.0f},
        .radius = 20.0f,
    };
    assert(!h.IsOffScreen(static_cast<float>(cfg::SCREEN_H)));
    h.Update(0.5f);
    assert(h.IsOffScreen(static_cast<float>(cfg::SCREEN_H)));

    // 3. Particle emit, lifetime expiration, and cleanup
    ParticleSystem ps;
    ps.Emit({400.0f, 300.0f}, 10, WHITE, 50.0f, 100.0f, 0.1f, 0.2f, 2.0f, 4.0f);
    assert(ps.Count() == 10);
    ps.Update(0.3f);
    assert(ps.Count() == 0);

    return 0;
}
