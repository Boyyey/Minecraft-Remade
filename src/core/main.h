#ifndef MAIN_H
#define MAIN_H

#include <math.h>
#include "types/types.h"
#include "player/player.h"
#include "inventory/inventory.h"
#include "world/world.h"
#include "chunk/chunk.h"
#include "menu/menu.h"
#include "sky/sky.h"
#include "command/command.h"
#include "render/render.h"
#include "redstone/redstone.h"
#include "collision/collision.h"
#include "texture/texture.h"
#include "lighting/lighting.h"
#include "frustum/frustum.h"

// Vector math
Vec3 addVec3(Vec3 a, Vec3 b);
Vec3 subVec3(Vec3 a, Vec3 b);
Vec3 scaleVec3(Vec3 v, float s);
Vec3 normalizeVec3(Vec3 v);
Vec3 crossVec3(Vec3 a, Vec3 b);
float dotVec3(Vec3 a, Vec3 b);
float toRadians(float degrees);

#endif
