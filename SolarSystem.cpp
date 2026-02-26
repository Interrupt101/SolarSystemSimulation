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
#include "constants.h"

static bool  paused = false;
static float timeScale = 1.0f;

// Camera
static float camRotX = 25.0f;
static float camRotY = 0.0f;
static float camDist = 60.0f;
static int   mouseX = 0, mouseY = 0;
static bool  mouseDown = false;

static void drawHUD(int w, int h) {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, w, 0, h);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    char buf[128];

    // Title
    glColor3f(1.0f, 0.9f, 0.3f);
    glRasterPos2i(10, h - 20);
    const char* title = "Solar System Simulation";
    for (const char* c = title; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

    // Status
    glColor3f(0.8f, 0.8f, 0.8f);
    snprintf(buf, sizeof(buf), "Speed: %.1fx  |  %s  |  Orbits: %s  |  Labels: %s",
        timeScale, paused ? "PAUSED" : "Running",
        showOrbits ? "ON" : "OFF", showLabels ? "ON" : "OFF");
    glRasterPos2i(10, h - 42);
    for (const char* c = buf; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);

    // Controls
    glColor3f(0.55f, 0.55f, 0.65f);
    const char* ctrl[] = {
        "Controls: Drag=Rotate  Scroll=Zoom  +/-=Speed  SPACE=Pause  O=Orbits  L=Labels  Q=Quit"
    };
    glRasterPos2i(10, 10);
    for (const char* c = ctrl[0]; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

static int   windowWidth = 1280;
static int   windowHeight = 720;
static float totalTime = 0.0f; // seconds elapsed (simulation)

static void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Camera
    glTranslatef(0.0f, 0.0f, -camDist);
    glRotatef(camRotX, 1.0f, 0.0f, 0.0f);
    glRotatef(camRotY, 0.0f, 1.0f, 0.0f);

    glDisable(GL_LIGHTING);
    glPointSize(1.5f);
    glBegin(GL_POINTS);
    for (auto& s : stars) {
        float brightness = 0.5f + 0.5f * (s.z / 500.0f + 0.5f);
        brightness = brightness < 0.3f ? 0.3f : (brightness > 1.0f ? 1.0f : brightness);
        glColor3f(brightness, brightness, brightness);
        glVertex3f(s.x, s.y, s.z);
    }
    glEnd();
    glEnable(GL_LIGHTING);

    drawSunGlow(planets[0].radius);

    for (auto& p : planets) {
        float rotAngle = fmod(totalTime * p.rotationSpeed, 360.0f);
        drawPlanet(p, rotAngle);
    }

    drawHUD(windowWidth, windowHeight);
    drawPlanetInfoPanel(windowWidth, windowHeight);
    glutSwapBuffers();
}

static int  lastTime = 0;

static void update(int) {
    glutTimerFunc(16, update, 0); // ~60 fps

    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = (now - lastTime) * 0.001f;  // seconds
    lastTime = now;

    if (!paused) {
        float simDt = dt * timeScale;
        totalTime += simDt;

        for (auto& p : planets) {
            if (p.orbitRadius > 0.0f)
                p.angle = fmod(p.angle + p.orbitSpeed * simDt, 360.0f);

            for (auto& m : p.moons)
                m.angle = fmod(m.angle + m.orbitSpeed * simDt, 360.0f);
        }
    }
    glutPostRedisplay();
}

static void reshape(int w, int h) {
    windowWidth = w;
    windowHeight = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 0.5, 2000.0);
    glMatrixMode(GL_MODELVIEW);
}

static void keyboard(unsigned char key, int, int) {
    switch (key) {
    case 'q': case 'Q': case 27: exit(0); break;
    case ' ': paused = !paused; break;
    case 'o': case 'O': showOrbits = !showOrbits; break;
    case 'l': case 'L': showLabels = !showLabels; break;
    case '+': case '=': timeScale = (timeScale < 50.0f) ? timeScale * 1.25f : timeScale; break;
    case '-': case '_': timeScale = (timeScale > 0.05f) ? timeScale / 1.25f : timeScale; break;
    case '1': selectedPlanet = 0; break;
    case '2': selectedPlanet = 1; break;
    case '3': selectedPlanet = 2; break;
    case '4': selectedPlanet = 3; break;
    case '5': selectedPlanet = 4; break;
    case '6': selectedPlanet = 5; break;
    case '7': selectedPlanet = 6; break;
    case '8': selectedPlanet = 7; break;
    case '9': selectedPlanet = 8; break;
    }
}

static void mouseButton(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        mouseDown = (state == GLUT_DOWN);
        mouseX = x; mouseY = y;
    }
    // Scroll wheel zoom
    if (button == 3) camDist = (camDist > 5.0f) ? camDist - 2.0f : camDist;
    if (button == 4) camDist = (camDist < 200.0f) ? camDist + 2.0f : camDist;
}

static void mouseMotion(int x, int y) {
    if (mouseDown) {
        camRotY += (x - mouseX) * 0.5f;
        camRotX += (y - mouseY) * 0.5f;
        if (camRotX > 89.0f) camRotX = 89.0f;
        if (camRotX < -89.0f) camRotX = -89.0f;
    }
    mouseX = x; mouseY = y;
}

static void initGL() {
    glClearColor(0.0f, 0.0f, 0.05f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);

    // Light at origin (Sun)
    float lpos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float lamb[4] = { 0.05f, 0.05f, 0.05f, 1.0f };
    float ldiff[4] = { 1.0f, 0.95f, 0.8f, 1.0f };
    float lspec[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    float latt = 0.0f; // no attenuation at this scale
    glLightfv(GL_LIGHT0, GL_POSITION, lpos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lamb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, ldiff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lspec);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, latt);

    // Load texture
    quadric = gluNewQuadric();
    gluQuadricNormals(quadric, GLU_SMOOTH);
    gluQuadricTexture(quadric, GL_FALSE);

    LoadTextures::LoadAllPlanetTextures();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Solar System Simulation");

    initGL();
    initPlanets();
    initStars(2000);

    lastTime = glutGet(GLUT_ELAPSED_TIME);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouseButton);
    glutMotionFunc(mouseMotion);
    glutTimerFunc(16, update, 0);

    printf("=== Solar System Simulation ===\n");
    printf("Controls:\n");
    printf("  Left-drag        : Rotate camera\n");
    printf("  Scroll wheel     : Zoom in/out\n");
    printf("  + / -            : Speed up / slow down\n");
    printf("  SPACE            : Pause / Resume\n");
    printf("  O                : Toggle orbit rings\n");
    printf("  L                : Toggle labels\n");
    printf("  Q / ESC          : Quit\n\n");

    glutMainLoop();

    gluDeleteQuadric(quadric);
    return 0;
}