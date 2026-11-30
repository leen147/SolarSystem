#pragma once
#include <GL/freeglut.h>

enum PlanetMaterialType {
    MAT_SUN = 0,
    MAT_MERCURY,
    MAT_VENUS,
    MAT_EARTH,
    MAT_MOON,
    MAT_MARS,
    MAT_JUPITER,
    MAT_SATURN,
    MAT_SATURN_RING,
    MAT_URANUS,
    MAT_NEPTUNE
};

void initLighting();

void updateSunLightPosition(float x = 0.0f, float y = 0.0f, float z = 0.0f);

void applyCelestialMaterial(PlanetMaterialType type);

void setCustomMaterial(float ar, float ag, float ab,
    float dr, float dg, float db,
    float sr, float sg, float sb,
    float shininess,
    float er = 0.0f, float eg = 0.0f, float eb = 0.0f);

