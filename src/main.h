#ifndef MAIN_H
#define MAIN_H

#include <math.h>
#include "types.h"
#include "player.h"
#include "inventory.h"
#include "world.h"
#include "chunk.h"
#include "menu.h"
#include "sky.h"
#include "command.h"
#include "render.h"
#include "redstone.h"
#include "collision.h"
#include "texture.h"
#include "lighting.h"
#include "frustum.h"

// Vector math
Vec3 addVec3(Vec3 a, Vec3 b);
Vec3 subVec3(Vec3 a, Vec3 b);
Vec3 scaleVec3(Vec3 v, float s);
Vec3 normalizeVec3(Vec3 v);
Vec3 crossVec3(Vec3 a, Vec3 b);
float dotVec3(Vec3 a, Vec3 b);
float toRadians(float degrees);

#endif
