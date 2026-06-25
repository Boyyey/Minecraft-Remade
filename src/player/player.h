#ifndef PLAYER_H
#define PLAYER_H

#include "types/types.h"

typedef struct {
    Vec3 pos;
    Vec3 front;
    Vec3 right;
    Vec3 up;
    float yaw;
    float pitch;
} Player;

void initPlayer(Player* player);

#endif
