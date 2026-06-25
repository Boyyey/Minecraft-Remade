#ifndef WORLD_H
#define WORLD_H

#include "types/types.h"
#include "blocks/blocks.h"
#include "chunk/chunk.h"

#define WORLD_SIZE 64
#define WORLD_HEIGHT 64

typedef struct {
    int x, y, z;
} BlockPos;

typedef struct {
    int* blocks;
    int width;
    int height;
    int depth;
    int* redstonePower;
    int* redstoneUpdates;
    ChunkManager chunkManager;
} World;

void initWorld(World* world);
void cleanupWorld(World* world);
int getBlock(World* world, int x, int y, int z);
void setBlock(World* world, int x, int y, int z, int blockID);
int getRedstonePower(World* world, int x, int y, int z);
void setRedstonePower(World* world, int x, int y, int z, int power);
int isBlockInWorld(int x, int y, int z);
Vec3 getRaycastTarget(World* world, Vec3 origin, Vec3 direction, float maxDist);
Vec3 getRaycastPlacePosition(World* world, Vec3 origin, Vec3 direction, float maxDist);
void generateTerrain(World* world);
float noise3D(float x, float y, float z, int seed);

#endif
