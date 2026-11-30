#ifndef PLANE_MOTION_H
#define PLANE_MOTION_H

struct Planet {
    float distance;
    float size;
    float orbitSpeed;
    float rotationSpeed;
    float orbitAngle;
    float rotationAngle;
};

void updateMotion(float deltaTime);
void drawSolarSystem();

#endif
