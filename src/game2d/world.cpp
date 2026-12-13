#pragma once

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
    fnl_state Noise; // the world seed is on the noise
};

// =================================================================================
//                          TILE, CHUNK GETTER & SETTER
// =================================================================================
Chunk* GetChunkByChunkCoords(World* world, Vec2i chunk_coords)
{
    Chunk* chunk = world->ChunkHash[HashVec(chunk_coords, CHUNK_HASH_SIZE)];
    while (chunk && chunk->GridCoords != chunk_coords)
        chunk = chunk->NextInHash;
    return chunk;
}

// Returns the tile at provided tile's world co-ordinates
Tile* GetTileByTileWorldCoords(World* world, Vec2i tile_world_coords)
{
    Vec2i chunk_coords = {
        (int)floor((float)tile_world_coords.x / CHUNK_SIZE),
        (int)floor((float)tile_world_coords.y / CHUNK_SIZE)};
    Chunk* chunk = GetChunkByChunkCoords(world, chunk_coords);
    LOG_ASSERT(chunk, "Unable to find the chunk with coords: {%d, %d}", chunk_coords.x, chunk_coords.y);

    Vec2i tiles_spanned_from_origin = {chunk_coords.x * CHUNK_SIZE, chunk_coords.y * CHUNK_SIZE};
    // local co-ordinates of this tile relative to the chunk it belongs in
    Vec2i tile_chunk_coords = tile_world_coords - tiles_spanned_from_origin;
    Tile* tile = &chunk->Tiles[(CHUNK_SIZE * tile_chunk_coords.y) + tile_chunk_coords.x];
    return tile;
}

// Returns the tile in a chunk at the its provided chunk co-ordinates
Tile* GetTileByTileChunkCoords(Chunk* chunk, Vec2i tile_chunk_coords)
{
    return &chunk->Tiles[(CHUNK_SIZE * tile_chunk_coords.y) + tile_chunk_coords.x];
}

// =================================================================================
//                      COORDINATE CONVERSION HELPERS
// =================================================================================
/*
    Takes tile_chunk_coordinates and pointer to the chunk the tile belongs to
    Returns the tile world coordinates
*/
Vec2i TileChunkToWorld_Coords(Vec2i chunk_grid_coords, Vec2i tile_chunk_coords)
{
    Vec2i tiles_spanned_from_origin = {
        chunk_grid_coords.x * CHUNK_SIZE,
        chunk_grid_coords.y * CHUNK_SIZE};
    return tiles_spanned_from_origin + tile_chunk_coords;
}
Vec2i WorldPosToChunkCoords(Vec2 world_pos)
{
    float chunk_pixel_scale = (float)(TILE_PIXEL_SCALE * CHUNK_SIZE);
    return {
        (int)floor(world_pos.x / chunk_pixel_scale),
        (int)floor(world_pos.y / chunk_pixel_scale),
    };
}


// =================================================================================
//                              WORLD GENERATION
// =================================================================================
void WorldGenerate(AppMemory* memory, World* world, int seed)
{
    // TODO(harsh): tweak these world generation parameters to have houses connected world gen
    world->Noise = fnlCreateState();
    world->Noise.seed = seed;
    world->Noise.noise_type = FNL_NOISE_PERLIN;
    world->Noise.frequency = 0.01f;
    world->Noise.fractal_type = FNL_FRACTAL_FBM; // how to combine octaves
    world->Noise.octaves = 3;
    world->Noise.lacunarity = 2.0f; // x-axis knob
    world->Noise.gain = 1.0f;       // aka persistance y-axis knob

    for (int chunk_y = -(WORLD_SIZE / 2); chunk_y < (WORLD_SIZE / 2); chunk_y++)
    {
        for (int chunk_x = -(WORLD_SIZE / 2); chunk_x < (WORLD_SIZE / 2); chunk_x++)
        {
            // creating a chunk
            Chunk* chunk = ArenaAlloc<Chunk>(&memory->PermanentAllocator);
            if (!chunk)
            {
                LOG_ASSERT(chunk, "Chunk creation failed");
                continue;
            }
            chunk->GridCoords = {chunk_x, chunk_y};

            // NOTE(harsh): generating chunk tiles
            for (int tile_y = 0; tile_y < CHUNK_SIZE; tile_y++)
            {
                for (int tile_x = 0; tile_x < CHUNK_SIZE; tile_x++)
                {
                    Tile* tile = GetTileByTileChunkCoords(chunk, {tile_x, tile_y});

                    // sample noise to select tile_type, sample value ranges from -1..1
                    Vec2i tile_world_coords = {
                        (CHUNK_SIZE * chunk_x) + tile_x,
                        (CHUNK_SIZE * chunk_y) + tile_y,
                    };
                    float noise_sample = fnlGetNoise2D(
                        &world->Noise,
                        tile_world_coords.x,
                        tile_world_coords.y);
                    tile->TileType = TileType::TILE_DIRT;
                    if (noise_sample < 0.35)
                        tile->TileType = TileType::TILE_GRASS;
                    if (noise_sample < -0.25)
                        tile->TileType = TileType::TILE_SAND;
                    if (noise_sample < -0.30)
                        tile->TileType = TileType::TILE_WATER;
                }
            }


            // NOTE(harsh): set chunk in world ChunkHash array
            uint32_t hash = HashVec(chunk->GridCoords, CHUNK_HASH_SIZE);

            // if no chunk set in world at this hash, set this one
            if (world->ChunkHash[hash] == nullptr)
                world->ChunkHash[hash] = chunk;

            //  if there is a chunk at this hash, traverse it until the last node and set
            //  this chunk as its NextInHash, making this the last chunk node
            else
            {
                Chunk* chunk_to_set = world->ChunkHash[hash];
                while (chunk_to_set)
                {
                    if (chunk_to_set->NextInHash == nullptr)
                    {
                        chunk_to_set->NextInHash = chunk;
                        break;
                    }
                    chunk_to_set = chunk_to_set->NextInHash;
                }
            }
        }
    }
}

// TODO(harsh): implement these
void WorldSave() {}

void WorldLoad() {}
