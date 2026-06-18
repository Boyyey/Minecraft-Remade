#ifndef COLLISION_H
#define COLLISION_H

#include "main.h"
#include "world.h"

typedef struct {
    Vec3 min;
    Vec3 max;
} AABB;

int checkCollision(World* world, Vec3 pos, float width, float height);
AABB getBlockAABB(int x, int y, int z);
int intersectAABB(AABB a, AABB b);
Vec3 resolveCollision(World* world, Vec3 pos, Vec3 velocity, float width, float height);
int isOnGround(World* world, Vec3 pos, float width, float height);

#endif
