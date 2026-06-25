#ifndef RENDER_H
#define RENDER_H

#include "core/main.h"
#include "world/world.h"

void renderWorld(World* world, Vec3 playerPos);
void renderBlock(World* world, int x, int y, int z, int blockID);
void renderSky(float timeOfDay);

#endif
