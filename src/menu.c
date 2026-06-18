#include "menu.h"
#include <GL/gl.h>
#include <stdio.h>
#include <string.h>

static MenuState currentMenu = MENU_MAIN;
static Settings settings = {70.0f, 4, 1};
static char worldName[64] = "New World";

void initMenu() {
    // Initialize menu resources
}

void renderMainMenu() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, 1280, 720, 0, -1, 1);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glDisable(GL_DEPTH_TEST);
    
    // Background
    glColor3f(0.1f, 0.1f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(1280, 0);
    glVertex2f(1280, 720);
    glVertex2f(0, 720);
    glEnd();
    
    // Title "Not Minecraft"
    glColor3f(1.0f, 1.0f, 1.0f);
    // In a real implementation, you'd render text here
    
    // Menu buttons (simplified - just colored rectangles)
    glColor3f(0.3f, 0.5f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(440, 250);
    glVertex2f(840, 250);
    glVertex2f(840, 300);
    glVertex2f(440, 300);
    glEnd();
    
    glColor3f(0.3f, 0.3f, 0.5f);
    glBegin(GL_QUADS);
    glVertex2f(440, 320);
    glVertex2f(840, 320);
    glVertex2f(840, 370);
    glVertex2f(440, 370);
    glEnd();
    
    glColor3f(0.5f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(440, 390);
    glVertex2f(840, 390);
    glVertex2f(840, 440);
    glVertex2f(440, 440);
    glEnd();
    
    glEnable(GL_DEPTH_TEST);
    
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void renderSettingsMenu() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, 1280, 720, 0, -1, 1);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glDisable(GL_DEPTH_TEST);
    
    // Background
    glColor3f(0.1f, 0.1f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(1280, 0);
    glVertex2f(1280, 720);
    glVertex2f(0, 720);
    glEnd();
    
    // Settings options
    glColor3f(0.4f, 0.4f, 0.4f);
    glBegin(GL_QUADS);
    glVertex2f(340, 200);
    glVertex2f(940, 200);
    glVertex2f(940, 250);
    glVertex2f(340, 250);
    glEnd();
    
    glBegin(GL_QUADS);
    glVertex2f(340, 270);
    glVertex2f(940, 270);
    glVertex2f(940, 320);
    glVertex2f(340, 320);
    glEnd();
    
    glBegin(GL_QUADS);
    glVertex2f(340, 340);
    glVertex2f(940, 340);
    glVertex2f(940, 390);
    glVertex2f(340, 390);
    glEnd();
    
    // Back button
    glColor3f(0.5f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(440, 500);
    glVertex2f(840, 500);
    glVertex2f(840, 550);
    glVertex2f(440, 550);
    glEnd();
    
    glEnable(GL_DEPTH_TEST);
    
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void renderWorldCreateMenu() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, 1280, 720, 0, -1, 1);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glDisable(GL_DEPTH_TEST);
    
    // Background
    glColor3f(0.1f, 0.1f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(1280, 0);
    glVertex2f(1280, 720);
    glVertex2f(0, 720);
    glEnd();
    
    // World name input box
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(340, 250);
    glVertex2f(940, 250);
    glVertex2f(940, 300);
    glVertex2f(340, 300);
    glEnd();
    
    // Create button
    glColor3f(0.3f, 0.5f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(440, 350);
    glVertex2f(840, 350);
    glVertex2f(840, 400);
    glVertex2f(440, 400);
    glEnd();
    
    // Back button
    glColor3f(0.5f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(440, 450);
    glVertex2f(840, 450);
    glVertex2f(840, 500);
    glVertex2f(440, 500);
    glEnd();
    
    glEnable(GL_DEPTH_TEST);
    
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void handleMenuInput(GLFWwindow* window, int key, int scancode, int action, int mods) {
    (void)scancode;
    (void)mods;
    if (action != GLFW_PRESS) return;
    
    switch (currentMenu) {
        case MENU_MAIN:
            if (key == GLFW_KEY_1) {
                currentMenu = MENU_GAME;
            } else if (key == GLFW_KEY_2) {
                currentMenu = MENU_SETTINGS;
            } else if (key == GLFW_KEY_3) {
                currentMenu = MENU_WORLD_CREATE;
            } else if (key == GLFW_KEY_ESCAPE) {
                glfwSetWindowShouldClose(window, GLFW_TRUE);
            }
            break;
            
        case MENU_SETTINGS:
            if (key == GLFW_KEY_ESCAPE || key == GLFW_KEY_B) {
                currentMenu = MENU_MAIN;
            }
            break;
            
        case MENU_WORLD_CREATE:
            if (key == GLFW_KEY_ESCAPE || key == GLFW_KEY_B) {
                currentMenu = MENU_MAIN;
            } else if (key == GLFW_KEY_ENTER) {
                currentMenu = MENU_GAME;
            }
            break;
            
        case MENU_GAME:
            if (key == GLFW_KEY_ESCAPE) {
                currentMenu = MENU_MAIN;
            }
            break;
    }
}

MenuState getCurrentMenuState() {
    return currentMenu;
}

void setMenuState(MenuState state) {
    currentMenu = state;
}

Settings* getSettings() {
    return &settings;
}
