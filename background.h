// =============================================================
//  background.h  -  CS341 Computer Graphics  (Solar System Project)
//  Member 6: Background & Effects
//    1) Starfield        (twinkling stars around the whole scene)
//    2) Textures         (procedural by default, or load .bmp files)
//    3) Asteroid belt    (hundreds of orbiting, spinning rocks)
//
//  Library: C++ + OpenGL + GLUT (fixed-function pipeline) + GLU
// =============================================================
#ifndef BACKGROUND_H
#define BACKGROUND_H

#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#include <GLUT/glut.h>
#else
#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#endif

// Older Windows gl.h (OpenGL 1.1) does not define this constant
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

namespace Background {

    // ---- All textures available in the project -------------------
    enum PlanetTexture {
        TEX_SUN = 0,
        TEX_MERCURY,
        TEX_VENUS,
        TEX_EARTH,
        TEX_MOON,
        TEX_MARS,
        TEX_JUPITER,
        TEX_SATURN,
        TEX_SATURN_RING,   // RGBA strip, see "ring texture coordinates" below
        TEX_URANUS,
        TEX_NEPTUNE,
        TEX_ASTEROID,
        TEX_COUNT
    };

    // ---- Settings (change them before calling initBackground) ----
    struct BackgroundConfig {
        // Stars
        int   numStars;        // total number of stars
        float starRadius;      // distance of the star sphere (MUST be < zFar)

        // Asteroid belt (units = your scene units; put it between Mars and Jupiter)
        int   numAsteroids;
        float beltInner;       // inner radius of the belt
        float beltOuter;       // outer radius of the belt
        float beltThickness;   // max height above/below the orbital plane
        float beltSpeed;       // orbit speed (degrees/second) at the inner edge
        float asteroidMinSize; // smallest rock radius
        float asteroidMaxSize; // largest rock radius

        // Textures
        bool        preferFiles; // true: try to load "<textureDir>/<name>.bmp" first
        const char* textureDir;  // folder that contains the .bmp files

        // Texture orientation of the sphere code:
        //   true  -> t = 0 at the NORTH pole (the team's drawSphere(): i / stacks)
        //   false -> t = 0 at the SOUTH pole (gluSphere with gluQuadricTexture)
        bool        textureNorthAtT0;

        BackgroundConfig()
            : numStars(2500), starRadius(400.0f),
            numAsteroids(900), beltInner(23.0f), beltOuter(29.0f),
            beltThickness(0.6f), beltSpeed(6.0f),
            asteroidMinSize(0.04f), asteroidMaxSize(0.16f),
            preferFiles(true), textureDir("textures"),
            textureNorthAtT0(true) {}
    };

    // Call ONCE after glutCreateWindow() (needs an OpenGL context).
    void initBackground(const BackgroundConfig& cfg = BackgroundConfig());

    // Call FIRST every frame, right after glClear() and gluLookAt().
    // (camX, camY, camZ) = camera position, so the stars follow the camera
    // and always look infinitely far away.
    // timeSec < 0  ->  the module reads the time from GLUT by itself.
    void drawStars(float camX, float camY, float camZ, float timeSec = -1.0f);

    // Same, but WITHOUT camera arguments: the camera position is read from the
    // current modelview matrix. Call it right after gluLookAt() (before any
    // glTranslatef/glRotatef of the scene).
    void drawStars(float timeSec = -1.0f);

    // Call every frame after the planets (it sets its own material/texture).
    // The belt is centred on the origin (the Sun) in the XZ plane.
    void drawAsteroidBelt(float timeSec = -1.0f);

    // ---- Textures -------------------------------------------------
    // Returns the OpenGL texture id (created on first use and cached).
    GLuint getTexture(PlanetTexture t);

    // Shortcut: glEnable(GL_TEXTURE_2D) + bind + GL_MODULATE
    // (MODULATE keeps the lighting visible on top of the texture).
    void bindPlanetTexture(PlanetTexture t);

    // Shortcut: glDisable(GL_TEXTURE_2D)
    void unbindTexture();

    // Call when the program exits (optional).
    void shutdownBackground();

} // namespace Background

/* ---------------------------------------------------------------
   HOW TO MAP THE TEXTURES (tell Member 2 who writes drawSphere)
   ---------------------------------------------------------------
   Planet textures (equirectangular):
       s = longitude / 360        (0 .. 1 around the planet)
       t = 0 at the SOUTH pole, 1 at the NORTH pole
   gluSphere + gluQuadricTexture(q, GL_TRUE) already follows this,
   but its poles are on the Z axis, so use glRotatef(-90,1,0,0)
   before gluSphere to make the planet's north pole point to +Y.

   Ring texture coordinates (TEX_SATURN_RING):
       s = 0 at the INNER edge of the ring, 1 at the OUTER edge
       t = anything (the texture has the same colour along t)
   Enable GL_BLEND (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA) to see the gaps.
   --------------------------------------------------------------- */

#endif // BACKGROUND_H

