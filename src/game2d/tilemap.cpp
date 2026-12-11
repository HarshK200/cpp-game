// utils
#include "src/utils/log.h"
#include "src/utils/enums.h"
#include "src/utils/game_math.h"
#include "src/utils/arena_allocator.h"

#include "src/game2d/world.cpp"
#include "src/game2d/sprite2d.cpp"
#include "src/renderer/render_data.h"


// TODO(harsh): implement tilemap which will have a spritesheet
struct Tilemap
{
    SpriteSheet2d spritesheet;
};

Tilemap* DataTilemapCreateAndInit(AppMemory* memory, World* world)
{
    Tilemap* tilemap = ArenaAlloc<Tilemap>(&memory->PermanentAllocator);
}
void DataTilemapQueueRender()
{
}


// void ChunkQueueRender(AppMemory* memory, TileChunk* chunk, RenderData* render_data)
// {
//     LOG_ASSERT(chunk, "Invalid chunk passed");
//
//     // push chunk render command
//     RenderCommand* render_command = ArenaAlloc<RenderCommand>(&memory->TempAllocator, sizeof(RenderCommand));
//     render_command->LayerId = LAYER_BACKGROUND;
//     render_command->MeshId = MESH_QUAD;
//     render_command->TextureId = TEXTURE_TILEMAP_ATLAS;
//     render_command->Instanced = true;
//     render_command->NoOfInstances = CHUNK_SIZE * CHUNK_SIZE;
//     render_command->Transforms = ArenaAlloc<Mat4>(&memory->TempAllocator, sizeof(Mat4) * CHUNK_SIZE * CHUNK_SIZE);
//     render_command->SpriteCoords = ArenaAlloc<Vec2i>(&memory->TempAllocator, sizeof(Vec2i) * CHUNK_SIZE * CHUNK_SIZE);
//     render_command->SpriteScale = ArenaAlloc<Vec2i>(&memory->TempAllocator, sizeof(Vec2i) * CHUNK_SIZE * CHUNK_SIZE);
//
//     Vec2 tile_scale = {TILE_PIXEL_SCALE, TILE_PIXEL_SCALE};
//     Vec2 tile_pos = {};
//     Vec2i tile_coords = {};
//     Sprite2d tile_sprite = {
//         {
//             MESH_QUAD,
//             TEXTURE_TILEMAP_ATLAS,
//         },                                    // sprite sheet
//         {0, 0},                               // texel coords
//         {TILE_PIXEL_SCALE, TILE_PIXEL_SCALE}, // scale
//     };
//
//
//     for (int tile_y = 0; tile_y < CHUNK_SIZE; tile_y++)
//     {
//         for (int tile_x = 0; tile_x < CHUNK_SIZE; tile_x++)
//         {
//             int tile_idx = (CHUNK_SIZE * tile_y) + tile_x;
//             Tile* tile = GetTileInChunk(chunk, {tile_x, tile_y});
//             tile_pos = GetTileAnchorPosition(chunk->GridCoords, {tile_x, tile_y});
//             render_command->Transforms[tile_idx] = ModelMat4(tile_pos, tile_scale);
//             tile_sprite.TexelCoords.x = 0;
//             tile_sprite.TexelCoords.y = TILE_PIXEL_SCALE * static_cast<int>(tile->TileType);
//             render_command->SpriteCoords[tile_idx] = {0, TILE_PIXEL_SCALE * static_cast<int>(tile->TileType)};
//             render_command->SpriteScale[tile_idx] = tile_sprite.Scale;
//         }
//     }
//
//     PushRenderCommand(render_data, render_command);
// }

// void TileMapQueueRender(
//     AppMemory* memory,
//     TileMap* tilemap,
//     Vec2 player_position,
//     RenderData* render_data)
// {
//     // only render the chunks in a 1 chunk radius around the player
//     Vec2i surround_chunk_coords[9] = {
//         {-1, 0},
//         {0, 0},
//         {1, 0},
//         {-1, -1},
//         {0, -1},
//         {1, -1},
//         {-1, 1},
//         {0, 1},
//         {1, 1},
//     };
//
//     Vec2i player_chunk_coords = WorldPosToChunkGridCoords(player_position);
//     for (int i = 0; i < 9; i++)
//     {
//         Vec2i chunk_coords = player_chunk_coords + surround_chunk_coords[i];
//         TileChunk* chunk = GetChunkInTilemap(tilemap, chunk_coords);
//         // if chunk doesn't exist continue to next
//         if (!chunk)
//             continue;
//
//         ChunkQueueRender(memory, chunk, render_data);
//     }
// }
