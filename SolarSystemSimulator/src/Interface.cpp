#include "Interface.h"

#include "Algorithms2D.h"
#include <GL/glew.h>
#include <GL/freeglut.h>
#include <GL/glu.h>
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

namespace {
constexpr int PanelWidth = 280;
constexpr int RowHeight = 42;
const char* planetColors[] = {
    "MERCURY", "VENUS", "EARTH", "MARS", "JUPITER", "SATURN", "URANUS", "NEPTUNE"
};
}

Interface::Interface(int width, int height) : width_(width), height_(height) {}

void Interface::reshape(int width, int height) {
    width_ = width;
    height_ = height;
    glViewport(0, 0, width_, height_);
}

void Interface::drawText(int x, int y, const char* text, void* font) const {
    glRasterPos2i(x, y);
    for (const unsigned char* character = reinterpret_cast<const unsigned char*>(text);
         *character; ++character) {
        glutBitmapCharacter(font, *character);
    }
}

void Interface::drawHudButton(int x, int y, int width, int height, const char* label,
                              bool active) const {
    glColor4f(active ? 0.08f : 0.07f, active ? 0.35f : 0.13f,
              active ? 0.48f : 0.20f, 0.98f);
    Algorithms2D::fillPolygon({{x,y}, {x + width,y}, {x + width,y + height}, {x,y + height}});
    glColor3f(active ? 0.36f : 0.22f, active ? 0.83f : 0.39f, 1.0f);
    Algorithms2D::drawLine(x, y, x + width, y);
    Algorithms2D::drawLine(x + width, y, x + width, y + height);
    Algorithms2D::drawLine(x + width, y + height, x, y + height);
    Algorithms2D::drawLine(x, y + height, x, y);
    glColor3f(0.88f, 0.93f, 1.0f);
    drawText(x + 12, y + height / 2 - 4, label, GLUT_BITMAP_HELVETICA_12);
}

void Interface::drawSlider(const SolarSystem& system) const {
    const int x = 26;
    const int y = 90;
    const int width = 228;
    glColor3f(0.20f, 0.26f, 0.35f);
    Algorithms2D::drawLine(x, y, x + width, y);
    const int knobX = x + static_cast<int>(system.speed() / 4.0f * width);
    glColor3f(0.20f, 0.72f, 1.0f);
    Algorithms2D::drawLine(x, y, knobX, y);
    Algorithms2D::drawCircle(knobX, y, 7);
    glColor3f(0.20f, 0.72f, 1.0f);
    Algorithms2D::fillPolygon({{knobX - 4,y - 4}, {knobX + 4,y - 4},
                               {knobX + 4,y + 4}, {knobX - 4,y + 4}});
    char value[48];
    std::snprintf(value, sizeof(value), "SIMULATION SPEED  %.1fx", system.speed());
    glColor3f(0.63f, 0.71f, 0.81f);
    drawText(26, 113, value, GLUT_BITMAP_HELVETICA_10);
    glColor3f(0.35f, 0.43f, 0.55f);
    drawText(x - 2, y - 16, "0x", GLUT_BITMAP_HELVETICA_10);
    drawText(x + width - 18, y - 16, "4x", GLUT_BITMAP_HELVETICA_10);
}

void Interface::draw(const SolarSystem& system, bool perspective, bool smoothShading) const {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT |
                 GL_TEXTURE_BIT | GL_TRANSFORM_BIT);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, width_, 0, height_);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glColor4f(0.025f, 0.043f, 0.075f, 0.98f);
    Algorithms2D::fillPolygon({{0,0}, {PanelWidth,0}, {PanelWidth,height_}, {0,height_}});
    glColor3f(0.17f, 0.27f, 0.39f);
    Algorithms2D::drawLine(PanelWidth, 0, PanelWidth, height_);

    glColor3f(0.31f, 0.76f, 1.0f);
    drawText(22, height_ - 34, "SOLAR / ATLAS", GLUT_BITMAP_HELVETICA_18);
    glColor3f(0.52f, 0.64f, 0.77f);
    drawText(22, height_ - 54, "INTERACTIVE SYSTEM EXPLORER", GLUT_BITMAP_HELVETICA_10);
    glColor3f(0.19f, 0.29f, 0.41f);
    Algorithms2D::drawLine(20, height_ - 70, PanelWidth - 20, height_ - 70);
    glColor3f(0.56f, 0.67f, 0.80f);
    drawText(22, height_ - 94, "PLANETS", GLUT_BITMAP_HELVETICA_10);

    const int listTop = height_ - 121;
    for (int i = 0; i < 8; ++i) {
        const int y = listTop - i * RowHeight;
        const bool selected = i == system.selectedIndex();
        if (selected) {
            glColor4f(0.10f, 0.27f, 0.38f, 0.85f);
            Algorithms2D::fillPolygon({{13,y - 11}, {PanelWidth - 13,y - 11},
                                       {PanelWidth - 13,y + 25}, {13,y + 25}});
            glColor3f(0.27f, 0.77f, 1.0f);
            Algorithms2D::drawLine(14, y - 11, 14, y + 25);
        }
        glColor3f(selected ? 0.42f : 0.78f, selected ? 0.86f : 0.84f,
                  selected ? 1.0f : 0.91f);
        char row[48];
        std::snprintf(row, sizeof(row), "%d   %s", i + 1, planetColors[i]);
        drawText(29, y + 2, row, GLUT_BITMAP_HELVETICA_12);
        glColor3f(0.36f, 0.49f, 0.63f);
        drawText(213, y + 2, "VIEW", GLUT_BITMAP_HELVETICA_10);
    }

    const Planet* selected = system.selectedPlanet();
    glColor3f(0.19f, 0.29f, 0.41f);
    const int infoTop = listTop - 8 * RowHeight - 9;
    Algorithms2D::drawLine(20, infoTop, PanelWidth - 20, infoTop);
    glColor3f(0.56f, 0.67f, 0.80f);
    drawText(22, infoTop - 23, "PLANET DATA", GLUT_BITMAP_HELVETICA_10);
    if (selected) {
        glColor3f(0.34f, 0.78f, 1.0f);
        drawText(22, infoTop - 51, selected->name.c_str(), GLUT_BITMAP_HELVETICA_18);
        glColor3f(0.69f, 0.77f, 0.87f);
        drawText(22, infoTop - 70, selected->type.c_str(), GLUT_BITMAP_HELVETICA_12);
        drawText(22, infoTop - 94, selected->description.c_str(), GLUT_BITMAP_HELVETICA_10);
        char data[80];
        std::snprintf(data, sizeof(data), "SATELLITES   %d",
                      static_cast<int>(selected->moons.size()));
        drawText(22, infoTop - 116, data, GLUT_BITMAP_HELVETICA_10);
    }

    const int controlY = 172;
    drawSlider(system);
    drawHudButton(24, controlY, 106, 34, system.paused() ? "PLAY" : "PAUSE",
                  !system.paused());
    drawHudButton(142, controlY, 112, 34, "RESET");
    drawHudButton(24, 126, 106, 32, perspective ? "PERSPECTIVE" : "ORTHOGRAPHIC",
                  perspective);
    drawHudButton(142, 126, 112, 32, smoothShading ? "SMOOTH LIGHT" : "FLAT LIGHT",
                  smoothShading);

    glColor3f(0.58f, 0.69f, 0.81f);
    drawText(22, 99, "CAMERA / INPUT", GLUT_BITMAP_HELVETICA_10);
    drawText(22, 79, "Drag: orbit     Wheel: zoom", GLUT_BITMAP_HELVETICA_10);
    drawText(22, 62, "Shift + drag: pan", GLUT_BITMAP_HELVETICA_10);
    drawText(22, 42, "Space pause   R reset   +/- speed", GLUT_BITMAP_HELVETICA_10);
    drawText(22, 25, "P projection   G shading   Esc exit", GLUT_BITMAP_HELVETICA_10);
    drawText(22, 9, "1-8 select   F: faster   S: slower", GLUT_BITMAP_HELVETICA_10);

    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopAttrib();
}

bool Interface::mouseDown(int x, int y, SolarSystem& system, bool& perspective,
                          bool& smoothShading) {
    const int glY = height_ - y;
    if (x >= PanelWidth) {
        dragging_ = true;
        lastMouseX_ = x;
        lastMouseY_ = y;
        return false;
    }
    const int listTop = height_ - 121;
    if (x < PanelWidth && y < height_ - listTop + 8 * RowHeight + 20) {
        const int row = (y - (height_ - listTop)) / RowHeight;
        if (row >= 0 && row < 8) {
            system.selectPlanet(row);
            return true;
        }
    }

    if (glY >= 172 && glY <= 206 && x >= 24 && x <= 130) {
        system.togglePause();
        return true;
    }
    if (glY >= 172 && glY <= 206 && x >= 142 && x <= 254) {
        system.reset();
        return true;
    }
    if (glY >= 126 && glY <= 158 && x >= 24 && x <= 130) {
        perspective = !perspective;
        return true;
    }
    if (glY >= 126 && glY <= 158 && x >= 142 && x <= 254) {
        smoothShading = !smoothShading;
        return true;
    }
    if (glY >= 80 && glY <= 103 && x >= 20 && x <= 260) {
        sliderDragging_ = true;
        const float speed = static_cast<float>(std::clamp(x - 26, 0, 228)) / 228.0f * 4.0f;
        system.setSpeed(speed);
        return true;
    }
    return false;
}

void Interface::mouseMove(int x, int y, SolarSystem& system) {
    if (sliderDragging_) {
        system.setSpeed(static_cast<float>(std::clamp(x - 26, 0, 228)) / 228.0f * 4.0f);
    } else if (dragging_) {
        const float dx = static_cast<float>(x - lastMouseX_);
        const float dy = static_cast<float>(y - lastMouseY_);
        if (glutGetModifiers() & GLUT_ACTIVE_SHIFT) system.camera().pan(dx, -dy);
        else system.camera().orbit(dx, dy);
        lastMouseX_ = x;
        lastMouseY_ = y;
    }
}

void Interface::mouseUp() {
    dragging_ = false;
    sliderDragging_ = false;
}

void Interface::mouseWheel(int direction, SolarSystem& system) {
    system.camera().zoom(direction > 0 ? -0.10f : 0.10f);
}

void Interface::keyDown(unsigned char key, SolarSystem& system, bool& perspective,
                        bool& smoothShading, bool& running) {
    if (key >= '1' && key <= '8') system.selectPlanet(key - '1');
    else if (key == ' ') system.togglePause();
    else if (key == 'r' || key == 'R') system.reset();
    else if (key == 'p' || key == 'P') perspective = !perspective;
    else if (key == 'g' || key == 'G') smoothShading = !smoothShading;
    else if (key == '+' || key == '=') system.setSpeed(system.speed() + 0.25f);
    else if (key == '-' || key == '_') system.setSpeed(system.speed() - 0.25f);
    else if (key == 'f' || key == 'F') system.setSpeed(system.speed() + 0.5f);
    else if (key == 's' || key == 'S') system.setSpeed(system.speed() - 0.5f);
    else if (key == 27) running = false;
}
