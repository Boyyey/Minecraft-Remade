#ifndef LIGHTING_H
#define LIGHTING_H

#include <GL/gl.h>

void initLighting();
void updateLighting(float gameTime);
void setAmbientLight(float r, float g, float b);
void enableLighting();
void disableLighting();

#endif
