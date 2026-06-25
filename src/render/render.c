#include "render/render.h"
#include "blocks/blocks.h"
#include "frustum/frustum.h"
#include <GL/gl.h>
#include <math.h>

#define RENDER_DISTANCE 32

void renderBlockFace(int x, int y, int z, int face, BlockColor color) {
    glColor3f(color.r, color.g, color.b);
    
    switch (face) {
        case 0: // Front
            glVertex3f(x, y, z + 1);
            glVertex3f(x + 1, y, z + 1);
            glVertex3f(x + 1, y + 1, z + 1);
            glVertex3f(x, y + 1, z + 1);
            break;
        case 1: // Back
            glVertex3f(x + 1, y, z);
            glVertex3f(x, y, z);
            glVertex3f(x, y + 1, z);
            glVertex3f(x + 1, y + 1, z);
            break;
        case 2: // Left
            glVertex3f(x, y, z);
            glVertex3f(x, y, z + 1);
            glVertex3f(x, y + 1, z + 1);
            glVertex3f(x, y + 1, z);
            break;
        case 3: // Right
            glVertex3f(x + 1, y, z + 1);
            glVertex3f(x + 1, y, z);
            glVertex3f(x + 1, y + 1, z);
            glVertex3f(x + 1, y + 1, z + 1);
            break;
        case 4: // Top
            glVertex3f(x, y + 1, z + 1);
            glVertex3f(x + 1, y + 1, z + 1);
            glVertex3f(x + 1, y + 1, z);
            glVertex3f(x, y + 1, z);
            break;
        case 5: // Bottom
            glVertex3f(x, y, z);
            glVertex3f(x + 1, y, z);
            glVertex3f(x + 1, y, z + 1);
            glVertex3f(x, y, z + 1);
            break;
    }
}

void renderBlock(World* world, int x, int y, int z, int blockID) {
    if (blockID == BLOCK_AIR) return;
    
    BlockColor color = getBlockColor(blockID);
    
    // Check which faces should be rendered (culling)
    int renderFront = isBlockTransparent(getBlock(world, x, y, z + 1));
    int renderBack = isBlockTransparent(getBlock(world, x, y, z - 1));
    int renderLeft = isBlockTransparent(getBlock(world, x - 1, y, z));
    int renderRight = isBlockTransparent(getBlock(world, x + 1, y, z));
    int renderTop = isBlockTransparent(getBlock(world, x, y + 1, z));
    int renderBottom = isBlockTransparent(getBlock(world, x, y - 1, z));
    
    glBegin(GL_QUADS);
    
    if (renderFront) renderBlockFace(x, y, z, 0, color);
    if (renderBack) renderBlockFace(x, y, z, 1, color);
    if (renderLeft) renderBlockFace(x, y, z, 2, color);
    if (renderRight) renderBlockFace(x, y, z, 3, color);
    if (renderTop) renderBlockFace(x, y, z, 4, color);
    if (renderBottom) renderBlockFace(x, y, z, 5, color);
    
    glEnd();
}

void renderWorld(World* world, Vec3 playerPos) {
    Frustum frustum;
    extractFrustum(&frustum);
    renderChunkManager(&world->chunkManager, playerPos, 4, &frustum);
}
