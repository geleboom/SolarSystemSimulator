#pragma once

#include "Camera.h"
#include "Mesh.h"
#include "Planet.h"
#include "Texture.h"
#include <vector>

class SolarSystem {
public:
    SolarSystem();

    void update(float elapsedSeconds);
    void render(int viewportX, int viewportY, int viewportWidth, int viewportHeight,
                bool perspective, bool smoothShading);
    void reset();
    void setPaused(bool paused) { paused_ = paused; }
    bool paused() const { return paused_; }
    void togglePause() { paused_ = !paused_; }
    void setSpeed(float speed);
    float speed() const { return speed_; }
    void selectPlanet(int index);
    int selectedIndex() const { return selectedIndex_; }
    const Planet* selectedPlanet() const;
    const std::vector<Planet>& planets() const { return planets_; }
    Camera& camera() { return camera_; }
    const Camera& camera() const { return camera_; }

private:
    std::vector<Planet> planets_;
    Camera camera_;
    Mesh sphere_;
    Mesh ring_;
    Mesh asteroid_;
    TextureSet textures_;
    float speed_ = 1.0f;
    bool paused_ = false;
    int selectedIndex_ = 2;
    float elapsed_ = 0.0f;

    void drawSun() const;
    void drawPlanet(const Planet& planet, int index, float orbitScale) const;
    void drawOrbit(float radius) const;
    void drawAsteroidBelt() const;
    void drawStars() const;
};
