#include "lighting/lighting.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static float ambientR = 0.5f;
static float ambientG = 0.5f;
static float ambientB = 0.5f;

void initLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    
    // Set initial ambient light
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, (GLfloat[]){ambientR, ambientG, ambientB, 1.0f});
}

void updateLighting(float gameTime) {
    // Calculate light intensity based on time of day
    // gameTime: 0.0 = midnight, 0.25 = sunrise, 0.5 = noon, 0.75 = sunset, 1.0 = midnight
    
    float intensity;
    
    if (gameTime < 0.25f) {
        // Night to sunrise
        intensity = 0.2f + (gameTime / 0.25f) * 0.3f;
    } else if (gameTime < 0.5f) {
        // Sunrise to noon
        intensity = 0.5f + ((gameTime - 0.25f) / 0.25f) * 0.5f;
    } else if (gameTime < 0.75f) {
        // Noon to sunset
        intensity = 1.0f - ((gameTime - 0.5f) / 0.25f) * 0.5f;
    } else {
        // Sunset to night
        intensity = 0.5f - ((gameTime - 0.75f) / 0.25f) * 0.3f;
    }
    
    // Clamp intensity
    if (intensity < 0.2f) intensity = 0.2f;
    if (intensity > 1.0f) intensity = 1.0f;
    
    // Update ambient light
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, (GLfloat[]){intensity * 0.5f, intensity * 0.5f, intensity * 0.6f, 1.0f});
    
    // Update directional light (sun)
    float sunAngle = gameTime * 2.0f * M_PI - M_PI / 2.0f;
    float sunX = cosf(sunAngle);
    float sunY = sinf(sunAngle);
    
    if (sunY > 0.1f) {
        // Sun is above horizon
        GLfloat lightPos[] = {sunX * 100.0f, sunY * 100.0f, 0.0f, 0.0f};
        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, (GLfloat[]){intensity, intensity, intensity * 0.9f, 1.0f});
        glEnable(GL_LIGHT0);
    } else {
        // Sun is below horizon
        glDisable(GL_LIGHT0);
    }
}

void setAmbientLight(float r, float g, float b) {
    ambientR = r;
    ambientG = g;
    ambientB = b;
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, (GLfloat[]){r, g, b, 1.0f});
}

void enableLighting() {
    glEnable(GL_LIGHTING);
}

void disableLighting() {
    glDisable(GL_LIGHTING);
}
