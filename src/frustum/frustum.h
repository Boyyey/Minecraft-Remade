#ifndef FRUSTUM_H
#define FRUSTUM_H

#include "types/types.h"
#include <GL/gl.h>

typedef struct {
    Vec3 normal;
    float distance;
} Plane;

typedef struct {
    Plane planes[6];
} Frustum;

void extractFrustum(Frustum* frustum);
int isBoxInFrustum(Frustum* frustum, float x, float y, float z, float size);
int isPointInFrustum(Frustum* frustum, float x, float y, float z);

#endif
