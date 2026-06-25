#include "menu/menu.h"
#include <GL/gl.h>
#include <stdio.h>
#include <string.h>

static MenuState currentMenu = MENU_MAIN;
static Settings settings = {70.0f, 4, 1};
static char worldName[64] = "New World";

// Simple bitmap font for text rendering
static const char fontBitmap[128][8] = {
    // Space (0x20)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    // ! (0x21)
    {0x18, 0x18, 0x18, 0x18, 0x18, 0x00, 0x18, 0x00},
    // " (0x22)
    {0x36, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    // # (0x23)
    {0x36, 0x36, 0x7F, 0x36, 0x7F, 0x36, 0x36, 0x00},
    // $ (0x24)
    {0x0C, 0x3E, 0x03, 0x1E, 0x30, 0x1F, 0x0C, 0x00},
    // % (0x25)
    {0x63, 0x33, 0x18, 0x0C, 0x06, 0x33, 0x63, 0x00},
    // & (0x26)
    {0x63, 0x36, 0x1C, 0x1E, 0x3B, 0x33, 0x6E, 0x00},
    // ' (0x27)
    {0x06, 0x06, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00},
    // ( (0x28)
    {0x18, 0x0C, 0x06, 0x06, 0x06, 0x0C, 0x18, 0x00},
    // ) (0x29)
    {0x06, 0x0C, 0x18, 0x18, 0x18, 0x0C, 0x06, 0x00},
    // * (0x2A)
    {0x00, 0x66, 0x3C, 0xFF, 0x3C, 0x66, 0x00, 0x00},
    // + (0x2B)
    {0x00, 0x0C, 0x0C, 0x3F, 0x0C, 0x0C, 0x00, 0x00},
    // , (0x2C)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x06, 0x00},
    // - (0x2D)
    {0x00, 0x00, 0x00, 0x3F, 0x00, 0x00, 0x00, 0x00},
    // . (0x2E)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C, 0x00},
    // / (0x2F)
    {0x60, 0x30, 0x18, 0x0C, 0x06, 0x03, 0x01, 0x00},
    // 0 (0x30)
    {0x3E, 0x63, 0x73, 0x7B, 0x6F, 0x67, 0x3E, 0x00},
    // 1 (0x31)
    {0x0C, 0x0E, 0x0C, 0x0C, 0x0C, 0x0C, 0x3F, 0x00},
    // 2 (0x32)
    {0x1E, 0x33, 0x30, 0x1C, 0x06, 0x33, 0x3F, 0x00},
    // 3 (0x33)
    {0x1E, 0x33, 0x30, 0x1C, 0x30, 0x33, 0x1E, 0x00},
    // 4 (0x34)
    {0x38, 0x3C, 0x36, 0x33, 0x7F, 0x30, 0x78, 0x00},
    // 5 (0x35)
    {0x3F, 0x03, 0x1F, 0x30, 0x30, 0x33, 0x1E, 0x00},
    // 6 (0x36)
    {0x1C, 0x06, 0x03, 0x1F, 0x33, 0x33, 0x1E, 0x00},
    // 7 (0x37)
    {0x3F, 0x33, 0x30, 0x18, 0x0C, 0x0C, 0x0C, 0x00},
    // 8 (0x38)
    {0x1E, 0x33, 0x33, 0x1E, 0x33, 0x33, 0x1E, 0x00},
    // 9 (0x39)
    {0x1E, 0x33, 0x33, 0x3E, 0x30, 0x18, 0x0E, 0x00},
    // : (0x3A)
    {0x00, 0x0C, 0x0C, 0x00, 0x00, 0x0C, 0x0C, 0x00},
    // ; (0x3B)
    {0x00, 0x0C, 0x0C, 0x00, 0x00, 0x0C, 0x06, 0x00},
    // < (0x3C)
    {0x18, 0x0C, 0x06, 0x03, 0x06, 0x0C, 0x18, 0x00},
    // = (0x3D)
    {0x00, 0x00, 0x3F, 0x00, 0x00, 0x3F, 0x00, 0x00},
    // > (0x3E)
    {0x06, 0x0C, 0x18, 0x30, 0x18, 0x0C, 0x06, 0x00},
    // ? (0x3F)
    {0x1E, 0x33, 0x30, 0x18, 0x0C, 0x00, 0x0C, 0x00},
    // @ (0x40)
    {0x3E, 0x63, 0x7B, 0x7B, 0x7B, 0x03, 0x1E, 0x00},
    // A (0x41)
    {0x0C, 0x1E, 0x33, 0x33, 0x3F, 0x33, 0x33, 0x00},
    // B (0x42)
    {0x3F, 0x66, 0x66, 0x3E, 0x66, 0x66, 0x3F, 0x00},
    // C (0x43)
    {0x3C, 0x66, 0x03, 0x03, 0x03, 0x66, 0x3C, 0x00},
    // D (0x44)
    {0x1F, 0x36, 0x66, 0x66, 0x66, 0x36, 0x1F, 0x00},
    // E (0x45)
    {0x7F, 0x46, 0x16, 0x1E, 0x16, 0x46, 0x7F, 0x00},
    // F (0x46)
    {0x7F, 0x46, 0x16, 0x1E, 0x16, 0x06, 0x0F, 0x00},
    // G (0x47)
    {0x3C, 0x66, 0x03, 0x03, 0x73, 0x66, 0x7C, 0x00},
    // H (0x48)
    {0x33, 0x33, 0x33, 0x3F, 0x33, 0x33, 0x33, 0x00},
    // I (0x49)
    {0x1E, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x1E, 0x00},
    // J (0x4A)
    {0x78, 0x30, 0x30, 0x30, 0x33, 0x33, 0x1E, 0x00},
    // K (0x4B)
    {0x67, 0x66, 0x36, 0x1E, 0x36, 0x66, 0x67, 0x00},
    // L (0x4C)
    {0x0F, 0x06, 0x06, 0x06, 0x46, 0x66, 0x7F, 0x00},
    // M (0x4D)
    {0x63, 0x77, 0x7F, 0x7F, 0x6B, 0x63, 0x63, 0x00},
    // N (0x4E)
    {0x63, 0x73, 0x7B, 0x7F, 0x6F, 0x67, 0x63, 0x00},
    // O (0x4F)
    {0x3C, 0x66, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x00},
    // P (0x50)
    {0x3F, 0x66, 0x66, 0x3E, 0x06, 0x06, 0x0F, 0x00},
    // Q (0x51)
    {0x3C, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x78, 0x00},
    // R (0x52)
    {0x3F, 0x66, 0x66, 0x3E, 0x36, 0x66, 0x67, 0x00},
    // S (0x53)
    {0x3C, 0x66, 0x06, 0x1C, 0x30, 0x66, 0x3C, 0x00},
    // T (0x54)
    {0x7E, 0x5A, 0x18, 0x18, 0x18, 0x18, 0x3C, 0x00},
    // U (0x55)
    {0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x00},
    // V (0x56)
    {0x63, 0x63, 0x36, 0x36, 0x1C, 0x1C, 0x08, 0x00},
    // W (0x57)
    {0x63, 0x63, 0x6B, 0x7F, 0x77, 0x63, 0x63, 0x00},
    // X (0x58)
    {0x63, 0x36, 0x1C, 0x08, 0x1C, 0x36, 0x63, 0x00},
    // Y (0x59)
    {0x63, 0x36, 0x1C, 0x08, 0x08, 0x08, 0x08, 0x00},
    // Z (0x5A)
    {0x7F, 0x63, 0x31, 0x18, 0x4C, 0x66, 0x7F, 0x00},
    // [ (0x5B)
    {0x1E, 0x06, 0x06, 0x06, 0x06, 0x06, 0x1E, 0x00},
    // \ (0x5C)
    {0x03, 0x06, 0x0C, 0x18, 0x30, 0x60, 0x40, 0x00},
    // ] (0x5D)
    {0x1E, 0x18, 0x18, 0x18, 0x18, 0x18, 0x1E, 0x00},
    // ^ (0x5E)
    {0x08, 0x1C, 0x36, 0x63, 0x00, 0x00, 0x00, 0x00},
    // _ (0x5F)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF},
    // ` (0x60)
    {0x0C, 0x0C, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00},
    // a (0x61)
    {0x00, 0x00, 0x1E, 0x30, 0x3E, 0x33, 0x6E, 0x00},
    // b (0x62)
    {0x07, 0x06, 0x06, 0x3E, 0x66, 0x66, 0x3B, 0x00},
    // c (0x63)
    {0x00, 0x00, 0x1E, 0x33, 0x03, 0x33, 0x1E, 0x00},
    // d (0x64)
    {0x38, 0x30, 0x30, 0x3e, 0x33, 0x33, 0x6E, 0x00},
    // e (0x65)
    {0x00, 0x00, 0x1E, 0x33, 0x3f, 0x03, 0x1E, 0x00},
    // f (0x66)
    {0x1C, 0x36, 0x06, 0x0f, 0x06, 0x06, 0x0F, 0x00},
    // g (0x67)
    {0x00, 0x00, 0x6E, 0x33, 0x33, 0x3E, 0x30, 0x1F},
    // h (0x68)
    {0x07, 0x06, 0x36, 0x6E, 0x66, 0x66, 0x67, 0x00},
    // i (0x69)
    {0x0C, 0x00, 0x0E, 0x0C, 0x0C, 0x0C, 0x1E, 0x00},
    // j (0x6A)
    {0x30, 0x00, 0x30, 0x30, 0x30, 0x33, 0x33, 0x1E},
    // k (0x6B)
    {0x07, 0x06, 0x66, 0x36, 0x1E, 0x36, 0x67, 0x00},
    // l (0x6C)
    {0x0E, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x1E, 0x00},
    // m (0x6D)
    {0x00, 0x00, 0x33, 0x7F, 0x7F, 0x6B, 0x63, 0x00},
    // n (0x6E)
    {0x00, 0x00, 0x1F, 0x33, 0x33, 0x33, 0x33, 0x00},
    // o (0x6F)
    {0x00, 0x00, 0x1E, 0x33, 0x33, 0x33, 0x1E, 0x00},
    // p (0x70)
    {0x00, 0x00, 0x3B, 0x66, 0x66, 0x3E, 0x06, 0x0F},
    // q (0x71)
    {0x00, 0x00, 0x6E, 0x33, 0x33, 0x3E, 0x30, 0x78},
    // r (0x72)
    {0x00, 0x00, 0x3B, 0x6E, 0x66, 0x06, 0x0F, 0x00},
    // s (0x73)
    {0x00, 0x00, 0x3E, 0x03, 0x1E, 0x30, 0x1F, 0x00},
    // t (0x74)
    {0x08, 0x0C, 0x3E, 0x0C, 0x0C, 0x2C, 0x18, 0x00},
    // u (0x75)
    {0x00, 0x00, 0x33, 0x33, 0x33, 0x33, 0x6E, 0x00},
    // v (0x76)
    {0x00, 0x00, 0x33, 0x33, 0x33, 0x1E, 0x0C, 0x00},
    // w (0x77)
    {0x00, 0x00, 0x63, 0x6B, 0x7F, 0x7F, 0x36, 0x00},
    // x (0x78)
    {0x00, 0x00, 0x63, 0x36, 0x1C, 0x36, 0x63, 0x00},
    // y (0x79)
    {0x00, 0x00, 0x33, 0x33, 0x33, 0x3E, 0x30, 0x1F},
    // z (0x7A)
    {0x00, 0x00, 0x3F, 0x19, 0x0C, 0x26, 0x3F, 0x00},
    // { (0x7B)
    {0x38, 0x0C, 0x0C, 0x07, 0x0C, 0x0C, 0x38, 0x00},
    // | (0x7C)
    {0x18, 0x18, 0x18, 0x00, 0x18, 0x18, 0x18, 0x00},
    // } (0x7D)
    {0x07, 0x0C, 0x0C, 0x38, 0x0C, 0x0C, 0x07, 0x00},
    // ~ (0x7E)
    {0x6E, 0x3B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
};

static void drawChar(char c, float x, float y, float scale, float r, float g, float b) {
    if (c < 32 || c >= 128) c = 32; // Use space for invalid chars
    
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (fontBitmap[c - 32][row] & (1 << (7 - col))) {
                float px = x + col * scale;
                float py = y + row * scale;
                glVertex2f(px, py);
                glVertex2f(px + scale, py);
                glVertex2f(px + scale, py + scale);
                glVertex2f(px, py + scale);
            }
        }
    }
    
    glEnd();
}

static void drawText(const char* text, float x, float y, float scale, float r, float g, float b) {
    float currentX = x;
    while (*text) {
        drawChar(*text, currentX, y, scale, r, g, b);
        currentX += 8 * scale;
        text++;
    }
}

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
    
    // Gradient background
    glBegin(GL_QUADS);
    glColor3f(0.05f, 0.05f, 0.15f);
    glVertex2f(0, 0);
    glVertex2f(1280, 0);
    glColor3f(0.15f, 0.1f, 0.25f);
    glVertex2f(1280, 720);
    glVertex2f(0, 720);
    glEnd();
    
    // Decorative grid pattern
    glColor3f(0.1f, 0.1f, 0.2f);
    for (int i = 0; i < 1280; i += 40) {
        glBegin(GL_LINES);
        glVertex2f(i, 0);
        glVertex2f(i, 720);
        glEnd();
    }
    for (int i = 0; i < 720; i += 40) {
        glBegin(GL_LINES);
        glVertex2f(0, i);
        glVertex2f(1280, i);
        glEnd();
    }
    
    // Title "Not Minecraft"
    drawText("NOT MINECRAFT", 440, 100, 6.0f, 1.0f, 0.9f, 0.3f);
    
    // Subtitle
    drawText("A Voxel World Adventure", 490, 170, 2.0f, 0.7f, 0.7f, 0.8f);
    
    // Play button
    glColor3f(0.2f, 0.6f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(440, 250);
    glVertex2f(840, 250);
    glVertex2f(840, 310);
    glVertex2f(440, 310);
    glEnd();
    
    // Button border
    glColor3f(0.3f, 0.8f, 0.4f);
    glLineWidth(3);
    glBegin(GL_LINE_LOOP);
    glVertex2f(440, 250);
    glVertex2f(840, 250);
    glVertex2f(840, 310);
    glVertex2f(440, 310);
    glEnd();
    glLineWidth(1);
    
    drawText("PLAY [1]", 530, 265, 3.0f, 1.0f, 1.0f, 1.0f);
    
    // Settings button
    glColor3f(0.2f, 0.4f, 0.6f);
    glBegin(GL_QUADS);
    glVertex2f(440, 330);
    glVertex2f(840, 330);
    glVertex2f(840, 390);
    glVertex2f(440, 390);
    glEnd();
    
    glColor3f(0.3f, 0.6f, 0.8f);
    glLineWidth(3);
    glBegin(GL_LINE_LOOP);
    glVertex2f(440, 330);
    glVertex2f(840, 330);
    glVertex2f(840, 390);
    glVertex2f(440, 390);
    glEnd();
    glLineWidth(1);
    
    drawText("SETTINGS [2]", 490, 345, 3.0f, 1.0f, 1.0f, 1.0f);
    
    // Create World button
    glColor3f(0.6f, 0.4f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(440, 410);
    glVertex2f(840, 410);
    glVertex2f(840, 470);
    glVertex2f(440, 470);
    glEnd();
    
    glColor3f(0.8f, 0.6f, 0.3f);
    glLineWidth(3);
    glBegin(GL_LINE_LOOP);
    glVertex2f(440, 410);
    glVertex2f(840, 410);
    glVertex2f(840, 470);
    glVertex2f(440, 470);
    glEnd();
    glLineWidth(1);
    
    drawText("NEW WORLD [3]", 470, 425, 3.0f, 1.0f, 1.0f, 1.0f);
    
    // Exit button
    glColor3f(0.6f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(440, 490);
    glVertex2f(840, 490);
    glVertex2f(840, 550);
    glVertex2f(440, 550);
    glEnd();
    
    glColor3f(0.8f, 0.3f, 0.3f);
    glLineWidth(3);
    glBegin(GL_LINE_LOOP);
    glVertex2f(440, 490);
    glVertex2f(840, 490);
    glVertex2f(840, 550);
    glVertex2f(440, 550);
    glEnd();
    glLineWidth(1);
    
    drawText("EXIT [ESC]", 530, 505, 3.0f, 1.0f, 1.0f, 1.0f);
    
    // Version info
    drawText("Version 1.0", 20, 700, 1.5f, 0.5f, 0.5f, 0.5f);
    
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
    
    // Gradient background
    glBegin(GL_QUADS);
    glColor3f(0.05f, 0.05f, 0.15f);
    glVertex2f(0, 0);
    glVertex2f(1280, 0);
    glColor3f(0.15f, 0.1f, 0.25f);
    glVertex2f(1280, 720);
    glVertex2f(0, 720);
    glEnd();
    
    // Title
    drawText("SETTINGS", 530, 80, 5.0f, 1.0f, 0.9f, 0.3f);
    
    // FOV setting
    drawText("Field of View:", 340, 200, 2.5f, 0.8f, 0.8f, 0.9f);
    char fovText[32];
    sprintf(fovText, "%.0f", settings.fov);
    drawText(fovText, 850, 200, 2.5f, 1.0f, 1.0f, 1.0f);
    
    // Render distance setting
    drawText("Render Distance:", 340, 280, 2.5f, 0.8f, 0.8f, 0.9f);
    char rdText[32];
    sprintf(rdText, "%d chunks", settings.renderDistance);
    drawText(rdText, 850, 280, 2.5f, 1.0f, 1.0f, 1.0f);
    
    // VSync setting
    drawText("VSync:", 340, 360, 2.5f, 0.8f, 0.8f, 0.9f);
    drawText(settings.vsync ? "ON" : "OFF", 850, 360, 2.5f, 1.0f, 1.0f, 1.0f);
    
    // Back button
    glColor3f(0.6f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(440, 500);
    glVertex2f(840, 500);
    glVertex2f(840, 560);
    glVertex2f(440, 560);
    glEnd();
    
    glColor3f(0.8f, 0.3f, 0.3f);
    glLineWidth(3);
    glBegin(GL_LINE_LOOP);
    glVertex2f(440, 500);
    glVertex2f(840, 500);
    glVertex2f(840, 560);
    glVertex2f(440, 560);
    glEnd();
    glLineWidth(1);
    
    drawText("BACK [B]", 530, 515, 3.0f, 1.0f, 1.0f, 1.0f);
    
    // Instructions
    drawText("Use arrow keys to adjust settings", 340, 620, 1.5f, 0.6f, 0.6f, 0.7f);
    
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
    
    // Gradient background
    glBegin(GL_QUADS);
    glColor3f(0.05f, 0.05f, 0.15f);
    glVertex2f(0, 0);
    glVertex2f(1280, 0);
    glColor3f(0.15f, 0.1f, 0.25f);
    glVertex2f(1280, 720);
    glVertex2f(0, 720);
    glEnd();
    
    // Title
    drawText("CREATE NEW WORLD", 440, 80, 4.0f, 1.0f, 0.9f, 0.3f);
    
    // World name label
    drawText("World Name:", 340, 200, 2.5f, 0.8f, 0.8f, 0.9f);
    
    // World name input box
    glColor3f(0.2f, 0.2f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(340, 240);
    glVertex2f(940, 240);
    glVertex2f(940, 300);
    glVertex2f(340, 300);
    glEnd();
    
    glColor3f(0.4f, 0.4f, 0.5f);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glVertex2f(340, 240);
    glVertex2f(940, 240);
    glVertex2f(940, 300);
    glVertex2f(340, 300);
    glEnd();
    glLineWidth(1);
    
    drawText(worldName, 360, 255, 2.5f, 1.0f, 1.0f, 1.0f);
    
    // Create button
    glColor3f(0.2f, 0.6f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(440, 350);
    glVertex2f(840, 350);
    glVertex2f(840, 410);
    glVertex2f(440, 410);
    glEnd();
    
    glColor3f(0.3f, 0.8f, 0.4f);
    glLineWidth(3);
    glBegin(GL_LINE_LOOP);
    glVertex2f(440, 350);
    glVertex2f(840, 350);
    glVertex2f(840, 410);
    glVertex2f(440, 410);
    glEnd();
    glLineWidth(1);
    
    drawText("CREATE [ENTER]", 470, 365, 3.0f, 1.0f, 1.0f, 1.0f);
    
    // Back button
    glColor3f(0.6f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(440, 470);
    glVertex2f(840, 470);
    glVertex2f(840, 530);
    glVertex2f(440, 530);
    glEnd();
    
    glColor3f(0.8f, 0.3f, 0.3f);
    glLineWidth(3);
    glBegin(GL_LINE_LOOP);
    glVertex2f(440, 470);
    glVertex2f(840, 470);
    glVertex2f(840, 530);
    glVertex2f(440, 530);
    glEnd();
    glLineWidth(1);
    
    drawText("BACK [B]", 530, 485, 3.0f, 1.0f, 1.0f, 1.0f);
    
    // Instructions
    drawText("Type to name your world", 340, 580, 1.5f, 0.6f, 0.6f, 0.7f);
    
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
            } else if (key == GLFW_KEY_UP) {
                settings.fov = settings.fov + 5.0f > 120.0f ? 120.0f : settings.fov + 5.0f;
            } else if (key == GLFW_KEY_DOWN) {
                settings.fov = settings.fov - 5.0f < 30.0f ? 30.0f : settings.fov - 5.0f;
            } else if (key == GLFW_KEY_RIGHT) {
                settings.renderDistance = settings.renderDistance + 1 > 16 ? 16 : settings.renderDistance + 1;
            } else if (key == GLFW_KEY_LEFT) {
                settings.renderDistance = settings.renderDistance - 1 < 2 ? 2 : settings.renderDistance - 1;
            } else if (key == GLFW_KEY_V) {
                settings.vsync = !settings.vsync;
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
