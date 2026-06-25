#include "save/save.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* getSavePath(const char* worldName) {
    static char path[256];
    snprintf(path, sizeof(path), "saves/%s.dat", worldName);
    return path;
}

int worldExists(const char* filename) {
    char* path = getSavePath(filename);
    FILE* file = fopen(path, "rb");
    if (file) {
        fclose(file);
        return 1;
    }
    return 0;
}

int saveWorld(const char* filename, World* world, Player* player) {
    char* path = getSavePath(filename);
    FILE* file = fopen(path, "wb");
    if (!file) return 0;
    
    // Write world dimensions
    fwrite(&world->width, sizeof(int), 1, file);
    fwrite(&world->height, sizeof(int), 1, file);
    fwrite(&world->depth, sizeof(int), 1, file);
    
    // Write blocks
    int totalBlocks = world->width * world->height * world->depth;
    fwrite(world->blocks, sizeof(int), totalBlocks, file);
    
    // Write redstone power
    fwrite(world->redstonePower, sizeof(int), totalBlocks, file);
    
    // Write player position
    fwrite(&player->pos, sizeof(Vec3), 1, file);
    fwrite(&player->yaw, sizeof(float), 1, file);
    fwrite(&player->pitch, sizeof(float), 1, file);
    
    fclose(file);
    return 1;
}

int loadWorld(const char* filename, World* world, Player* player) {
    char* path = getSavePath(filename);
    FILE* file = fopen(path, "rb");
    if (!file) return 0;
    
    // Read world dimensions
    fread(&world->width, sizeof(int), 1, file);
    fread(&world->height, sizeof(int), 1, file);
    fread(&world->depth, sizeof(int), 1, file);
    
    // Allocate memory
    int totalBlocks = world->width * world->height * world->depth;
    world->blocks = (int*)calloc(totalBlocks, sizeof(int));
    world->redstonePower = (int*)calloc(totalBlocks, sizeof(int));
    world->redstoneUpdates = (int*)calloc(totalBlocks, sizeof(int));
    
    if (!world->blocks || !world->redstonePower || !world->redstoneUpdates) {
        fclose(file);
        return 0;
    }
    
    // Read blocks
    fread(world->blocks, sizeof(int), totalBlocks, file);
    
    // Read redstone power
    fread(world->redstonePower, sizeof(int), totalBlocks, file);
    
    // Read player position
    fread(&player->pos, sizeof(Vec3), 1, file);
    fread(&player->yaw, sizeof(float), 1, file);
    fread(&player->pitch, sizeof(float), 1, file);
    
    fclose(file);
    return 1;
}
