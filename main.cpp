#include <GL/freeglut.h>
#include <cstdlib>

#include "Geometry.h"
#include "Camera.h"
#include "Lighting.h"
#include "PlaneMotion.h"
#include "background.h"

int windowWidth = 1000;
int windowHeight = 700;

int previousTime = 0;

void initializeOpenGL()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);

    glShadeModel(GL_SMOOTH);

    glClearColor(0.0f, 0.0f, 0.02f, 1.0f);

    initLighting();
    setupCamera();

    Background::BackgroundConfig config;

    config.numStars = 2500;
    config.starRadius = 400.0f;
    config.numAsteroids = 900;

    config.beltInner = 8.1f;
    config.beltOuter = 9.4f;
    config.beltThickness = 0.45f;
    config.beltSpeed = 6.0f;

    config.preferFiles = false;

    Background::initBackground(config);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    applyCamera(windowWidth, windowHeight);

    Background::drawStars();

    updateSunLightPosition(0.0f, 0.0f, 0.0f);

    glPushMatrix();

    applyCelestialMaterial(MAT_SUN);

    Background::bindPlanetTexture(Background::TEX_SUN);

    drawSphere(1.5f, 48, 24);

    Background::unbindTexture();

    glPopMatrix();

    drawSolarSystem();

    Background::drawAsteroidBelt();

    glutSwapBuffers();
}

void reshape(int width, int height)
{
    windowWidth = width;
    windowHeight = (height > 0) ? height : 1;

    glViewport(0, 0, windowWidth, windowHeight);
}

void timer(int value)
{
    int currentTime = glutGet(GLUT_ELAPSED_TIME);

    float deltaTime =
        (currentTime - previousTime) / 1000.0f;

    previousTime = currentTime;

    updateMotion(deltaTime);

    glutPostRedisplay();

    glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int x, int y)
{
    if (key == 27)
    {
        Background::shutdownBackground();
        std::exit(0);
    }

    cameraKeyboard(key, x, y);
}

int main(int argcount, char** argvalues)
{
    glutInit(&argcount, argvalues);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH
    );

    glutInitWindowSize(windowWidth, windowHeight);

    glutCreateWindow("CS341 - Solar System ");

    initializeOpenGL();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(cameraSpecialKeys);
    glutMouseFunc(cameraMouse);
    glutMotionFunc(cameraMotion);

    previousTime = glutGet(GLUT_ELAPSED_TIME);

    glutTimerFunc(16, timer, 0);

    glutMainLoop();

    return 0;
}