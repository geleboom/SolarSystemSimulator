#include "Lighting.h"

#include <GL/glew.h>

void Lighting::initialize() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

    const GLfloat sunAmbient[] = {0.06f, 0.05f, 0.04f, 1.0f};
    const GLfloat sunDiffuse[] = {1.0f, 0.91f, 0.77f, 1.0f};
    const GLfloat sunSpecular[] = {1.0f, 0.95f, 0.86f, 1.0f};
    glLightfv(GL_LIGHT0, GL_AMBIENT, sunAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, sunDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, sunSpecular);
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.7f);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.018f);

    const GLfloat fillDirection[] = {-0.25f, 0.45f, 0.35f, 0.0f};
    const GLfloat fillDiffuse[] = {0.13f, 0.17f, 0.23f, 1.0f};
    glLightfv(GL_LIGHT1, GL_POSITION, fillDirection);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, fillDiffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, fillDiffuse);
}

void Lighting::setShading(bool smooth) {
    glShadeModel(smooth ? GL_SMOOTH : GL_FLAT);
}

void Lighting::setPlanetMaterial() {
    const GLfloat ambient[] = {0.24f, 0.24f, 0.24f, 1.0f};
    const GLfloat diffuse[] = {0.92f, 0.92f, 0.92f, 1.0f};
    const GLfloat specular[] = {0.36f, 0.36f, 0.36f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 38.0f);
}
