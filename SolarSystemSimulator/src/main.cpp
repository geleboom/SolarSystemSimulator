#include "Interface.h"
#include "Lighting.h"
#include "SolarSystem.h"

#include <GL/glew.h>
#include <GL/freeglut.h>
#include <cstdlib>

namespace {
constexpr int InitialWidth = 1440;
constexpr int InitialHeight = 900;
SolarSystem* solarSystem = nullptr;
Interface* interfaceLayer = nullptr;
bool perspective = true;
bool smoothShading = true;
bool running = true;
int previousTime = 0;

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    interfaceLayer->reshape(glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));
    solarSystem->render(interfaceLayer->viewportX(), interfaceLayer->viewportY(),
                        interfaceLayer->viewportWidth(), interfaceLayer->viewportHeight(),
                        perspective, smoothShading);
    glViewport(0, 0, glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));
    interfaceLayer->draw(*solarSystem, perspective, smoothShading);
    glutSwapBuffers();
}

void timer(int) {
    const int now = glutGet(GLUT_ELAPSED_TIME);
    const float delta = static_cast<float>(now - previousTime) / 1000.0f;
    previousTime = now;
    solarSystem->update(delta);
    if (!running) {
        glutLeaveMainLoop();
        return;
    }
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void reshape(int width, int height) {
    interfaceLayer->reshape(width, height);
    glutPostRedisplay();
}

void keyboard(unsigned char key, int, int) {
    interfaceLayer->keyDown(key, *solarSystem, perspective, smoothShading, running);
    glutPostRedisplay();
}

void specialKeyboard(int key, int, int) {
    if (key == GLUT_KEY_UP) solarSystem->camera().zoom(-0.06f);
    else if (key == GLUT_KEY_DOWN) solarSystem->camera().zoom(0.06f);
    else if (key == GLUT_KEY_LEFT) solarSystem->camera().orbit(-22.0f, 0.0f);
    else if (key == GLUT_KEY_RIGHT) solarSystem->camera().orbit(22.0f, 0.0f);
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if (button == 3 && state == GLUT_DOWN) interfaceLayer->mouseWheel(1, *solarSystem);
    else if (button == 4 && state == GLUT_DOWN) interfaceLayer->mouseWheel(-1, *solarSystem);
    else if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
        interfaceLayer->mouseDown(x, y, *solarSystem, perspective, smoothShading);
    else if ((button == GLUT_LEFT_BUTTON || button == GLUT_RIGHT_BUTTON) && state == GLUT_UP)
        interfaceLayer->mouseUp();
    glutPostRedisplay();
}

void motion(int x, int y) {
    interfaceLayer->mouseMove(x, y, *solarSystem);
    glutPostRedisplay();
}

void closeWindow() {
    running = false;
}
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitContextVersion(2, 1);
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);
    glutInitWindowSize(InitialWidth, InitialHeight);
    glutInitWindowPosition(80, 60);
    glutCreateWindow("Solar / Atlas - Solar System Simulator");

    glewExperimental = GL_TRUE;
    const GLenum glewStatus = glewInit();
    if (glewStatus != GLEW_OK) {
        return EXIT_FAILURE;
    }
    glGetError();
    glClearColor(0.012f, 0.018f, 0.035f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_POINT_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    Lighting::initialize();

    SolarSystem scene;
    Interface ui(InitialWidth, InitialHeight);
    solarSystem = &scene;
    interfaceLayer = &ui;

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeyboard);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutPassiveMotionFunc(motion);
    glutCloseFunc(closeWindow);
    previousTime = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, timer, 0);
    glutMainLoop();
    return EXIT_SUCCESS;
}
