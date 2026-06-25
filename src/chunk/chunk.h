#ifndef CHUNK_H
#define CHUNK_H

#include "types/types.h"
#include "frustum/frustum.h"

#define CHUNK_SIZE 16
#define WORLD_CHUNKS 4

typedef struct {
    int blocks[CHUNK_SIZE][CHUNK_SIZE][CHUNK_SIZE];
    int chunkX, chunkY, chunkZ;
    int modified;
    int meshGenerated;
} Chunk;

typedef struct {
    Chunk chunks[WORLD_CHUNKS][WORLD_CHUNKS][WORLD_CHUNKS];
} ChunkManager;

void initChunkManager(ChunkManager* manager);
void cleanupChunkManager(ChunkManager* manager);
Chunk* getChunk(ChunkManager* manager, int cx, int cy, int cz);
int getBlockFromChunk(ChunkManager* manager, int x, int y, int z);
void setBlockInChunk(ChunkManager* manager, int x, int y, int z, int blockID);
void generateChunkMesh(Chunk* chunk, ChunkManager* manager);
void renderChunkManager(ChunkManager* manager, Vec3 playerPos, int renderDistance, Frustum* frustum);
void updateChunks(ChunkManager* manager, Vec3 playerPos);

#endif
