#include "sky/sky.h"
#include <math.h>
#include <GL/glu.h>

void initSky() {
    // Initialize sky resources if needed
}

void renderSky(float timeOfDay) {
    // timeOfDay: 0.0 = midnight, 0.25 = sunrise, 0.5 = noon, 0.75 = sunset, 1.0 = midnight
    
    // Calculate sky color based on time
    float r, g, b;
    
    if (timeOfDay < 0.25f) {
        // Night to sunrise
        float t = timeOfDay / 0.25f;
        r = 0.05f + t * 0.4f;
        g = 0.05f + t * 0.3f;
        b = 0.1f + t * 0.2f;
    } else if (timeOfDay < 0.5f) {
        // Sunrise to noon
        float t = (timeOfDay - 0.25f) / 0.25f;
        r = 0.45f + t * 0.4f;
        g = 0.35f + t * 0.5f;
        b = 0.3f + t * 0.5f;
    } else if (timeOfDay < 0.75f) {
        // Noon to sunset
        float t = (timeOfDay - 0.5f) / 0.25f;
        r = 0.85f - t * 0.4f;
        g = 0.85f - t * 0.5f;
        b = 0.8f - t * 0.5f;
    } else {
        // Sunset to night
        float t = (timeOfDay - 0.75f) / 0.25f;
        r = 0.45f - t * 0.4f;
        g = 0.35f - t * 0.3f;
        b = 0.3f - t * 0.2f;
    }
    
    // Draw sky dome
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluPerspective(90.0f, 1.0f, 0.1f, 1000.0f);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glBegin(GL_QUADS);
    
    // Sky color
    glColor3f(r, g, b);
    
    // Simple sky box
    glVertex3f(-500, -500, -500);
    glVertex3f(500, -500, -500);
    glVertex3f(500, 500, -500);
    glVertex3f(-500, 500, -500);
    
    glVertex3f(-500, -500, 500);
    glVertex3f(500, -500, 500);
    glVertex3f(500, 500, 500);
    glVertex3f(-500, 500, 500);
    
    glVertex3f(-500, -500, -500);
    glVertex3f(-500, -500, 500);
    glVertex3f(-500, 500, 500);
    glVertex3f(-500, 500, -500);
    
    glVertex3f(500, -500, -500);
    glVertex3f(500, -500, 500);
    glVertex3f(500, 500, 500);
    glVertex3f(500, 500, -500);
    
    glVertex3f(-500, -500, -500);
    glVertex3f(500, -500, -500);
    glVertex3f(500, -500, 500);
    glVertex3f(-500, -500, 500);
    
    glVertex3f(-500, 500, -500);
    glVertex3f(500, 500, -500);
    glVertex3f(500, 500, 500);
    glVertex3f(-500, 500, 500);
    
    glEnd();
    
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    
    glEnable(GL_DEPTH_TEST);
}
