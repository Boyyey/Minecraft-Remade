#include "world.h"
#include "core/main.h"
#include "math/math.h"
#include <math.h>
#include <stdio.h>

void initWorld(World* world) {
    world->width = WORLD_SIZE;
    world->height = WORLD_HEIGHT;
    world->depth = WORLD_SIZE;
    
    int totalBlocks = world->width * world->height * world->depth;
    world->blocks = (int*)calloc(totalBlocks, sizeof(int));
    world->redstonePower = (int*)calloc(totalBlocks, sizeof(int));
    world->redstoneUpdates = (int*)calloc(totalBlocks, sizeof(int));
}

void cleanupWorld(World* world) {
    if (world->blocks) free(world->blocks);
    if (world->redstonePower) free(world->redstonePower);
    if (world->redstoneUpdates) free(world->redstoneUpdates);
    cleanupChunkManager(&world->chunkManager);
}

int getIndex(World* world, int x, int y, int z) {
    return x + y * world->width + z * world->width * world->height;
}

int isBlockInWorld(int x, int y, int z) {
    return x >= 0 && x < WORLD_SIZE && y >= 0 && y < WORLD_HEIGHT && z >= 0 && z < WORLD_SIZE;
}

int getBlock(World* world, int x, int y, int z) {
    if (!isBlockInWorld(x, y, z)) return BLOCK_BEDROCK;
    return world->blocks[getIndex(world, x, y, z)];
}

void setBlock(World* world, int x, int y, int z, int blockID) {
    if (!isBlockInWorld(x, y, z)) return;
    world->blocks[getIndex(world, x, y, z)] = blockID;
    setBlockInChunk(&world->chunkManager, x, y, z, blockID);
}
int getRedstonePower(World* world, int x, int y, int z) {
    if (!isBlockInWorld(x, y, z)) return 0;
    return world->redstonePower[getIndex(world, x, y, z)];
}

void setRedstonePower(World* world, int x, int y, int z, int power) {
    if (!isBlockInWorld(x, y, z)) return;
    if (power < 0) power = 0;
    if (power > 15) power = 15;
    world->redstonePower[getIndex(world, x, y, z)] = power;
}

// Simple noise function for terrain generation
float noise2D(int x, int z, int seed) {
    int n = x + z * 57 + seed * 131;
    n = (n << 13) ^ n;
    return (1.0f - ((n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff) / 1073741824.0f);
}

float smoothNoise(int x, int z, int seed) {
    float corners = (noise2D(x-1, z-1, seed) + noise2D(x+1, z-1, seed) + 
                     noise2D(x-1, z+1, seed) + noise2D(x+1, z+1, seed)) / 16.0f;
    float sides = (noise2D(x-1, z, seed) + noise2D(x+1, z, seed) + 
                  noise2D(x, z-1, seed) + noise2D(x, z+1, seed)) / 8.0f;
    float center = noise2D(x, z, seed) / 4.0f;
    return corners + sides + center;
}

float interpolatedNoise(float x, float z, int seed) {
    int intX = (int)x;
    int intZ = (int)z;
    float fracX = x - intX;
    float fracZ = z - intZ;
    
    float v1 = smoothNoise(intX, intZ, seed);
    float v2 = smoothNoise(intX + 1, intZ, seed);
    float v3 = smoothNoise(intX, intZ + 1, seed);
    float v4 = smoothNoise(intX + 1, intZ + 1, seed);
    
    float i1 = v1 * (1 - fracX) + v2 * fracX;
    float i2 = v3 * (1 - fracX) + v4 * fracX;
    
    return i1 * (1 - fracZ) + i2 * fracZ;
}

float perlin(float x, float z, int seed, int octaves, float persistence) {
    float total = 0;
    float frequency = 1;
    float amplitude = 1;
    float maxValue = 0;
    
    for (int i = 0; i < octaves; i++) {
        total += interpolatedNoise(x * frequency, z * frequency, seed) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= 2;
    }
    
    return total / maxValue;
}

float noise3D(float x, float y, float z, int seed) {
    // Simple 3D noise using 2D noise with y as seed offset
    return (noise2D(x, z, seed + (int)y * 100) + 
            noise2D(x + y, z + y, seed + (int)y * 200)) / 2.0f;
}

void generateTerrain(World* world) {
    int seed = 12345;
    
    for (int x = 0; x < world->width; x++) {
        for (int z = 0; z < world->depth; z++) {
            // Generate height using multi-octave Perlin noise for more varied terrain
            float baseHeight = perlin(x * 0.02f, z * 0.02f, seed, 4, 0.5f);
            float detailHeight = perlin(x * 0.1f, z * 0.1f, seed + 1000, 2, 0.25f);
            float mountainNoise = perlin(x * 0.03f, z * 0.03f, seed + 2000, 3, 0.4f);
            
            // Combine noise layers
            float heightValue = baseHeight * 0.6f + detailHeight * 0.3f + mountainNoise * 0.1f;
            
            // Create mountains in some areas
            if (mountainNoise > 0.6f) {
                heightValue += (mountainNoise - 0.6f) * 30.0f;
            }
            
            int height = (int)(heightValue * 25 + 25);
            if (height < 10) height = 10;
            if (height > world->height - 5) height = world->height - 5;
            
            // Biome determination based on temperature and humidity
            float temperature = perlin(x * 0.01f, z * 0.01f, seed + 3000, 2, 0.5f);
            float humidity = perlin(x * 0.01f, z * 0.01f, seed + 4000, 2, 0.5f);
            
            for (int y = 0; y < world->height; y++) {
                int blockID;
                if (y == 0) {
                    blockID = BLOCK_BEDROCK;
                } else if (y < height - 4) {
                    blockID = BLOCK_STONE;
                    
                    // Add caves using 3D noise
                    float caveNoise = noise3D(x * 0.05f, y * 0.05f, z * 0.05f, seed + 5000);
                    if (caveNoise > 0.6f && y > 5 && y < height - 5) {
                        blockID = BLOCK_AIR;
                    }
                    
                    // Add ores with better distribution
                    if (blockID == BLOCK_STONE) {
                        float oreNoise = noise2D(x, y + z, seed + 100);
                        if (y < 16 && oreNoise > 0.85f) {
                            blockID = BLOCK_DIAMOND_ORE;
                        } else if (y < 32 && oreNoise > 0.75f) {
                            blockID = BLOCK_GOLD_ORE;
                        } else if (y < 48 && oreNoise > 0.65f) {
                            blockID = BLOCK_IRON_ORE;
                        } else if (y < 64 && oreNoise > 0.55f) {
                            blockID = BLOCK_COAL_ORE;
                        } else if (oreNoise > 0.45f) {
                            blockID = BLOCK_REDSTONE_ORE;
                        }
                    }
                } else if (y < height) {
                    // Surface block based on biome
                    if (humidity < -0.3f) {
                        blockID = BLOCK_SAND; // Desert
                    } else if (temperature < -0.3f && humidity > 0.3f) {
                        blockID = BLOCK_SNOW_BLOCK; // Snow biome
                    } else {
                        blockID = BLOCK_DIRT;
                    }
                } else if (y == height) {
                    // Top block based on biome
                    if (humidity < -0.3f) {
                        blockID = BLOCK_SAND;
                    } else if (temperature < -0.3f && humidity > 0.3f) {
                        blockID = BLOCK_SNOW_BLOCK;
                    } else if (height < 12) {
                        blockID = BLOCK_SAND; // Beach
                    } else {
                        blockID = BLOCK_GRASS;
                    }
                } else {
                    blockID = BLOCK_AIR;
                }
                
                world->blocks[getIndex(world, x, y, z)] = blockID;
                setBlockInChunk(&world->chunkManager, x, y, z, blockID);
            }
        }
    }
    
    // Add more trees based on biome
    for (int i = 0; i < 100; i++) {
        int tx = rand() % (world->width - 4) + 2;
        int tz = rand() % (world->depth - 4) + 2;
        
        // Find ground level
        int groundY = 0;
        for (int y = world->height - 1; y >= 0; y--) {
            if (world->blocks[getIndex(world, tx, y, tz)] != BLOCK_AIR) {
                groundY = y;
                break;
            }
        }
        
        // Check if suitable for tree (grass block and not in desert)
        if (groundY > 0 && world->blocks[getIndex(world, tx, groundY, tz)] == BLOCK_GRASS) {
            float humidity = perlin(tx * 0.01f, tz * 0.01f, seed + 4000, 2, 0.5f);
            if (humidity > -0.2f) {
                // Generate tree
                int treeHeight = 4 + rand() % 3;
                for (int ty = 1; ty <= treeHeight; ty++) {
                    if (groundY + ty < world->height) {
                        world->blocks[getIndex(world, tx, groundY + ty, tz)] = BLOCK_PLANKS_OAK;
                        setBlockInChunk(&world->chunkManager, tx, groundY + ty, tz, BLOCK_PLANKS_OAK);
                    }
                }
                
                // Leaves
                for (int lx = -2; lx <= 2; lx++) {
                    for (int lz = -2; lz <= 2; lz++) {
                        for (int ly = treeHeight - 1; ly <= treeHeight + 2; ly++) {
                            if (abs(lx) + abs(lz) + abs(ly - treeHeight) < 4) {
                                int nx = tx + lx;
                                int ny = groundY + ly;
                                int nz = tz + lz;
                                if (nx >= 0 && nx < world->width && ny >= 0 && ny < world->height && nz >= 0 && nz < world->depth) {
                                    if (world->blocks[getIndex(world, nx, ny, nz)] == BLOCK_AIR) {
                                        world->blocks[getIndex(world, nx, ny, nz)] = BLOCK_SNOW_BLOCK; // Placeholder for leaves
                                        setBlockInChunk(&world->chunkManager, nx, ny, nz, BLOCK_SNOW_BLOCK);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    
    // Generate chunk meshes
    updateChunks(&world->chunkManager, (Vec3){WORLD_SIZE/2, 30, WORLD_SIZE/2});
}

Vec3 getRaycastTarget(World* world, Vec3 origin, Vec3 direction, float maxDist) {
    Vec3 current = origin;
    float step = 0.1f;
    
    for (float d = 0; d < maxDist; d += step) {
        int bx = (int)floorf(current.x);
        int by = (int)floorf(current.y);
        int bz = (int)floorf(current.z);
        
        if (isBlockInWorld(bx, by, bz) && getBlock(world, bx, by, bz) != BLOCK_AIR) {
            return (Vec3){bx, by, bz};
        }
        
        current = addVec3(current, scaleVec3(direction, step));
    }
    
    return (Vec3){-1, -1, -1};
}

Vec3 getRaycastPlacePosition(World* world, Vec3 origin, Vec3 direction, float maxDist) {
    Vec3 current = origin;
    Vec3 prev = current;
    float step = 0.1f;
    
    for (float d = 0; d < maxDist; d += step) {
        int bx = (int)floorf(current.x);
        int by = (int)floorf(current.y);
        int bz = (int)floorf(current.z);
        
        if (isBlockInWorld(bx, by, bz) && getBlock(world, bx, by, bz) != BLOCK_AIR) {
            return (Vec3){(int)floorf(prev.x), (int)floorf(prev.y), (int)floorf(prev.z)};
        }
        
        prev = current;
        current = addVec3(current, scaleVec3(direction, step));
    }
    
    return (Vec3){-1, -1, -1};
}
