#include "Game.hpp"
#include "Config.hpp"
#include <algorithm>

namespace {

void DrawCenteredText(const char* text, int y, int fontSize, Color color) {
    int width = MeasureText(text, fontSize);
    DrawText(text, (cfg::SCREEN_W - width) / 2, y, fontSize, color);
}

}  // namespace

void Game::Run() {
    InitWindow(cfg::SCREEN_W, cfg::SCREEN_H, cfg::WINDOW_TITLE);
    SetTargetFPS(cfg::TARGET_FPS);

    while (!WindowShouldClose()) {
        // Cap delta time to prevent physics spikes after window drag/pause
        float dt = std::min(GetFrameTime(), 0.05f);
        Update(dt);
        Draw();
    }

    CloseWindow();
}

void Game::Reset() {
    player.Reset();
    hazards.clear();
    particles.Clear();
    score = 0.0f;
    elapsedTime = 0.0f;
    spawnTimer = 0.20f;
    thrusterTimer = 0.0f;
    state = GameState::PLAYING;
}

Vector2 Game::ReadMovementInput() const {
    Vector2 dir{0.0f, 0.0f};
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) dir.x -= 1.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) dir.x += 1.0f;
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) dir.y -= 1.0f;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) dir.y += 1.0f;
    return dir;
}

void Game::Update(float dt) {
    switch (state) {
        case GameState::MENU:
            if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
                Reset();
            }
            break;

        case GameState::PLAYING: {
            elapsedTime += dt;
            score += cfg::SCORE_PER_SEC * dt;

            player.Update(dt, ReadMovementInput());

            // Emit subtle thruster particles while moving
            thrusterTimer -= dt;
            if (player.IsMoving() && thrusterTimer <= 0.0f) {
                Vector2 exhaust{player.Position().x, player.Position().y + player.Radius() * 0.8f};
                particles.Emit(exhaust, 2, cfg::THRUSTER_COLOR, 30.0f, 90.0f, 0.15f, 0.30f, 2.0f, 4.0f);
                thrusterTimer = 0.03f;
            }

            // Spawn hazards faster as elapsedTime increases
            spawnTimer -= dt;
            if (spawnTimer <= 0.0f) {
                hazards.push_back(MakeRandomHazard(elapsedTime));
                float interval = std::max(cfg::SPAWN_INTERVAL_MIN,
                                          cfg::SPAWN_INTERVAL_START - elapsedTime * cfg::SPAWN_DECAY_PER_SEC);
                spawnTimer = interval;
            }

            for (auto& h : hazards) {
                h.Update(dt);
            }
            std::erase_if(hazards, [](const Hazard& h) { return h.IsOffScreen(static_cast<float>(cfg::SCREEN_H)); });

            particles.Update(dt);

            // Check player vs hazard collisions
            for (const auto& h : hazards) {
                if (CheckCollisionCircles(player.Position(), player.Radius() * 0.82f, h.pos, h.radius * 0.88f)) {
                    particles.Emit(player.Position(), 36, cfg::PLAYER_COLOR, 80.0f, 320.0f, 0.35f, 0.85f, 2.5f, 6.0f);
                    particles.Emit(player.Position(), 20, h.color, 60.0f, 260.0f, 0.30f, 0.70f, 2.0f, 5.0f);
                    highScore = std::max(highScore, score);
                    state = GameState::GAME_OVER;
                    break;
                }
            }
            break;
        }

        case GameState::GAME_OVER:
            particles.Update(dt);
            if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_SPACE)) {
                Reset();
            }
            break;
    }
}

void Game::DrawBackground() const {
    constexpr int step = 40;
    for (int x = step; x < cfg::SCREEN_W; x += step) {
        DrawLine(x, 0, x, cfg::SCREEN_H, cfg::GRID_COLOR);
    }
    for (int y = step; y < cfg::SCREEN_H; y += step) {
        DrawLine(0, y, cfg::SCREEN_W, y, cfg::GRID_COLOR);
    }
}

void Game::DrawUI() const {
    switch (state) {
        case GameState::MENU:
            DrawCenteredText("METEOR DODGE", 190, 52, cfg::PLAYER_COLOR);
            DrawCenteredText("Move with WASD or Arrow Keys", 270, 22, cfg::TEXT_MUTED);
            DrawCenteredText("Press SPACE or ENTER to Start", 340, 24, cfg::TEXT_PRIMARY);
            break;

        case GameState::PLAYING: {
            int level = 1 + static_cast<int>(elapsedTime / 10.0f);
            DrawText(TextFormat("SCORE  %d", static_cast<int>(score)), 20, 16, 24, cfg::TEXT_PRIMARY);
            DrawText(TextFormat("BEST  %d", static_cast<int>(std::max(highScore, score))), 20, 44, 18, cfg::TEXT_MUTED);
            const char* lvlText = TextFormat("LVL %d", level);
            DrawText(lvlText, cfg::SCREEN_W - MeasureText(lvlText, 22) - 20, 16, 22, cfg::ACCENT_GOLD);
            break;
        }

        case GameState::GAME_OVER:
            DrawRectangle(0, 0, cfg::SCREEN_W, cfg::SCREEN_H, cfg::OVERLAY_COLOR);
            DrawCenteredText("GAME OVER", 180, 52, cfg::HAZARD_CORAL);
            DrawCenteredText(TextFormat("Score: %d", static_cast<int>(score)), 255, 28, cfg::TEXT_PRIMARY);
            DrawCenteredText(TextFormat("Best: %d", static_cast<int>(highScore)), 295, 22, cfg::ACCENT_GOLD);
            DrawCenteredText("Press R or SPACE for Instant Restart", 365, 22, cfg::TEXT_MUTED);
            break;
    }
}

void Game::Draw() const {
    BeginDrawing();
    ClearBackground(cfg::BG_COLOR);

    DrawBackground();
    particles.Draw();
    for (const auto& h : hazards) {
        h.Draw();
    }
    if (state == GameState::PLAYING) {
        player.Draw();
    }
    DrawUI();

    EndDrawing();
}
