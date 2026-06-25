#include "collision/collision.h"
#include "blocks/blocks.h"
#include <math.h>

AABB getBlockAABB(int x, int y, int z) {
    AABB box;
    box.min = (Vec3){x, y, z};
    box.max = (Vec3){x + 1, y + 1, z + 1};
    return box;
}

int intersectAABB(AABB a, AABB b) {
    return (a.min.x <= b.max.x && a.max.x >= b.min.x) &&
           (a.min.y <= b.max.y && a.max.y >= b.min.y) &&
           (a.min.z <= b.max.z && a.max.z >= b.min.z);
}

int checkCollision(World* world, Vec3 pos, float width, float height) {
    AABB playerBox;
    playerBox.min = (Vec3){pos.x - width/2, pos.y, pos.z - width/2};
    playerBox.max = (Vec3){pos.x + width/2, pos.y + height, pos.z + width/2};
    
    // Check surrounding blocks
    int minX = (int)floorf(playerBox.min.x) - 1;
    int maxX = (int)floorf(playerBox.max.x) + 1;
    int minY = (int)floorf(playerBox.min.y) - 1;
    int maxY = (int)floorf(playerBox.max.y) + 1;
    int minZ = (int)floorf(playerBox.min.z) - 1;
    int maxZ = (int)floorf(playerBox.max.z) + 1;
    
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            for (int z = minZ; z <= maxZ; z++) {
                int blockID = getBlock(world, x, y, z);
                if (blockID != BLOCK_AIR && isBlockSolid(blockID)) {
                    AABB blockBox = getBlockAABB(x, y, z);
                    if (intersectAABB(playerBox, blockBox)) {
                        return 1;
                    }
                }
            }
        }
    }
    
    return 0;
}

Vec3 resolveCollision(World* world, Vec3 pos, Vec3 velocity, float width, float height) {
    Vec3 newPos = pos;
    
    // Check X axis
    newPos.x += velocity.x;
    if (checkCollision(world, newPos, width, height)) {
        newPos.x = pos.x;
    }
    
    // Check Y axis
    newPos.y += velocity.y;
    if (checkCollision(world, newPos, width, height)) {
        newPos.y = pos.y;
    }
    
    // Check Z axis
    newPos.z += velocity.z;
    if (checkCollision(world, newPos, width, height)) {
        newPos.z = pos.z;
    }
    
    return newPos;
}

int isOnGround(World* world, Vec3 pos, float width, float height) {
    (void)height;
    Vec3 feetPos = pos;
    feetPos.y -= 0.1f;
    
    AABB playerBox;
    playerBox.min = (Vec3){feetPos.x - width/2, feetPos.y, feetPos.z - width/2};
    playerBox.max = (Vec3){feetPos.x + width/2, feetPos.y + 0.1f, feetPos.z + width/2};
    
    int minX = (int)floorf(playerBox.min.x);
    int maxX = (int)floorf(playerBox.max.x);
    int minY = (int)floorf(playerBox.min.y);
    int maxY = (int)floorf(playerBox.max.y);
    int minZ = (int)floorf(playerBox.min.z);
    int maxZ = (int)floorf(playerBox.max.z);
    
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            for (int z = minZ; z <= maxZ; z++) {
                int blockID = getBlock(world, x, y, z);
                if (blockID != BLOCK_AIR && isBlockSolid(blockID)) {
                    AABB blockBox = getBlockAABB(x, y, z);
                    if (intersectAABB(playerBox, blockBox)) {
                        return 1;
                    }
                }
            }
        }
    }
    
    return 0;
}
