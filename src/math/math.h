#ifndef MATH_H
#define MATH_H

#include "types/types.h"

Vec3 addVec3(Vec3 a, Vec3 b);
Vec3 subVec3(Vec3 a, Vec3 b);
Vec3 scaleVec3(Vec3 v, float s);
float dotVec3(Vec3 a, Vec3 b);
Vec3 crossVec3(Vec3 a, Vec3 b);
float lengthVec3(Vec3 v);
Vec3 normalizeVec3(Vec3 v);

#endif
