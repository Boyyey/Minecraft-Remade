#ifndef SAVE_H
#define SAVE_H

#include "world/world.h"
#include "player/player.h"

int saveWorld(const char* filename, World* world, Player* player);
int loadWorld(const char* filename, World* world, Player* player);
int worldExists(const char* filename);
char* getSavePath(const char* worldName);

#endif
