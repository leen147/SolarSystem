#include "Geometry.h"
#include <GL/freeglut.h>
#include <cmath>

const float PI = 3.14159265f;

void drawSphere(float radius, int slices, int stacks) {
    for (int i = 0; i < stacks; i++) {
        float phi1 = PI * i / stacks;
        float phi2 = PI * (i + 1) / stacks;

        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= slices; j++) {
            float theta = 2 * PI * j / slices;
            float u = (float)j / slices;

            float x1 = sin(phi1) * cos(theta);
            float y1 = cos(phi1);
            float z1 = sin(phi1) * sin(theta);
            glNormal3f(x1, y1, z1);
            glTexCoord2f(u, (float)i / stacks);
            glVertex3f(radius * x1, radius * y1, radius * z1);

            float x2 = sin(phi2) * cos(theta);
            float y2 = cos(phi2);
            float z2 = sin(phi2) * sin(theta);
            glNormal3f(x2, y2, z2);
            glTexCoord2f(u, (float)(i + 1) / stacks);
            glVertex3f(radius * x2, radius * y2, radius * z2);
        }
        glEnd();
    }
}
void drawRing(float innerR, float outerR, int segments) {
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) {
        float a = 2 * PI * i / segments;
        float c = cos(a), s = sin(a);
        glNormal3f(0, 1, 0);
        glTexCoord2f(0, (float)i / segments);
        glVertex3f(innerR * c, 0, innerR * s);
        glTexCoord2f(1, (float)i / segments);
        glVertex3f(outerR * c, 0, outerR * s);
    }
    glEnd();
}

void drawOrbit(float radius, int segments) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; i++) {
        float a = 2 * PI * i / segments;
        glVertex3f(radius * cos(a), 0, radius * sin(a));
    }
    glEnd();
}