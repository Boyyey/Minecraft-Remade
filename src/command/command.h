#ifndef COMMAND_H
#define COMMAND_H

#include "types/types.h"
#include "world/world.h"
#include "player/player.h"

#define MAX_COMMAND_LENGTH 256
#define MAX_ARGS 32

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    char* args[MAX_ARGS];
    int argCount;
} Command;

int executeCommand(Command* cmd, World* world, Player* player);
void parseCommand(const char* input, Command* cmd);
void openCommandBar();
void closeCommandBar();
int isCommandBarOpen();
void handleCommandInput(int key, unsigned int codepoint);

#endif
