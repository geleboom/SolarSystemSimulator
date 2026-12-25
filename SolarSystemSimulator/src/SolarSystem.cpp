#include "SolarSystem.h"

#include "Lighting.h"
#include <GL/glew.h>
#include <GL/glu.h>
#include <glm/gtc/type_ptr.hpp>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>

namespace {
constexpr float Pi = 3.14159265358979323846f;

Planet makePlanet(const char* name, const char* type, const char* description,
                  const glm::vec3& color, float radius, float orbit, float orbitSpeed,
                  float rotationSpeed, float tilt, int textureIndex = -1) {
    Planet planet;
    planet.name = name;
    planet.type = type;
    planet.description = description;
    planet.color = color;
    planet.radius = radius;
    planet.orbitRadius = orbit;
    planet.orbitSpeed = orbitSpeed;
    planet.rotationSpeed = rotationSpeed;
    planet.axialTilt = tilt;
    planet.textureIndex = textureIndex;
    return planet;
}
}

SolarSystem::SolarSystem()
    : sphere_(Mesh::makeSphere()), ring_(Mesh::makeRing()), asteroid_(Mesh::makeAsteroid()) {
    planets_ = {
        makePlanet("Mercury", "Terrestrial", "Small, cratered world closest to the Sun.",
            {0.66f, 0.62f, 0.58f}, 0.40f, 5.2f, 0.82f, 0.12f, 0.03f),
        makePlanet("Venus", "Terrestrial", "Dense clouds veil a hot volcanic surface.",
            {0.90f, 0.67f, 0.39f}, 0.68f, 7.0f, 0.60f, -0.04f, 177.4f),
        makePlanet("Earth", "Terrestrial", "Our ocean planet, home to the Moon and life.",
            {0.24f, 0.48f, 0.92f}, 0.72f, 9.0f, 0.48f, 0.62f, 23.4f, 0),
        makePlanet("Mars", "Terrestrial", "The red planet, with polar ice and giant volcanoes.",
            {0.85f, 0.32f, 0.20f}, 0.54f, 11.2f, 0.39f, 0.56f, 25.2f, 1),
        makePlanet("Jupiter", "Gas giant", "A vast gas giant marked by the Great Red Spot.",
            {0.80f, 0.64f, 0.48f}, 1.55f, 15.4f, 0.22f, 1.12f, 3.1f),
        makePlanet("Saturn", "Gas giant", "A pale gas giant encircled by bright icy rings.",
            {0.88f, 0.77f, 0.56f}, 1.28f, 20.0f, 0.16f, 0.96f, 26.7f, 3),
        makePlanet("Uranus", "Ice giant", "An ice giant rotating dramatically on its side.",
            {0.48f, 0.78f, 0.82f}, 0.98f, 24.0f, 0.12f, -0.68f, 97.8f),
        makePlanet("Neptune", "Ice giant", "A distant blue world swept by supersonic winds.",
            {0.27f, 0.40f, 0.92f}, 0.95f, 28.0f, 0.09f, 0.70f, 28.3f)
    };

    planets_[2].moons.push_back({"Moon", 1.35f, 0.20f, 1.8f});
    planets_[3].moons.push_back({"Phobos", 0.92f, 0.12f, 2.8f});
    planets_[3].moons.push_back({"Deimos", 1.26f, 0.09f, 1.7f});
    planets_[4].moons.push_back({"Io", 1.95f, 0.19f, 1.4f});
    planets_[4].moons.push_back({"Europa", 2.35f, 0.16f, 1.0f});
    planets_[4].moons.push_back({"Ganymede", 2.85f, 0.23f, 0.7f});
    planets_[5].moons.push_back({"Titan", 2.6f, 0.20f, 0.65f});
    planets_[7].moons.push_back({"Triton", 1.75f, 0.16f, -0.8f});

    textures_.loadAll(SOLAR_ASSET_DIR);
}

void SolarSystem::setSpeed(float speed) {
    speed_ = std::clamp(speed, 0.0f, 4.0f);
}

void SolarSystem::selectPlanet(int index) {
    if (index >= 0 && index < static_cast<int>(planets_.size())) selectedIndex_ = index;
}

const Planet* SolarSystem::selectedPlanet() const {
    return selectedIndex_ >= 0 && selectedIndex_ < static_cast<int>(planets_.size())
        ? &planets_[static_cast<std::size_t>(selectedIndex_)] : nullptr;
}

void SolarSystem::update(float elapsedSeconds) {
    if (paused_) return;
    const float dt = std::clamp(elapsedSeconds, 0.0f, 0.1f) * speed_;
    elapsed_ += dt;
    for (Planet& planet : planets_) {
        planet.orbitAngle = std::fmod(planet.orbitAngle + planet.orbitSpeed * dt * 18.0f, 360.0f);
        planet.rotationAngle = std::fmod(planet.rotationAngle + planet.rotationSpeed * dt * 30.0f, 360.0f);
        for (Moon& moon : planet.moons) {
            moon.rotation = std::fmod(moon.rotation + moon.orbitSpeed * dt * 42.0f, 360.0f);
        }
    }
}

void SolarSystem::reset() {
    for (Planet& planet : planets_) {
        planet.orbitAngle = 0.0f;
        planet.rotationAngle = 0.0f;
        for (Moon& moon : planet.moons) moon.rotation = 0.0f;
    }
    elapsed_ = 0.0f;
    speed_ = 1.0f;
    paused_ = false;
    selectedIndex_ = 2;
    camera_.reset();
}

void SolarSystem::drawStars() const {
    glDisable(GL_LIGHTING);
    glPointSize(1.7f);
    glBegin(GL_POINTS);
    unsigned int state = 81923u;
    for (int i = 0; i < 520; ++i) {
        state = state * 1664525u + 1013904223u;
        const float x = (static_cast<float>(state & 0xffffu) / 32767.5f - 1.0f) * 70.0f;
        state = state * 1664525u + 1013904223u;
        const float y = (static_cast<float>(state & 0xffffu) / 32767.5f - 1.0f) * 43.0f;
        state = state * 1664525u + 1013904223u;
        const float z = -60.0f - static_cast<float>(state & 0x3ffu) * 0.16f;
        const float glow = 0.45f + static_cast<float>(state & 0xffu) / 510.0f;
        glColor3f(glow * 0.78f, glow * 0.88f, glow);
        glVertex3f(x, y, z);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void SolarSystem::drawSun() const {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_TEXTURE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glPushMatrix();
    glColor3f(1.0f, 0.62f, 0.18f);
    glScalef(2.35f, 2.35f, 2.35f);
    sphere_.draw(false);
    glPopMatrix();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glColor4f(1.0f, 0.48f, 0.1f, 0.12f);
    glPushMatrix();
    glScalef(3.1f, 3.1f, 3.1f);
    sphere_.draw(false);
    glPopMatrix();
    glPopAttrib();
}

void SolarSystem::drawOrbit(float radius) const {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.30f, 0.53f, 0.74f, 0.30f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 160; ++i) {
        const float angle = 2.0f * Pi * static_cast<float>(i) / 160.0f;
        glVertex3f(radius * std::cos(angle), 0.0f, radius * std::sin(angle));
    }
    glEnd();
    glPopAttrib();
}

void SolarSystem::drawPlanet(const Planet& planet, int index, float orbitScale) const {
    const float orbitRadius = planet.orbitRadius * orbitScale;
    // Each child transform inherits the planet's orbit and tilted/spinning local frame.
    glPushMatrix();
    glRotatef(planet.orbitAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(orbitRadius, 0.0f, 0.0f);
    glRotatef(planet.axialTilt, 0.0f, 0.0f, 1.0f);
    glRotatef(planet.rotationAngle, 0.0f, 1.0f, 0.0f);
    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);
    if (index == selectedIndex_) {
        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.34f, 0.78f, 1.0f, 0.8f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 64; ++i) {
            const float angle = 2.0f * Pi * static_cast<float>(i) / 64.0f;
            glVertex3f(planet.radius * 1.28f * std::cos(angle), 0.0f,
                       planet.radius * 1.28f * std::sin(angle));
        }
        glEnd();
    }
    glEnable(GL_LIGHTING);
    textures_.bind(planet.textureIndex);
    if (planet.textureIndex >= 0) glEnable(GL_TEXTURE_2D);
    else {
        glDisable(GL_TEXTURE_2D);
        glColor3f(planet.color.r, planet.color.g, planet.color.b);
    }
    if (planet.textureIndex >= 0) glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glm::value_ptr(glm::vec4(0, 0, 0, 1)));
    glPushMatrix();
    glScalef(planet.radius, planet.radius, planet.radius);
    sphere_.draw(false);
    glPopMatrix();
    Texture::unbind();
    glDisable(GL_TEXTURE_2D);

    if (index == 5) {
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT | GL_TEXTURE_BIT);
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glRotatef(24.0f, 0.0f, 0.0f, 1.0f);
        ring_.draw();
        glPopAttrib();
    }

    for (const Moon& moon : planet.moons) {
        glPushMatrix();
        glRotatef(moon.rotation, 0.0f, 1.0f, 0.0f);
        glTranslatef(moon.orbitRadius, 0.0f, 0.0f);
        if (index == 2 && moon.name == "Moon") {
            textures_.bind(2);
            glEnable(GL_TEXTURE_2D);
            glColor3f(1.0f, 1.0f, 1.0f);
        } else {
            glDisable(GL_TEXTURE_2D);
            glColor3f(0.67f, 0.72f, 0.78f);
        }
        glPushMatrix();
        glScalef(moon.radius, moon.radius, moon.radius);
        sphere_.draw(false);
        glPopMatrix();
        Texture::unbind();
        glDisable(GL_TEXTURE_2D);
        glPopMatrix();
    }
    glPopAttrib();
    glPopMatrix();
}

void SolarSystem::drawAsteroidBelt() const {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    for (int i = 0; i < 180; ++i) {
        const float angle = 2.0f * Pi * static_cast<float>(i) / 180.0f;
        const float radius = 13.1f + 0.65f * std::sin(static_cast<float>(i) * 4.37f);
        const float y = 0.18f * std::sin(static_cast<float>(i) * 9.31f);
        glPushMatrix();
        glTranslatef(radius * std::cos(angle), y, radius * std::sin(angle));
        glRotatef(static_cast<float>(i * 37 % 360), 0.4f, 0.8f, 0.2f);
        const float scale = 0.045f + static_cast<float>(i % 5) * 0.012f;
        glScalef(scale, scale * 0.72f, scale);
        asteroid_.draw();
        glPopMatrix();
    }
    glPopAttrib();
}

void SolarSystem::render(int viewportX, int viewportY, int viewportWidth, int viewportHeight,
                         bool perspective, bool smoothShading) {
    if (viewportWidth <= 0 || viewportHeight <= 0) return;
    glViewport(viewportX, viewportY, viewportWidth, viewportHeight);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glClear(GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION);
    const glm::mat4 projection = camera_.projectionMatrix(
        static_cast<float>(viewportWidth) / viewportHeight, perspective);
    glLoadMatrixf(glm::value_ptr(projection));
    glMatrixMode(GL_MODELVIEW);
    const glm::mat4 view = camera_.viewMatrix();
    glLoadMatrixf(glm::value_ptr(view));

    glClearColor(0.012f, 0.018f, 0.035f, 1.0f);
    const GLfloat sunPosition[] = {0.0f, 0.0f, 0.0f, 1.0f};
    // OpenGL transforms this position by the current view matrix: the Sun stays at world origin.
    glLightfv(GL_LIGHT0, GL_POSITION, sunPosition);
    Lighting::initialize();
    Lighting::setShading(smoothShading);
    Lighting::setPlanetMaterial();

    drawStars();
    drawSun();
    drawAsteroidBelt();
    for (const Planet& planet : planets_) drawOrbit(planet.orbitRadius);
    for (int i = 0; i < static_cast<int>(planets_.size()); ++i) {
        drawPlanet(planets_[static_cast<std::size_t>(i)], i, 1.0f);
    }
}
