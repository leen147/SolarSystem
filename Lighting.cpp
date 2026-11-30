#include "Lighting.h"

void initLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);

    GLfloat globalAmbient[] = { 0.06f, 0.06f, 0.08f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);

    GLfloat lightAmbient[] = { 0.15f, 0.15f, 0.12f, 1.0f };
    GLfloat lightDiffuse[] = { 1.00f, 0.96f, 0.85f, 1.0f };
    GLfloat lightSpecular[] = { 1.00f, 1.00f, 0.95f, 1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);

    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.015f);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.0005f);
}

void updateSunLightPosition(float x, float y, float z) {
    GLfloat lightPos[] = { x, y, z, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
}

void setCustomMaterial(float ar, float ag, float ab,
    float dr, float dg, float db,
    float sr, float sg, float sb,
    float shininess,
    float er, float eg, float eb) {
    GLfloat ambient[] = { ar, ag, ab, 1.0f };
    GLfloat diffuse[] = { dr, dg, db, 1.0f };
    GLfloat specular[] = { sr, sg, sb, 1.0f };
    GLfloat emission[] = { er, eg, eb, 1.0f };

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
}

void applyCelestialMaterial(PlanetMaterialType type) {
    switch (type) {
    case MAT_SUN:
        setCustomMaterial(0.30f, 0.20f, 0.00f,
            1.00f, 0.80f, 0.00f,
            0.20f, 0.20f, 0.00f,
            16.0f,
            1.00f, 0.75f, 0.10f);
        break;
    case MAT_MERCURY:
        setCustomMaterial(0.12f, 0.12f, 0.12f,
            0.60f, 0.60f, 0.60f,
            0.20f, 0.20f, 0.20f,
            16.0f);
        break;
    case MAT_VENUS:
        setCustomMaterial(0.20f, 0.15f, 0.08f,
            0.90f, 0.70f, 0.40f,
            0.60f, 0.55f, 0.40f,
            48.0f);
        break;
    case MAT_EARTH:
        setCustomMaterial(0.05f, 0.15f, 0.35f,
            0.15f, 0.45f, 0.95f,
            0.65f, 0.70f, 0.80f,
            64.0f);
        break;
    case MAT_MOON:
        setCustomMaterial(0.15f, 0.15f, 0.15f,
            0.75f, 0.75f, 0.75f,
            0.10f, 0.10f, 0.10f,
            8.0f);
        break;
    case MAT_MARS:
        setCustomMaterial(0.20f, 0.07f, 0.03f,
            0.90f, 0.30f, 0.10f,
            0.25f, 0.15f, 0.10f,
            16.0f);
        break;
    case MAT_JUPITER:
        setCustomMaterial(0.18f, 0.14f, 0.09f,
            0.80f, 0.60f, 0.40f,
            0.35f, 0.30f, 0.25f,
            32.0f);
        break;
    case MAT_SATURN:
        setCustomMaterial(0.20f, 0.18f, 0.11f,
            0.90f, 0.80f, 0.50f,
            0.40f, 0.38f, 0.28f,
            32.0f);
        break;
    case MAT_SATURN_RING:
        setCustomMaterial(0.18f, 0.16f, 0.12f,
            0.75f, 0.65f, 0.48f,
            0.35f, 0.32f, 0.25f,
            24.0f);
        break;
    case MAT_URANUS:
        setCustomMaterial(0.08f, 0.20f, 0.20f,
            0.40f, 0.90f, 0.90f,
            0.45f, 0.55f, 0.55f,
            40.0f);
        break;
    case MAT_NEPTUNE:
        setCustomMaterial(0.05f, 0.08f, 0.22f,
            0.20f, 0.30f, 0.90f,
            0.45f, 0.50f, 0.70f,
            40.0f);
        break;
    }
}
