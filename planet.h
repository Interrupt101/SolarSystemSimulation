#pragma once
#include <vector>
#include "constants.h"

struct Ring {
    float innerRadius, outerRadius;
    float r, g, b, a;
};

struct Planet {
    const char* name;
    float radius, orbitRadius, orbitSpeed, rotationSpeed;
    float r, g, b, angle, tilt;
    bool hasRing;
    Ring ring;

    double realMass, realDiameter, gravity, realDistance;

    struct Moon {
        const char* name;
        float radius, orbitRadius, orbitSpeed;
        float r, g, b, angle;
    };
    std::vector<Moon> moons;
};

struct Star { float x, y, z; };

void initPlanets();
void initStars(int count = 2000);
void drawPlanetInfoPanel(int w, int h);
void setMaterial(float r, float g, float b, bool emissive = false);
void drawSunGlow(float radius);
void drawPlanet(Planet& p, float rotationAngle);
void drawLabel(float x, float y, float z, const char* text,
    float cr = 1.f, float cg = 1.f, float cb = 1.f);
void drawOrbit(float radius);
void drawRing(const Ring& ring);

extern std::vector<Planet> planets;
extern std::vector<Star> stars;
extern int selectedPlanet;
extern GLUquadric* quadric;
extern bool  showOrbits;
extern bool  showLabels;