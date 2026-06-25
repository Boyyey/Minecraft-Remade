#include "frustum/frustum.h"
#include <math.h>

void extractFrustum(Frustum* frustum) {
    GLfloat projection[16];
    GLfloat modelview[16];
    GLfloat clip[16];
    
    glGetFloatv(GL_PROJECTION_MATRIX, projection);
    glGetFloatv(GL_MODELVIEW_MATRIX, modelview);
    
    // Combine projection and modelview matrices
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            clip[i * 4 + j] = 
                modelview[i * 4 + 0] * projection[0 * 4 + j] +
                modelview[i * 4 + 1] * projection[1 * 4 + j] +
                modelview[i * 4 + 2] * projection[2 * 4 + j] +
                modelview[i * 4 + 3] * projection[3 * 4 + j];
        }
    }
    
    // Extract the frustum planes
    // Right plane
    frustum->planes[0].normal.x = clip[3] - clip[0];
    frustum->planes[0].normal.y = clip[7] - clip[4];
    frustum->planes[0].normal.z = clip[11] - clip[8];
    frustum->planes[0].distance = clip[15] - clip[12];
    
    // Left plane
    frustum->planes[1].normal.x = clip[3] + clip[0];
    frustum->planes[1].normal.y = clip[7] + clip[4];
    frustum->planes[1].normal.z = clip[11] + clip[8];
    frustum->planes[1].distance = clip[15] + clip[12];
    
    // Bottom plane
    frustum->planes[2].normal.x = clip[3] + clip[1];
    frustum->planes[2].normal.y = clip[7] + clip[5];
    frustum->planes[2].normal.z = clip[11] + clip[9];
    frustum->planes[2].distance = clip[15] + clip[13];
    
    // Top plane
    frustum->planes[3].normal.x = clip[3] - clip[1];
    frustum->planes[3].normal.y = clip[7] - clip[5];
    frustum->planes[3].normal.z = clip[11] - clip[9];
    frustum->planes[3].distance = clip[15] - clip[13];
    
    // Far plane
    frustum->planes[4].normal.x = clip[3] - clip[2];
    frustum->planes[4].normal.y = clip[7] - clip[6];
    frustum->planes[4].normal.z = clip[11] - clip[10];
    frustum->planes[4].distance = clip[15] - clip[14];
    
    // Near plane
    frustum->planes[5].normal.x = clip[3] + clip[2];
    frustum->planes[5].normal.y = clip[7] + clip[6];
    frustum->planes[5].normal.z = clip[11] + clip[10];
    frustum->planes[5].distance = clip[15] + clip[14];
    
    // Normalize the planes
    for (int i = 0; i < 6; i++) {
        float length = sqrtf(
            frustum->planes[i].normal.x * frustum->planes[i].normal.x +
            frustum->planes[i].normal.y * frustum->planes[i].normal.y +
            frustum->planes[i].normal.z * frustum->planes[i].normal.z
        );
        frustum->planes[i].normal.x /= length;
        frustum->planes[i].normal.y /= length;
        frustum->planes[i].normal.z /= length;
        frustum->planes[i].distance /= length;
    }
}

int isPointInFrustum(Frustum* frustum, float x, float y, float z) {
    for (int i = 0; i < 6; i++) {
        float distance = 
            frustum->planes[i].normal.x * x +
            frustum->planes[i].normal.y * y +
            frustum->planes[i].normal.z * z +
            frustum->planes[i].distance;
        if (distance < 0) {
            return 0;
        }
    }
    return 1;
}

int isBoxInFrustum(Frustum* frustum, float x, float y, float z, float size) {
    float halfSize = size / 2.0f;
    
    for (int i = 0; i < 6; i++) {
        // Check if all corners of the box are outside this plane
        int outside = 1;
        
        for (int cx = -1; cx <= 1; cx += 2) {
            for (int cy = -1; cy <= 1; cy += 2) {
                for (int cz = -1; cz <= 1; cz += 2) {
                    float px = x + cx * halfSize;
                    float py = y + cy * halfSize;
                    float pz = z + cz * halfSize;
                    
                    float distance = 
                        frustum->planes[i].normal.x * px +
                        frustum->planes[i].normal.y * py +
                        frustum->planes[i].normal.z * pz +
                        frustum->planes[i].distance;
                    
                    if (distance >= 0) {
                        outside = 0;
                        break;
                    }
                }
                if (!outside) break;
            }
            if (!outside) break;
        }
        
        if (outside) {
            return 0;
        }
    }
    return 1;
}
