#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/gl.h>

#define MAX_TEXTURES 64

typedef struct {
    GLuint id;
    char name[64];
} Texture;

void initTextures();
GLuint loadTexture(const char* filename);
GLuint getBlockTexture(int blockID);
void bindTexture(GLuint textureID);

#endif
