// utils
#include "src/utils/log.h"
#include "src/utils/enums.h"
#include "src/utils/game_math.h"
#include "src/utils/arena_allocator.h"

#include "src/game2d/world.cpp"
#include "src/game2d/sprite2d.cpp"
#include "src/renderer/render_data.h"


struct Tilemap
{
    SpriteSheet2d spritesheet;
};


// =================================================================================
//                                  DATA TILEMAP
// =================================================================================
Tilemap* DataTilemapCreateAndInit(AppMemory* memory, World* world)
{
    Tilemap* tilemap = ArenaAlloc<Tilemap>(&memory->PermanentAllocator);
    tilemap->spritesheet = {
        MESH_QUAD,
        TEXTURE_DEBUG_ATLAS,
    };

    return tilemap;
}
void DataTilemapQueueRender(AppMemory* memory, Tilemap* data_tilemap, World* world, Vec2 player_position, RenderData* render_data)
{
    // only render the chunks in a 1 chunk radius around the player
    Vec2i surround_chunk_coords[9] = {
        {0, 0},
        {-1, 0},
        {1, 0},
        {-1, -1},
        {0, -1},
        {1, -1},
        {-1, 1},
        {0, 1},
        {1, 1},
    };


    Vec2i player_chunk_coords = WorldPosToChunkCoords(player_position);
    for (int i = 0; i < 9; i++)
    {
        Vec2i chunk_coords = player_chunk_coords + surround_chunk_coords[i];
        Chunk* chunk = GetChunkByChunkCoords(world, chunk_coords);

        // NOTE(harsh): Chunk queue render
        RenderCommand* render_command = ArenaAlloc<RenderCommand>(&memory->TempAllocator);
        render_command->LayerId = LAYER_BACKGROUND;
        render_command->SortOrder = 0;
        render_command->MeshId = MESH_QUAD;
        render_command->TextureId = data_tilemap->spritesheet.TextureId;
        render_command->Instanced = true;
        render_command->NoOfInstances = CHUNK_SIZE * CHUNK_SIZE;
        render_command->Transforms = (Mat4*)ArenaAlloc(&memory->TempAllocator, sizeof(Mat4) * CHUNK_SIZE * CHUNK_SIZE);
        render_command->SpriteCoords = (Vec2i*)ArenaAlloc(&memory->TempAllocator, sizeof(Vec2i) * CHUNK_SIZE * CHUNK_SIZE);
        render_command->SpriteScale = (Vec2i*)ArenaAlloc(&memory->TempAllocator, sizeof(Vec2i) * CHUNK_SIZE * CHUNK_SIZE);

        for (int tile_y = 0; tile_y < CHUNK_SIZE; tile_y++)
        {
            for (int tile_x = 0; tile_x < CHUNK_SIZE; tile_x++)
            {
                int tile_idx = (CHUNK_SIZE * tile_y) + tile_x;

                // fetching the tile to render
                Tile* tile = GetTileByTileChunkCoords(chunk, {tile_x, tile_y});
                // this is the position where the tile will be drawn
                Vec2i tile_world_coords = TileChunkToWorld_Coords(chunk->GridCoords, {tile_x, tile_y});
                // offset the tile_pos by 0.5 * TILE_PIXEL_SCALE so its anchored at top-left
                Vec2 tile_pos = {
                    (float)((float)tile_world_coords.x + 0.5) * TILE_PIXEL_SCALE,
                    (float)((float)tile_world_coords.y + 0.5) * TILE_PIXEL_SCALE,
                };

                // setting this tile's instance data in the render_command
                render_command->Transforms[tile_idx] = ModelMat4(tile_pos, {TILE_PIXEL_SCALE, TILE_PIXEL_SCALE});
                render_command->SpriteCoords[tile_idx] = {TILE_PIXEL_SCALE * static_cast<int>(tile->TileType), 0};
                render_command->SpriteScale[tile_idx] = {TILE_PIXEL_SCALE, TILE_PIXEL_SCALE};
            }
        }

        // NOTE(harsh): This is for debug purposes only
        PushRenderCommand(render_data, render_command);
    }
}


// =================================================================================
//                                  DISPLAY TILEMAP
// =================================================================================

Tilemap* DisplayTilemapCreateAndInit(AppMemory* memory, World* world)
{
    Tilemap* tilemap = ArenaAlloc<Tilemap>(&memory->PermanentAllocator);
    tilemap->spritesheet = {
        MESH_QUAD,
        TEXTURE_TILEMAP_ATLAS,
    };
    return tilemap;
}

void DisplayTilemapQueueRender(AppMemory* memory, Tilemap* display_tilemap, World* world, Vec2 player_position, RenderData* render_data)
{
    // only render the chunks in a 1 chunk radius around the player
    Vec2i surround_chunk_coords[9] = {
        {0, 0},
        {-1, 0},
        {1, 0},
        {-1, -1},
        {0, -1},
        {1, -1},
        {-1, 1},
        {0, 1},
        {1, 1},
    };

    // this maps the bitmask of tiletype to a tile following the bitmask format of TL,TR,BL,BR
    Vec2i bitmask_tile_sprite_coords[16] = {
        /* 0000 -> 0 */ {0 * TILE_PIXEL_SCALE, 3 * TILE_PIXEL_SCALE},
        /* 0001 -> 1 */ {1 * TILE_PIXEL_SCALE, 3 * TILE_PIXEL_SCALE},
        /* 0010 -> 2 */ {0 * TILE_PIXEL_SCALE, 0 * TILE_PIXEL_SCALE},
        /* 0011 -> 3 */ {3 * TILE_PIXEL_SCALE, 0 * TILE_PIXEL_SCALE},
        /* 0100 -> 4 */ {0 * TILE_PIXEL_SCALE, 2 * TILE_PIXEL_SCALE},
        /* 0101 -> 5 */ {1 * TILE_PIXEL_SCALE, 0 * TILE_PIXEL_SCALE},
        /* 0110 -> 6 */ {2 * TILE_PIXEL_SCALE, 3 * TILE_PIXEL_SCALE},
        /* 0111 -> 7 */ {1 * TILE_PIXEL_SCALE, 1 * TILE_PIXEL_SCALE},
        /* 1000 -> 8 */ {3 * TILE_PIXEL_SCALE, 3 * TILE_PIXEL_SCALE},
        /* 1001 -> 9 */ {0 * TILE_PIXEL_SCALE, 1 * TILE_PIXEL_SCALE},
        /* 1010 -> 10*/ {3 * TILE_PIXEL_SCALE, 2 * TILE_PIXEL_SCALE},
        /* 1011 -> 11*/ {2 * TILE_PIXEL_SCALE, 0 * TILE_PIXEL_SCALE},
        /* 1100 -> 12*/ {1 * TILE_PIXEL_SCALE, 2 * TILE_PIXEL_SCALE},
        /* 1101 -> 13*/ {2 * TILE_PIXEL_SCALE, 2 * TILE_PIXEL_SCALE},
        /* 1110 -> 14*/ {3 * TILE_PIXEL_SCALE, 1 * TILE_PIXEL_SCALE},
        /* 1111 -> 15*/ {2 * TILE_PIXEL_SCALE, 1 * TILE_PIXEL_SCALE},
    };

    // display tile neighbours
    Vec2i tile_neighbours[4] = {
        /* TL */ {-1, -1},
        /* TR */ {0, -1},
        /* BL */ {-1, 0},
        /* BR */ {0, 0},
    };


    Vec2i player_chunk_coords = WorldPosToChunkCoords(player_position);
    for (int i = 0; i < 9; i++)
    {
        Vec2i chunk_coords = player_chunk_coords + surround_chunk_coords[i];
        Chunk* chunk = GetChunkByChunkCoords(world, chunk_coords);

        // NOTE(harsh): Chunk queue render
        RenderCommand* render_command = ArenaAlloc<RenderCommand>(&memory->TempAllocator);
        render_command->LayerId = LAYER_BACKGROUND;
        render_command->SortOrder = 0; // TODO(harsh): handle the sort order
        render_command->MeshId = MESH_QUAD;
        render_command->TextureId = display_tilemap->spritesheet.TextureId;
        render_command->Instanced = true;
        render_command->NoOfInstances = CHUNK_SIZE * CHUNK_SIZE;
        render_command->Transforms = (Mat4*)ArenaAlloc(&memory->TempAllocator, sizeof(Mat4) * CHUNK_SIZE * CHUNK_SIZE);
        render_command->SpriteCoords = (Vec2i*)ArenaAlloc(&memory->TempAllocator, sizeof(Vec2i) * CHUNK_SIZE * CHUNK_SIZE);
        render_command->SpriteScale = (Vec2i*)ArenaAlloc(&memory->TempAllocator, sizeof(Vec2i) * CHUNK_SIZE * CHUNK_SIZE);

        for (int tile_y = 0; tile_y < CHUNK_SIZE; tile_y++)
        {
            for (int tile_x = 0; tile_x < CHUNK_SIZE; tile_x++)
            {
                int tile_idx = (CHUNK_SIZE * tile_y) + tile_x;

                // this is the position where the tile will be drawn
                Vec2i tile_world_coords = TileChunkToWorld_Coords(chunk->GridCoords, {tile_x, tile_y});
                // tile is anchored at the centered
                Vec2 tile_pos = {
                    (float)tile_world_coords.x * TILE_PIXEL_SCALE,
                    (float)tile_world_coords.y * TILE_PIXEL_SCALE,
                };

                // NOTE(harsh): only for grass right now
                // looping through all four tile neighbours and making the bit mask
                int bitmask = 0;
                for (int i = 0; i < 4; i++)
                {
                    Tile* tile = GetTileByTileWorldCoords(world, tile_world_coords + tile_neighbours[i]);
                    bitmask = bitmask << 1;
                    if (tile->TileType == TileType::TILE_GRASS)
                        bitmask = bitmask | 1;
                }

                // setting this tile's instance data in the render_command
                render_command->Transforms[tile_idx] = ModelMat4(tile_pos, {TILE_PIXEL_SCALE, TILE_PIXEL_SCALE});
                render_command->SpriteCoords[tile_idx] = bitmask_tile_sprite_coords[bitmask];
                render_command->SpriteScale[tile_idx] = {TILE_PIXEL_SCALE, TILE_PIXEL_SCALE};
            }
        }

        PushRenderCommand(render_data, render_command);
    }
}
