#pragma once

#include "SolarSystem.h"

class Interface {
public:
    Interface(int width, int height);

    void reshape(int width, int height);
    void draw(const SolarSystem& system, bool perspective, bool smoothShading) const;
    bool mouseDown(int x, int y, SolarSystem& system, bool& perspective,
                   bool& smoothShading);
    void mouseMove(int x, int y, SolarSystem& system);
    void mouseUp();
    void mouseWheel(int direction, SolarSystem& system);
    void keyDown(unsigned char key, SolarSystem& system, bool& perspective,
                 bool& smoothShading, bool& running);
    int viewportX() const { return 280; }
    int viewportY() const { return 0; }
    int viewportWidth() const { return width_ - viewportX(); }
    int viewportHeight() const { return height_; }

private:
    int width_;
    int height_;
    bool dragging_ = false;
    bool sliderDragging_ = false;
    int lastMouseX_ = 0;
    int lastMouseY_ = 0;

    void drawText(int x, int y, const char* text, void* font) const;
    void drawHudButton(int x, int y, int width, int height, const char* label,
                       bool active = false) const;
    void drawSlider(const SolarSystem& system) const;
};
