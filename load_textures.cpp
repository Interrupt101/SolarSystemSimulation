#include "load_textures.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

GLuint earthTextureID = 0;
GLuint venusTextureID = 0;
GLuint marsTextureID = 0;
GLuint jupiterTextureID = 0;
GLuint saturnTextureID = 0;
GLuint uranusTextureID = 0;
GLuint neptuneTextureID = 0;
GLuint sunTextureID = 0;

static GLuint LoadTextureFromFile(const char* path) {
    int width, height, nrChannels;
    unsigned char* data = stbi_load(path, &width, &height, &nrChannels, 0);
    if (!data) {
        printf("Failed to load texture: %s\n", path);
        return 0;
    }

    GLuint texID;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    GLenum format = (nrChannels == 3) ? GL_RGB : GL_RGBA;
    gluBuild2DMipmaps(GL_TEXTURE_2D, (format == GL_RGBA) ? 4 : 3,
        width, height, format, GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);
    return texID;
}

// Load all textures
void LoadTextures::LoadAllPlanetTextures() {
    earthTextureID = LoadTextureFromFile("textures/earth.jpg");
    venusTextureID = LoadTextureFromFile("textures/venus.jpg");
    marsTextureID = LoadTextureFromFile("textures/mars.jpg");
    jupiterTextureID = LoadTextureFromFile("textures/jupiter.jpg");
    saturnTextureID = LoadTextureFromFile("textures/saturn.jpg");
    uranusTextureID = LoadTextureFromFile("textures/uranus.jpg");
    neptuneTextureID = LoadTextureFromFile("textures/neptune.jpg");
    sunTextureID = LoadTextureFromFile("textures/sun.jpg");
}