#include <GL/freeglut.h>
#include <cmath>
#include "PlaneMotion.h"
#include "Geometry.h"

const float PI = 3.14159265f;


namespace {
    Planet mercury = { 3.0f, 0.30f, 24.0f, 40.0f, 0.0f, 0.0f };
    Planet venus = { 4.5f, 0.50f, 18.0f, 25.0f, 0.0f, 0.0f };
    Planet earth = { 6.0f, 0.60f, 14.0f, 50.0f, 0.0f, 0.0f };
    Planet mars = { 7.5f, 0.40f, 11.0f, 45.0f, 0.0f, 0.0f };
    Planet jupiter = { 10.0f, 1.20f, 8.0f, 65.0f, 0.0f, 0.0f };
    Planet saturn = { 13.0f, 1.00f, 6.0f, 55.0f, 0.0f, 0.0f };
    Planet uranus = { 16.0f, 0.80f, 4.5f, 35.0f, 0.0f, 0.0f };
    Planet neptune = { 19.0f, 0.80f, 3.0f, 30.0f, 0.0f, 0.0f };
    float moonAngle = 0.0f;
    const float moonSpeed = 75.0f;

    void updatePlanet(Planet& p, float deltaTime) {
        p.orbitAngle = std::fmod(p.orbitAngle + p.orbitSpeed * deltaTime, 360.0f);
        p.rotationAngle = std::fmod(p.rotationAngle + p.rotationSpeed * deltaTime, 360.0f);
    }

    void drawPlanet(const Planet& p, bool hasRings = false) {
        glPushMatrix();
        glRotatef(p.orbitAngle, 0.0f, 1.0f, 0.0f);
        glTranslatef(p.distance, 0.0f, 0.0f);
        glRotatef(p.rotationAngle, 0.0f, 1.0f, 0.0f);
        drawSphere(p.size);
        if (hasRings) {

            drawRing(p.size * 1.35f, p.size * 2.1f);
        }
        glPopMatrix();
    }

    void drawEarthAndMoon() {
        glPushMatrix();
        glRotatef(earth.orbitAngle, 0.0f, 1.0f, 0.0f);
        glTranslatef(earth.distance, 0.0f, 0.0f);

        glPushMatrix();
        glRotatef(earth.rotationAngle, 0.0f, 1.0f, 0.0f);
        glColor3f(0.1f, 0.4f, 1.0f); // Earth
        drawSphere(earth.size);
        glPopMatrix();

        glPushMatrix();
        glRotatef(moonAngle, 0.0f, 1.0f, 0.0f);
        glTranslatef(1.2f, 0.0f, 0.0f);
        glColor3f(0.8f, 0.8f, 0.8f); // Moon
        drawSphere(0.15f);
        glPopMatrix();
        glPopMatrix();
    }
}

void updateMotion(float deltaTime) {
    if (deltaTime <= 0.0f) return;
    updatePlanet(mercury, deltaTime);
    updatePlanet(venus, deltaTime);
    updatePlanet(earth, deltaTime);
    updatePlanet(mars, deltaTime);
    updatePlanet(jupiter, deltaTime);
    updatePlanet(saturn, deltaTime);
    updatePlanet(uranus, deltaTime);
    updatePlanet(neptune, deltaTime);
    moonAngle = std::fmod(moonAngle + moonSpeed * deltaTime, 360.0f);
}

void drawSolarSystem() {

    const Planet* planets[] = { &mercury, &venus, &earth, &mars,
                               &jupiter, &saturn, &uranus, &neptune };

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.45f, 0.45f, 0.45f);
    for (const Planet* p : planets) drawOrbit(p->distance);
    glPopAttrib();

    glDisable(GL_LIGHTING);
    glColor3f(0.6f, 0.6f, 0.6f); // Mercury
    drawPlanet(mercury);
    glColor3f(10.9f, 0.7f, 0.4f); // Venus
    drawPlanet(venus);
    drawEarthAndMoon();
    glColor3f(0.9f, 0.3f, 0.1f); // Mars
    drawPlanet(mars);
    glColor3f(0.8f, 0.6f, 0.4f); // Jupiter
    drawPlanet(jupiter);
    glColor3f(0.9f, 0.8f, 0.5f); // Saturn
    drawPlanet(saturn, true);
    glColor3f(0.4f, 0.9f, 0.9f); // Uranus
    drawPlanet(uranus);
    glColor3f(0.2f, 0.3f, 0.9f); // Neptune
    drawPlanet(neptune);
    glEnable(GL_LIGHTING);
}





