// #pragma once
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <cmath>
#include <cstring>
#include <string>
#include <vector>
#include <cstdio>
#include "load_textures.h"
#include "planet.h"

std::vector<Planet> planets;
std::vector<Star> stars;
int selectedPlanet = -1;
GLUquadric* quadric = nullptr;
bool showOrbits = true;
bool showLabels = true;

void initPlanets() {
    {
        Planet p{};
        p.name = "Sun";
        p.radius = 3.5f;
        p.orbitRadius = 0.0f;
        p.orbitSpeed = 0.0f;
        p.rotationSpeed = 5.0f;
        p.r = 1.0f; p.g = 0.9f; p.b = 0.2f;
        p.angle = 0.0f; p.tilt = 7.25f; p.hasRing = false;
        p.realMass = 1989000;
        p.realDiameter = 1391400;
        p.gravity = 274.0;
        p.realDistance = 0;
        planets.push_back(p);
    }
    {
        Planet p{};
        p.name = "Mercury"; // عطارد
        p.radius = 0.38f;
        p.orbitRadius = 7.0f;
        p.orbitSpeed = 47.87f;
        p.rotationSpeed = 3.0f;
        p.r = 0.7f; p.g = 0.7f; p.b = 0.7f;
        p.angle = 30.0f; p.tilt = 0.03f; p.hasRing = false;
        p.realMass = 0.330;       // 10^24 kg
        p.realDiameter = 4879;    // km
        p.gravity = 3.7;          // m/s²
        p.realDistance = 57.9;    // million km

        planets.push_back(p);
    }
    {
        Planet p{};
        p.name = "Venus"; // الزهرة
        p.radius = 0.95f;
        p.orbitRadius = 10.0f;
        p.orbitSpeed = 35.02f;
        p.rotationSpeed = -2.0f; // retrograde
        p.r = 0.9f; p.g = 0.75f; p.b = 0.4f;
        p.angle = 120.0f; p.tilt = 177.36f; p.hasRing = false;
        p.realMass = 4.87;
        p.realDiameter = 12104;
        p.gravity = 8.87;
        p.realDistance = 108.2;

        planets.push_back(p);
    }
    {
        Planet p{};
        p.name = "Earth";
        p.radius = 1.0f;
        p.orbitRadius = 14.0f;
        p.orbitSpeed = 29.78f;
        p.rotationSpeed = 20.0f;
        p.r = 0.2f; p.g = 0.5f; p.b = 1.0f;
        p.angle = 210.0f; p.tilt = 23.44f; p.hasRing = false;

        p.realMass = 5.97;
        p.realDiameter = 12742;
        p.gravity = 9.81;
        p.realDistance = 149.6;

        Planet::Moon moon{};
        moon.name = "Moon"; moon.radius = 0.27f;
        moon.orbitRadius = 2.2f; moon.orbitSpeed = 120.0f;
        moon.r = 0.8f; moon.g = 0.8f; moon.b = 0.8f;
        moon.angle = 0.0f;
        p.moons.push_back(moon);

        planets.push_back(p);
    }
    // Mars + 2 moons
    {
        Planet p{};
        p.name = "Mars"; // المريخ
        p.radius = 0.53f;
        p.orbitRadius = 19.0f;
        p.orbitSpeed = 24.13f;
        p.rotationSpeed = 19.4f;
        p.r = 0.8f; p.g = 0.3f; p.b = 0.1f;
        p.angle = 60.0f; p.tilt = 25.19f; p.hasRing = false;
        p.realMass = 0.642;
        p.realDiameter = 6779;
        p.gravity = 3.71;
        p.realDistance = 227.9;

        Planet::Moon phobos{};
        phobos.name = "Phobos"; phobos.radius = 0.08f;
        phobos.orbitRadius = 1.2f; phobos.orbitSpeed = 460.0f;
        phobos.r = 0.6f; phobos.g = 0.5f; phobos.b = 0.4f;
        phobos.angle = 0.0f;
        p.moons.push_back(phobos);

        Planet::Moon deimos{};
        deimos.name = "Deimos"; deimos.radius = 0.06f;
        deimos.orbitRadius = 1.8f; deimos.orbitSpeed = 190.0f;
        deimos.r = 0.65f; deimos.g = 0.55f; deimos.b = 0.45f;
        deimos.angle = 90.0f;
        p.moons.push_back(deimos);

        planets.push_back(p);
    }
    // Jupiter + 4 Galilean moons
    {
        Planet p{};
        p.name = "Jupiter"; // المشتري
        p.radius = 2.5f;
        p.orbitRadius = 28.0f;
        p.orbitSpeed = 13.07f;
        p.rotationSpeed = 45.0f;
        p.r = 0.85f; p.g = 0.7f; p.b = 0.5f;
        p.angle = 160.0f; p.tilt = 3.13f; p.hasRing = false;
        p.realMass = 1898;
        p.realDiameter = 139820;
        p.gravity = 24.79;
        p.realDistance = 778.5;

        const char* moonNames[] = { "Io","Europa","Ganymede","Callisto" };
        float mR[] = { 0.28f,0.25f,0.41f,0.38f };
        float mOrb[] = { 3.2f,4.0f,5.2f,7.0f };
        float mSpd[] = { 400.f,200.f,100.f,48.f };
        float mAng[] = { 0.f,60.f,120.f,200.f };
        float colR[] = { 0.9f,0.8f,0.6f,0.5f };
        float colG[] = { 0.7f,0.85f,0.6f,0.5f };
        float colB[] = { 0.2f,0.9f,0.5f,0.45f };

        for (int i = 0; i < 4; i++) {
            Planet::Moon m{};
            m.name = moonNames[i]; m.radius = mR[i];
            m.orbitRadius = mOrb[i]; m.orbitSpeed = mSpd[i];
            m.r = colR[i]; m.g = colG[i]; m.b = colB[i];
            m.angle = mAng[i];
            p.moons.push_back(m);
        }
        planets.push_back(p);
    }
    // Saturn + rings + Titan
    {
        Planet p{};
        p.name = "Saturn"; // زحل
        p.radius = 2.1f;
        p.orbitRadius = 38.0f;
        p.orbitSpeed = 9.68f;
        p.rotationSpeed = 38.0f;
        p.r = 0.9f; p.g = 0.85f; p.b = 0.6f;
        p.angle = 280.0f; p.tilt = 26.73f;
        p.hasRing = true;
        p.ring = { 2.8f, 5.0f, 0.9f, 0.8f, 0.5f, 0.5f };
        p.realMass = 568;
        p.realDiameter = 116460;
        p.gravity = 10.44;
        p.realDistance = 1434;

        Planet::Moon titan{};
        titan.name = "Titan"; titan.radius = 0.4f;
        titan.orbitRadius = 6.0f; titan.orbitSpeed = 60.0f;
        titan.r = 0.85f; titan.g = 0.7f; titan.b = 0.3f;
        titan.angle = 0.0f;
        p.moons.push_back(titan);

        planets.push_back(p);
    }
    // Uranus + rings
    {
        Planet p{};
        p.name = "Uranus"; // أورانوس
        p.radius = 1.6f;
        p.orbitRadius = 47.0f;
        p.orbitSpeed = 6.81f;
        p.rotationSpeed = -25.0f;
        p.r = 0.5f; p.g = 0.85f; p.b = 0.9f;
        p.angle = 40.0f; p.tilt = 97.77f;
        p.hasRing = true;
        p.ring = { 2.2f, 3.2f, 0.6f, 0.8f, 0.85f, 0.35f };
        p.realMass = 86.8;
        p.realDiameter = 50724;
        p.gravity = 8.69;
        p.realDistance = 2871;

        planets.push_back(p);
    }
    // Neptune
    {
        Planet p{};
        p.name = "Neptune";
        p.radius = 1.5f;
        p.orbitRadius = 55.0f;
        p.orbitSpeed = 5.43f;
        p.rotationSpeed = 23.0f;
        p.r = 0.2f; p.g = 0.3f; p.b = 0.9f;
        p.angle = 320.0f; p.tilt = 28.32f; p.hasRing = false;
        p.realMass = 102;
        p.realDiameter = 49244;
        p.gravity = 11.15;
        p.realDistance = 4495;
        planets.push_back(p);
    }
}

void initStars(int count) {
    srand(42);
    for (int i = 0; i < count; i++) {
        float theta = ((float)rand() / RAND_MAX) * 2.0f * (float)PI;
        float phi = ((float)rand() / RAND_MAX) * (float)PI;
        float r = 300.0f + ((float)rand() / RAND_MAX) * 200.0f;
        stars.push_back({ r * sinf(phi) * cosf(theta),
                           r * sinf(phi) * sinf(theta),
                           r * cosf(phi) });
    }
}

void drawPlanetInfoPanel(int w, int h) {
    if (selectedPlanet < 0 || selectedPlanet >= planets.size())
        return;

    Planet& p = planets[selectedPlanet];

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, w, 0, h);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    int x = w - 300;
    int y = h - 80;

    char buffer[256];

    glColor3f(0.9f, 0.9f, 1.0f);

    snprintf(buffer, sizeof(buffer), "Selected: %s", p.name);
    glRasterPos2i(x, y);
    for (char* c = buffer; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

    y -= 30;

    snprintf(buffer, sizeof(buffer), "Mass: %.3f x10^24 kg", p.realMass);
    glRasterPos2i(x, y);
    for (char* c = buffer; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);

    y -= 20;

    snprintf(buffer, sizeof(buffer), "Diameter: %.0f km", p.realDiameter);
    glRasterPos2i(x, y);
    for (char* c = buffer; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);

    y -= 20;

    snprintf(buffer, sizeof(buffer), "Gravity: %.2f m/s^2", p.gravity);
    glRasterPos2i(x, y);
    for (char* c = buffer; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);

    y -= 20;

    snprintf(buffer, sizeof(buffer), "Distance from Sun: %.1f million km", p.realDistance);
    glRasterPos2i(x, y);
    for (char* c = buffer; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);

    y -= 20;

    snprintf(buffer, sizeof(buffer), "Number of Moons: %lu", p.moons.size());
    glRasterPos2i(x, y);
    for (char* c = buffer; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void setMaterial(float r, float g, float b, bool emissive) {
    float diff[4] = { r, g, b, 1.0f };
    float ambi[4] = { r * 0.3f, g * 0.3f, b * 0.3f, 1.0f };
    float spec[4] = { 0.3f, 0.3f, 0.3f, 1.0f };
    float emis[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    if (emissive) { emis[0] = r; emis[1] = g; emis[2] = b; }
    glMaterialfv(GL_FRONT, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT, GL_AMBIENT, ambi);
    glMaterialfv(GL_FRONT, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT, GL_EMISSION, emis);
    glMaterialf(GL_FRONT, GL_SHININESS, 30.0f);
}

void drawPlanet(Planet& p, float rotationAngle) {
    // Orbit
    if (showOrbits && p.orbitRadius > 0.0f)
        drawOrbit(p.orbitRadius);

    // Move to planet position
    float px = cosf((float)(p.angle * DEG2RAD)) * p.orbitRadius;
    float pz = sinf((float)(p.angle * DEG2RAD)) * p.orbitRadius;

    glPushMatrix();
    glTranslatef(px, 0.0f, pz);

    // Label
    if (showLabels)
        drawLabel(0.0f, p.radius * 1.6f, 0.0f, p.name,
            p.r * 0.9f + 0.1f, p.g * 0.9f + 0.1f, p.b * 0.9f + 0.1f);

    // Axial tilt + self-rotation
    glRotatef(p.tilt, 0.0f, 0.0f, 1.0f);
    glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);

    bool isSun = (p.orbitRadius == 0.0f);
    setMaterial(p.r, p.g, p.b, isSun);

    // Enable texture if available
    GLuint texID = 0;

    if (strcmp(p.name, "Earth") == 0) texID = earthTextureID;
    else if (strcmp(p.name, "Venus") == 0) texID = venusTextureID;
    else if (strcmp(p.name, "Mars") == 0) texID = marsTextureID;
    else if (strcmp(p.name, "Jupiter") == 0) texID = jupiterTextureID;
    else if (strcmp(p.name, "Saturn") == 0) texID = saturnTextureID;
    else if (strcmp(p.name, "Uranus") == 0) texID = uranusTextureID;
    else if (strcmp(p.name, "Neptune") == 0) texID = neptuneTextureID;
    else if (strcmp(p.name, "Sun") == 0) texID = sunTextureID;

    if (texID != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texID);
        gluQuadricTexture(quadric, GL_TRUE);
    }
    else {
        gluQuadricTexture(quadric, GL_FALSE);
    }
    gluSphere(quadric, p.radius, 48, 48);
    // Draw the sphere
    if (texID != 0) {
        glDisable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    gluQuadricTexture(quadric, GL_FALSE);

    glDisable(texID);


    // Rings
    if (p.hasRing) {
        glRotatef(-rotationAngle, 0.0f, 1.0f, 0.0f); // undo rotation for rings
        drawRing(p.ring);
    }

    glPopMatrix();

    // Moons
    glPushMatrix();
    glTranslatef(px, 0.0f, pz);
    for (auto& moon : p.moons) {
        if (showOrbits) drawOrbit(moon.orbitRadius);

        float mx = cosf((float)(moon.angle * DEG2RAD)) * moon.orbitRadius;
        float mz = sinf((float)(moon.angle * DEG2RAD)) * moon.orbitRadius;
        glPushMatrix();
        glTranslatef(mx, 0.0f, mz);
        if (showLabels)
            drawLabel(0.0f, moon.radius * 1.8f, 0.0f, moon.name,
                0.7f, 0.7f, 0.7f);
        setMaterial(moon.r, moon.g, moon.b, false);
        gluSphere(quadric, moon.radius, 20, 20);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawSunGlow(float radius) {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);

    const int layers = 4;
    for (int i = 1; i <= layers; i++) {
        float r = radius * (1.0f + i * 0.5f);
        float a = 0.08f / i;
        glColor4f(1.0f, 0.7f + (0.3f / i), 0.1f, a);
        gluSphere(quadric, r, 32, 32);
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}
void drawLabel(float x, float y, float z, const char* text,
    float cr, float cg, float cb)
{
    glDisable(GL_LIGHTING);
    glColor3f(cr, cg, cb);
    glRasterPos3f(x, y, z);
    for (const char* c = text; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    glEnable(GL_LIGHTING);
}

void drawOrbit(float radius) {
    glDisable(GL_LIGHTING);
    glColor4f(0.5f, 0.5f, 0.6f, 0.35f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 180; i++) {
        float a = (float)i * 2.0f * (float)PI / 180.0f;
        glVertex3f(cosf(a) * radius, 0.0f, sinf(a) * radius);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void drawRing(const Ring& ring) {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(ring.r, ring.g, ring.b, ring.a);

    const int segments = 128;
    // Draw as a triangle strip between inner and outer radius
    glBegin(GL_TRIANGLE_STRIP);
    for (int i = 0; i <= segments; i++) {
        float a = (float)i * 2.0f * (float)PI / segments;
        float ca = cosf(a), sa = sinf(a);
        glVertex3f(ca * ring.outerRadius, 0.0f, sa * ring.outerRadius);
        glVertex3f(ca * ring.innerRadius, 0.0f, sa * ring.innerRadius);
    }
    glEnd();
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}