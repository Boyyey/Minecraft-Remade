#include "command/command.h"
#include "blocks/blocks.h"
#include <GLFW/glfw3.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

static int commandBarOpen = 0;
static char commandBuffer[MAX_COMMAND_LENGTH];
static int commandBufferPos = 0;

void openCommandBar() {
    commandBarOpen = 1;
    commandBuffer[0] = '\0';
    commandBufferPos = 0;
}

void closeCommandBar() {
    commandBarOpen = 0;
    commandBuffer[0] = '\0';
    commandBufferPos = 0;
}

int isCommandBarOpen() {
    return commandBarOpen;
}

void handleCommandInput(int key, unsigned int codepoint) {
    if (!commandBarOpen) return;
    
    if (key == GLFW_KEY_ENTER) {
        if (commandBufferPos > 0) {
            Command cmd;
            parseCommand(commandBuffer, &cmd);
            // Execute command (would need access to world/player)
            commandBuffer[0] = '\0';
            commandBufferPos = 0;
        }
        closeCommandBar();
    } else if (key == GLFW_KEY_ESCAPE) {
        closeCommandBar();
    } else if (key == GLFW_KEY_BACKSPACE) {
        if (commandBufferPos > 0) {
            commandBufferPos--;
            commandBuffer[commandBufferPos] = '\0';
        }
    } else if (codepoint >= 32 && codepoint < 127 && commandBufferPos < MAX_COMMAND_LENGTH - 1) {
        commandBuffer[commandBufferPos++] = (char)codepoint;
        commandBuffer[commandBufferPos] = '\0';
    }
}

void parseCommand(const char* input, Command* cmd) {
    strncpy(cmd->command, input, MAX_COMMAND_LENGTH);
    cmd->command[MAX_COMMAND_LENGTH - 1] = '\0';
    
    cmd->argCount = 0;
    char* token = strtok(cmd->command, " ");
    
    while (token != NULL && cmd->argCount < MAX_ARGS) {
        cmd->args[cmd->argCount++] = token;
        token = strtok(NULL, " ");
    }
}

int executeCommand(Command* cmd, World* world, Player* player) {
    if (cmd->argCount == 0) return 0;
    
    const char* baseCmd = cmd->args[0];
    
    if (strcmp(baseCmd, "/gamemode") == 0) {
        // Toggle creative/survival
        return 1;
    } else if (strcmp(baseCmd, "/tp") == 0) {
        // Teleport
        if (cmd->argCount >= 4) {
            player->pos.x = atof(cmd->args[1]);
            player->pos.y = atof(cmd->args[2]);
            player->pos.z = atof(cmd->args[3]);
            return 1;
        }
    } else if (strcmp(baseCmd, "/give") == 0) {
        // Give item
        return 1;
    } else if (strcmp(baseCmd, "/time") == 0) {
        // Set time
        if (cmd->argCount >= 2) {
            // Set time
            return 1;
        }
    } else if (strcmp(baseCmd, "/setblock") == 0) {
        // Set block
        if (cmd->argCount >= 5) {
            int x = atoi(cmd->args[1]);
            int y = atoi(cmd->args[2]);
            int z = atoi(cmd->args[3]);
            int blockID = atoi(cmd->args[4]);
            setBlock(world, x, y, z, blockID);
            return 1;
        }
    } else if (strcmp(baseCmd, "/help") == 0) {
        // Show help
        return 1;
    }
    
    return 0;
}
