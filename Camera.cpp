#include "Camera.h"
#include <GL/freeglut.h>
#include <cmath>

const float PI = 3.14159265f;

float cameraDistance = 35.0f;
float cameraYaw = 45.0f;
float cameraPitch = 25.0f;

float cameraTargetX = 0.0f;
float cameraTargetY = 0.0f;
float cameraTargetZ = 0.0f;

bool mouseDragging = false;
int lastMouseX = 0;
int lastMouseY = 0;

void resetCamera() {
    cameraDistance = 35.0f;
    cameraYaw = 45.0f;
    cameraPitch = 25.0f;

    cameraTargetX = 0.0f;
    cameraTargetY = 0.0f;
    cameraTargetZ = 0.0f;

    glutPostRedisplay();
}

void setupCamera() {
    resetCamera();
}

void applyCamera(int width, int height) {
    if (height <= 0) height = 1;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(
        60.0,
        (double)width / height,
        0.1,
        1000.0
    );

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float yawRad = cameraYaw * PI / 180.0f;
    float pitchRad = cameraPitch * PI / 180.0f;

    float eyeX = cameraTargetX +
        cameraDistance * cos(pitchRad) * sin(yawRad);

    float eyeY = cameraTargetY +
        cameraDistance * sin(pitchRad);

    float eyeZ = cameraTargetZ +
        cameraDistance * cos(pitchRad) * cos(yawRad);

    gluLookAt(
        eyeX, eyeY, eyeZ,
        cameraTargetX, cameraTargetY, cameraTargetZ,
        0.0, 1.0, 0.0
    );
}

void cameraKeyboard(unsigned char key, int x, int y) {
    float moveSpeed = 0.5f;

    switch (key) {
    case 'w':
    case 'W':
        cameraTargetZ -= moveSpeed;
        break;

    case 's':
    case 'S':
        cameraTargetZ += moveSpeed;
        break;

    case 'a':
    case 'A':
        cameraTargetX -= moveSpeed;
        break;

    case 'd':
    case 'D':
        cameraTargetX += moveSpeed;
        break;

    case 'r':
    case 'R':
        resetCamera();
        break;

    case '+':
    case '=':
        cameraDistance -= 1.0f;
        break;

    case '-':
    case '_':
        cameraDistance += 1.0f;
        break;
    }

    if (cameraDistance < 3.0f)
        cameraDistance = 3.0f;

    if (cameraDistance > 150.0f)
        cameraDistance = 150.0f;

    glutPostRedisplay();
}

void cameraSpecialKeys(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_LEFT:
        cameraYaw -= 5.0f;
        break;

    case GLUT_KEY_RIGHT:
        cameraYaw += 5.0f;
        break;

    case GLUT_KEY_UP:
        cameraPitch += 5.0f;
        break;

    case GLUT_KEY_DOWN:
        cameraPitch -= 5.0f;
        break;
    }

    if (cameraPitch > 89.0f)
        cameraPitch = 89.0f;

    if (cameraPitch < -89.0f)
        cameraPitch = -89.0f;

    glutPostRedisplay();
}

void cameraMouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            mouseDragging = true;
            lastMouseX = x;
            lastMouseY = y;
        }
        else {
            mouseDragging = false;
        }
    }

    if (state == GLUT_DOWN) {
        if (button == 3)
            cameraDistance -= 1.5f;

        if (button == 4)
            cameraDistance += 1.5f;
    }

    if (cameraDistance < 3.0f)
        cameraDistance = 3.0f;

    if (cameraDistance > 150.0f)
        cameraDistance = 150.0f;

    glutPostRedisplay();
}

void cameraMotion(int x, int y) {
    if (mouseDragging) {
        int dx = x - lastMouseX;
        int dy = y - lastMouseY;

        cameraYaw += dx * 0.3f;
        cameraPitch -= dy * 0.3f;

        if (cameraPitch > 89.0f)
            cameraPitch = 89.0f;

        if (cameraPitch < -89.0f)
            cameraPitch = -89.0f;

        lastMouseX = x;
        lastMouseY = y;

        glutPostRedisplay();
    }
}
