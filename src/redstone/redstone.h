#ifndef REDSTONE_H
#define REDSTONE_H

#include "core/main.h"
#include "world/world.h"

typedef struct {
    int x, y, z;
    int power;
    float delay;
    int active;
} RedstoneUpdate;

typedef struct {
    RedstoneUpdate updates[10000];
    int updateCount;
    float accumulator;
} RedstoneSystem;

void initRedstoneSystem(World* world);
void updateRedstone(World* world, float deltaTime);
void updateRedstoneAround(World* world, int x, int y, int z);
int getStrongRedstonePower(World* world, int x, int y, int z, int direction);
int getWeakRedstonePower(World* world, int x, int y, int z, int direction);
void propagateRedstoneWire(World* world, int x, int y, int z);
void updateRedstoneTorch(World* world, int x, int y, int z);
void updateLever(World* world, int x, int y, int z);
void updateRepeater(World* world, int x, int y, int z);
void updateComparator(World* world, int x, int y, int z);
void updatePiston(World* world, int x, int y, int z, int sticky);
void updateObserver(World* world, int x, int y, int z);
void updateHopper(World* world, int x, int y, int z);
void updateDropper(World* world, int x, int y, int z);
void updateDispenser(World* world, int x, int y, int z);
void updateNoteBlock(World* world, int x, int y, int z);
int isPowerSource(World* world, int x, int y, int z);
int canConnectRedstone(World* world, int x, int y, int z, int direction);

#endif
