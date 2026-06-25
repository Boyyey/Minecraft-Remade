#include <GL/gl.h>
#include <GL/glu.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "core/main.h"
#include "world/world.h"
#include "player/player.h"
#include "render/render.h"
#include "menu/menu.h"
#include "sky/sky.h"
#include "lighting/lighting.h"
#include "collision/collision.h"
#include "command/command.h"
#include "math/math.h"

#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720
#define FOV 70.0f
#define NEAR_CLIP 0.1f
#define FAR_CLIP 1000.0f

GLFWwindow* window;
Player player;
World world;
Inventory inventory;
int selectedSlot = 0;
float deltaTime = 0.0f;
// Player physics
float playerWidth = 0.6f;
float playerHeight = 1.8f;
Vec3 playerVelocity = {0, 0, 0};
int onGround = 0;

float lastFrame = 0.0f;

int isWireframe = 0;
int showDebug = 1;
float gameTime = 0.25f; // Start at sunrise
float dayLength = 120.0f; // 2 minutes per day

void initGame() {
    initBlocks();
    initWorld(&world);
    initPlayer(&player);
    initInventory(&inventory);
    initRedstoneSystem(&world);
    initSky();
    initMenu();
    initTextures();
    initLighting();
    
    // Give player starting items
    for (int i = 0; i < 50; i++) {
        inventory.slots[i].blockID = i;
        inventory.slots[i].count = 64;
    }
}

void cleanup() {
    cleanupWorld(&world);
    glfwTerminate();
}

void handleInput() {
    static int firstMouse = 1;
    static double lastX = WINDOW_WIDTH / 2.0;
    static double lastY = WINDOW_HEIGHT / 2.0;
    
    // Check for command bar
    if (glfwGetKey(window, GLFW_KEY_SLASH) == GLFW_PRESS && !isCommandBarOpen()) {
        openCommandBar();
        return;
    }
    
    if (isCommandBarOpen()) {
        return; // Don't process other input when command bar is open
    }
    
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    
    // Movement with collision
    float speed = 5.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        speed *= 2.0f;
    
    Vec3 forward = player.front;
    forward.y = 0;
    forward = normalizeVec3(forward);
    
    Vec3 right = player.right;
    right.y = 0;
    right = normalizeVec3(right);
    
    Vec3 moveDir = {0, 0, 0};
    
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        moveDir = addVec3(moveDir, forward);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        moveDir = addVec3(moveDir, scaleVec3(forward, -1));
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        moveDir = addVec3(moveDir, scaleVec3(right, -1));
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        moveDir = addVec3(moveDir, right);
    
    if (moveDir.x != 0 || moveDir.z != 0) {
        moveDir = normalizeVec3(moveDir);
        playerVelocity.x = moveDir.x * speed;
        playerVelocity.z = moveDir.z * speed;
    } else {
        playerVelocity.x = 0;
        playerVelocity.z = 0;
    }
    
    // Jump
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && onGround) {
        playerVelocity.y = 8.0f;
        onGround = 0;
    }
    
    // Gravity
    playerVelocity.y -= 20.0f * deltaTime;
    
    // Apply velocity with collision
    Vec3 newPos = resolveCollision(&world, player.pos, playerVelocity, playerWidth, playerHeight);
    player.pos = newPos;
    
    // Check if on ground
    onGround = isOnGround(&world, player.pos, playerWidth, playerHeight);
    
    // Creative mode flying (hold control)
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) {
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
            player.pos.y += speed;
        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
            player.pos.y -= speed;
        playerVelocity.y = 0;
    }
    
    // Mouse look
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = 0;
    }
    
    float xoffset = (float)(xpos - lastX);
    float yoffset = (float)(lastY - ypos);
    lastX = xpos;
    lastY = ypos;
    
    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;
    
    player.yaw += xoffset;
    player.pitch += yoffset;
    
    if (player.pitch > 89.0f) player.pitch = 89.0f;
    if (player.pitch < -89.0f) player.pitch = -89.0f;
    
    // Update front vector
    Vec3 front;
    front.x = cosf(toRadians(player.yaw)) * cosf(toRadians(player.pitch));
    front.y = sinf(toRadians(player.pitch));
    front.z = sinf(toRadians(player.yaw)) * cosf(toRadians(player.pitch));
    player.front = normalizeVec3(front);
    
    // Update right and up vectors
    player.right = normalizeVec3(crossVec3(player.front, (Vec3){0, 1, 0}));
    player.up = normalizeVec3(crossVec3(player.right, player.front));
    
    // Slot selection
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) selectedSlot = 0;
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) selectedSlot = 1;
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) selectedSlot = 2;
    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) selectedSlot = 3;
    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS) selectedSlot = 4;
    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS) selectedSlot = 5;
    if (glfwGetKey(window, GLFW_KEY_7) == GLFW_PRESS) selectedSlot = 6;
    if (glfwGetKey(window, GLFW_KEY_8) == GLFW_PRESS) selectedSlot = 7;
    if (glfwGetKey(window, GLFW_KEY_9) == GLFW_PRESS) selectedSlot = 8;
    
    // Toggle wireframe
    static int wireframePressed = 0;
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS && !wireframePressed) {
        isWireframe = !isWireframe;
        wireframePressed = 1;
    }
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_RELEASE)
        wireframePressed = 0;
    
    // Toggle debug
    static int debugPressed = 0;
    if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS && !debugPressed) {
        showDebug = !showDebug;
        debugPressed = 1;
    }
    if (glfwGetKey(window, GLFW_KEY_H) == GLFW_RELEASE)
        debugPressed = 0;
}

void handleMouseClick(GLFWwindow* window, int button, int action, int mods) {
    (void)window;
    (void)mods;
    
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        // Break block
        Vec3 target = getRaycastTarget(&world, player.pos, player.front, 5.0f);
        if (target.x >= 0 && target.y >= 0 && target.z >= 0) {
            setBlock(&world, (int)target.x, (int)target.y, (int)target.z, BLOCK_AIR);
            updateRedstoneAround(&world, (int)target.x, (int)target.y, (int)target.z);
        }
    }
    
    if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
        // Place block
        Vec3 placePos = getRaycastPlacePosition(&world, player.pos, player.front, 5.0f);
        
        if (placePos.x >= 0 && placePos.y >= 0 && placePos.z >= 0) {
            int blockID = inventory.slots[selectedSlot].blockID;
            if (blockID != BLOCK_AIR && inventory.slots[selectedSlot].count > 0) {
                setBlock(&world, (int)placePos.x, (int)placePos.y, (int)placePos.z, blockID);
                inventory.slots[selectedSlot].count--;
                updateRedstoneAround(&world, (int)placePos.x, (int)placePos.y, (int)placePos.z);
            }
        }
    }
}

void renderHUD() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, WINDOW_WIDTH, WINDOW_HEIGHT, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    // Disable depth test for HUD
    glDisable(GL_DEPTH_TEST);
    
    // Draw hotbar
    int hotbarWidth = 9 * 50;
    int hotbarX = (WINDOW_WIDTH - hotbarWidth) / 2;
    int hotbarY = WINDOW_HEIGHT - 60;
    
    for (int i = 0; i < 9; i++) {
        int x = hotbarX + i * 50;
        int y = hotbarY;
        
        // Slot background
        if (i == selectedSlot) {
            glColor3f(1.0f, 1.0f, 1.0f);
        } else {
            glColor3f(0.5f, 0.5f, 0.5f);
        }
        glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + 48, y);
        glVertex2f(x + 48, y + 48);
        glVertex2f(x, y + 48);
        glEnd();
        
        // Block color
        if (inventory.slots[i].blockID != BLOCK_AIR) {
            BlockColor color = getBlockColor(inventory.slots[i].blockID);
            glColor3f(color.r, color.g, color.b);
            glBegin(GL_QUADS);
            glVertex2f(x + 5, y + 5);
            glVertex2f(x + 43, y + 5);
            glVertex2f(x + 43, y + 43);
            glVertex2f(x + 5, y + 43);
            glEnd();
        }
    }
    
    // Debug info (simplified - no text rendering for now)
    if (showDebug) {
        // Debug info would be rendered here with a proper text rendering system
        // For now, we skip text rendering to avoid GLUT dependency
    }
    
    glEnable(GL_DEPTH_TEST);
    
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void gameLoop() {
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        
        // Handle menu vs game
        if (getCurrentMenuState() != MENU_GAME) {
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            
            switch (getCurrentMenuState()) {
                case MENU_MAIN:
                    renderMainMenu();
                    break;
                case MENU_SETTINGS:
                    renderSettingsMenu();
                    break;
                case MENU_WORLD_CREATE:
                    renderWorldCreateMenu();
                    break;
                default:
                    break;
            }
            
            glfwSwapBuffers(window);
            glfwPollEvents();
            continue;
        }
        
        // Enable cursor capture when in game
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        
        handleInput();
        updateRedstone(&world, deltaTime);
        
        // Update day/night cycle
        gameTime += deltaTime / dayLength;
        if (gameTime >= 1.0f) gameTime = 0.0f;
        
        // Update lighting based on time
        updateLighting(gameTime);
        
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // Render sky
        renderSky(gameTime);
        
        // 3D rendering
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(FOV, (float)WINDOW_WIDTH / WINDOW_HEIGHT, NEAR_CLIP, FAR_CLIP);
        
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        
        // Camera
        Vec3 target = addVec3(player.pos, player.front);
        Vec3 up = {0, 1, 0};
        gluLookAt(player.pos.x, player.pos.y, player.pos.z,
                  target.x, target.y, target.z,
                  up.x, up.y, up.z);
        
        if (isWireframe)
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        else
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        
        renderWorld(&world, player.pos);
        
        renderHUD();
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

int main() {
    if (!glfwInit()) {
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }
    
    window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Not Minecraft", NULL, NULL);
    if (!window) {
        fprintf(stderr, "Failed to create GLFW window\n");
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    glfwSetMouseButtonCallback(window, handleMouseClick);
    glfwSetKeyCallback(window, handleMenuInput);
    
    setMenuState(MENU_MAIN);
    
    initGame();
    
    gameLoop();
    
    cleanup();
    
    return 0;
}
