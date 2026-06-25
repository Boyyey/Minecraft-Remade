#include "chunk/chunk.h"
#include "blocks/blocks.h"
#include "world/world.h"
#include "frustum/frustum.h"
#include <GL/gl.h>
#include <stdlib.h>
#include <string.h>

void initChunkManager(ChunkManager* manager) {
    memset(manager, 0, sizeof(ChunkManager));
    
    for (int cx = 0; cx < WORLD_CHUNKS; cx++) {
        for (int cy = 0; cy < WORLD_CHUNKS; cy++) {
            for (int cz = 0; cz < WORLD_CHUNKS; cz++) {
                Chunk* chunk = &manager->chunks[cx][cy][cz];
                chunk->chunkX = cx;
                chunk->chunkY = cy;
                chunk->chunkZ = cz;
                chunk->modified = 0;
                chunk->meshGenerated = 0;
                
                // Initialize blocks to air
                memset(chunk->blocks, BLOCK_AIR, sizeof(chunk->blocks));
            }
        }
    }
}

void cleanupChunkManager(ChunkManager* manager) {
    // No cleanup needed for legacy OpenGL
    (void)manager;
}

Chunk* getChunk(ChunkManager* manager, int cx, int cy, int cz) {
    if (cx < 0 || cx >= WORLD_CHUNKS || cy < 0 || cy >= WORLD_CHUNKS || cz < 0 || cz >= WORLD_CHUNKS) {
        return NULL;
    }
    return &manager->chunks[cx][cy][cz];
}

int getBlockFromChunk(ChunkManager* manager, int x, int y, int z) {
    int cx = x / CHUNK_SIZE;
    int cy = y / CHUNK_SIZE;
    int cz = z / CHUNK_SIZE;
    
    Chunk* chunk = getChunk(manager, cx, cy, cz);
    if (!chunk) return BLOCK_AIR;
    
    int lx = x % CHUNK_SIZE;
    int ly = y % CHUNK_SIZE;
    int lz = z % CHUNK_SIZE;
    
    if (lx < 0) lx += CHUNK_SIZE;
    if (ly < 0) ly += CHUNK_SIZE;
    if (lz < 0) lz += CHUNK_SIZE;
    
    return chunk->blocks[lx][ly][lz];
}

void setBlockInChunk(ChunkManager* manager, int x, int y, int z, int blockID) {
    int cx = x / CHUNK_SIZE;
    int cy = y / CHUNK_SIZE;
    int cz = z / CHUNK_SIZE;
    
    Chunk* chunk = getChunk(manager, cx, cy, cz);
    if (!chunk) return;
    
    int lx = x % CHUNK_SIZE;
    int ly = y % CHUNK_SIZE;
    int lz = z % CHUNK_SIZE;
    
    if (lx < 0) lx += CHUNK_SIZE;
    if (ly < 0) ly += CHUNK_SIZE;
    if (lz < 0) lz += CHUNK_SIZE;
    
    chunk->blocks[lx][ly][lz] = blockID;
    chunk->modified = 1;
    chunk->meshGenerated = 0;
}

void generateChunkMesh(Chunk* chunk, ChunkManager* manager) {
    // Simplified mesh generation for legacy OpenGL
    chunk->meshGenerated = 1;
    (void)manager;
    (void)chunk;
}

void renderChunkManager(ChunkManager* manager, Vec3 playerPos, int renderDistance, Frustum* frustum) {
    int playerCX = (int)playerPos.x / CHUNK_SIZE;
    int playerCY = (int)playerPos.y / CHUNK_SIZE;
    int playerCZ = (int)playerPos.z / CHUNK_SIZE;
    
    for (int cx = 0; cx < WORLD_CHUNKS; cx++) {
        for (int cy = 0; cy < WORLD_CHUNKS; cy++) {
            for (int cz = 0; cz < WORLD_CHUNKS; cz++) {
                // Distance check
                int dist = abs(cx - playerCX) + abs(cy - playerCY) + abs(cz - playerCZ);
                if (dist > renderDistance) continue;
                
                // Frustum culling
                float chunkX = cx * CHUNK_SIZE + CHUNK_SIZE / 2.0f;
                float chunkY = cy * CHUNK_SIZE + CHUNK_SIZE / 2.0f;
                float chunkZ = cz * CHUNK_SIZE + CHUNK_SIZE / 2.0f;
                if (!isBoxInFrustum(frustum, chunkX, chunkY, chunkZ, CHUNK_SIZE)) continue;
                
                Chunk* chunk = &manager->chunks[cx][cy][cz];
                
                if (!chunk->meshGenerated) {
                    generateChunkMesh(chunk, manager);
                }
                
                // Render blocks in chunk using legacy OpenGL
                for (int x = 0; x < CHUNK_SIZE; x++) {
                    for (int y = 0; y < CHUNK_SIZE; y++) {
                        for (int z = 0; z < CHUNK_SIZE; z++) {
                            int worldX = chunk->chunkX * CHUNK_SIZE + x;
                            int worldY = chunk->chunkY * CHUNK_SIZE + y;
                            int worldZ = chunk->chunkZ * CHUNK_SIZE + z;
                            int blockID = getBlockFromChunk(manager, worldX, worldY, worldZ);
                            if (blockID != BLOCK_AIR) {
                                // Simple block rendering
                                glColor3f(0.5f, 0.5f, 0.5f);
                                glBegin(GL_QUADS);
                                glVertex3f(worldX, worldY, worldZ);
                                glVertex3f(worldX + 1, worldY, worldZ);
                                glVertex3f(worldX + 1, worldY + 1, worldZ);
                                glVertex3f(worldX, worldY + 1, worldZ);
                                glEnd();
                            }
                        }
                    }
                }
            }
        }
    }
    (void)frustum;
}

void updateChunks(ChunkManager* manager, Vec3 playerPos) {
    (void)playerPos;
    for (int cx = 0; cx < WORLD_CHUNKS; cx++) {
        for (int cy = 0; cy < WORLD_CHUNKS; cy++) {
            for (int cz = 0; cz < WORLD_CHUNKS; cz++) {
                Chunk* chunk = &manager->chunks[cx][cy][cz];
                if (chunk->modified) {
                    generateChunkMesh(chunk, manager);
                    chunk->modified = 0;
                }
            }
        }
    }
}
