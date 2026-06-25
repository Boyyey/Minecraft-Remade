#include "player.h"
#include "world/world.h"

void initPlayer(Player* player) {
    player->pos = (Vec3){WORLD_SIZE / 2.0f, 30.0f, WORLD_SIZE / 2.0f};
    player->front = (Vec3){0, 0, -1};
    player->right = (Vec3){1, 0, 0};
    player->up = (Vec3){0, 1, 0};
    player->yaw = -90.0f;
    player->pitch = 0.0f;
}
