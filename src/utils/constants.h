#pragma once

#include "game_math.h"


// Physics realted
inline constexpr double FIXED_PHYSICS_DELTA_TIME = 0.01; // in seconds i.e. 10ms per physics update

// Renderer related
inline constexpr Vec2 INTERNAL_RENDER_RESOLUTION = {642.0f, 362.0f};
inline constexpr int unsigned INTERNAL_RENDER_RESOLUTION_BORDER_PIXELS = 2;
inline constexpr Vec2 DEFAULT_WINDOW_RESOLUTION = {1280.0f, 720.0f};
inline constexpr int unsigned MAX_RENDER_COMMANDS_PER_FRAME = 100000;
inline constexpr int unsigned MAX_INSTANCE_BUFFER_SIZE = 10000;

// World/Tilemap related
inline constexpr int TILE_PIXEL_SCALE = 16;
inline constexpr int TILEMAP_SIZE = 20;
inline constexpr int CHUNK_SIZE = 32;
inline constexpr int CHUNK_HASH_SIZE = 4096;
