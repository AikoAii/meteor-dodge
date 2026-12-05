#pragma once

#include <raylib.h>

namespace cfg {

inline constexpr int SCREEN_W = 800;
inline constexpr int SCREEN_H = 600;
inline constexpr int TARGET_FPS = 60;
inline constexpr const char* WINDOW_TITLE = "Meteor Dodge";

// Player movement tuning
inline constexpr float PLAYER_RADIUS = 15.0f;
inline constexpr float PLAYER_MAX_SPEED = 420.0f;
inline constexpr float PLAYER_ACCEL = 2600.0f;
inline constexpr float PLAYER_DAMPING = 9.0f;

// Difficulty progression tuning
inline constexpr float SPAWN_INTERVAL_START = 0.70f;
inline constexpr float SPAWN_INTERVAL_MIN = 0.14f;
inline constexpr float SPAWN_DECAY_PER_SEC = 0.014f;
inline constexpr float HAZARD_BASE_SPEED = 200.0f;
inline constexpr float HAZARD_SPEED_PER_SEC = 7.5f;
inline constexpr float SCORE_PER_SEC = 10.0f;

// Modern slate + neon arcade palette
inline constexpr Color BG_COLOR{15, 23, 42, 255};
inline constexpr Color GRID_COLOR{30, 41, 59, 255};
inline constexpr Color OVERLAY_COLOR{15, 23, 42, 195};
inline constexpr Color PLAYER_COLOR{56, 189, 248, 255};
inline constexpr Color PLAYER_CORE{224, 242, 254, 255};
inline constexpr Color THRUSTER_COLOR{34, 211, 238, 255};
inline constexpr Color HAZARD_CORAL{244, 63, 94, 255};
inline constexpr Color HAZARD_AMBER{251, 146, 60, 255};
inline constexpr Color HAZARD_VIOLET{168, 85, 247, 255};
inline constexpr Color TEXT_PRIMARY{248, 250, 252, 255};
inline constexpr Color TEXT_MUTED{148, 163, 184, 255};
inline constexpr Color ACCENT_GOLD{250, 204, 21, 255};

}  // namespace cfg
