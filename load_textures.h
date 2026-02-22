#pragma once
#include <GL/glut.h>

extern GLuint earthTextureID;
extern GLuint venusTextureID;
extern GLuint marsTextureID;
extern GLuint jupiterTextureID;
extern GLuint saturnTextureID;
extern GLuint uranusTextureID;
extern GLuint neptuneTextureID;
extern GLuint sunTextureID;

class LoadTextures {
public:
    static void LoadAllPlanetTextures();
};