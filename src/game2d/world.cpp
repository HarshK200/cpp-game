// utils
#include "src/pch.h"
#include "src/utils/log.h"
#include "src/utils/enums.h"
#include "src/utils/game_math.h"
#include "src/utils/constants.h"
#include "src/utils/arena_allocator.h"

// thirdparty
#ifndef FNL_IMPL
#define FNL_IMPL
#include "third_party/fast_noise_lite.h"
#endif


struct Tile
{
    TileType TileType;
};
struct Chunk
{
    Vec2i GridCoords;
    Tile Tiles[CHUNK_SIZE * CHUNK_SIZE];
    Chunk* NextInHash;
};


struct World
{
    Chunk* ChunkHash[CHUNK_HASH_SIZE];
    fnl_state Noise;
};
void WorldGenerate(AppMemory* memory, World* world)
{
}
// TODO(harsh): implement these
void WorldSave() {}
void WorldLoad() {}


// Returns the tile at provided world position*in pixels*
Tile* GetTileInWorld(World* world, Vec2i tile_world_pos)
{
    Vec2i chunk_coords = {
        tile_world_pos.x / CHUNK_SIZE,
        tile_world_pos.y / CHUNK_SIZE};
    uint32_t chunk_hash = HashVec(chunk_coords, CHUNK_HASH_SIZE);
    Chunk* chunk = world->ChunkHash[chunk_hash];

    Vec2i tiles_spanned_from_origin = {chunk_coords.x * CHUNK_SIZE, chunk_coords.y * CHUNK_SIZE};
    Vec2i tile_world_coords = {
        tile_world_pos.x / TILE_PIXEL_SCALE,
        tile_world_pos.y / TILE_PIXEL_SCALE};
    // NOTE(harsh): local co-ordinates for this tile relative to the chunk it belongs in
    Vec2i tile_chunk_coords = AbsVec(tile_world_coords - tiles_spanned_from_origin);

    // NOTE(harsh): access the tile
    Tile* tile = &chunk->Tiles[(CHUNK_SIZE * tile_chunk_coords.y) + tile_chunk_coords.x];

    return tile;
}
Vec2i TileChunkToWorldPos(Chunk* chunk, int tile_idx)
{
    Vec2i tile_pos = {0, 0};

    return tile_pos;
}
