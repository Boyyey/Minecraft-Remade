#ifndef MENU_H
#define MENU_H

#include <GLFW/glfw3.h>

typedef enum {
    MENU_MAIN,
    MENU_SETTINGS,
    MENU_WORLD_CREATE,
    MENU_GAME
} MenuState;

typedef struct {
    float fov;
    int renderDistance;
    int vsync;
} Settings;

void initMenu();
void renderMainMenu();
void renderSettingsMenu();
void renderWorldCreateMenu();
void handleMenuInput(GLFWwindow* window, int key, int scancode, int action, int mods);
MenuState getCurrentMenuState();
void setMenuState(MenuState state);
Settings* getSettings();

#endif
