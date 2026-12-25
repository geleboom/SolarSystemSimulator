#pragma once

#include <glm/glm.hpp>
#include <string>
#include <vector>

class Mesh;
class Texture;

struct Moon {
    std::string name;
    float orbitRadius;
    float radius;
    float orbitSpeed;
    float rotation = 0.0f;
};

struct Planet {
    std::string name;
    std::string type;
    std::string description;
    glm::vec3 color;
    float radius;
    float orbitRadius;
    float orbitSpeed;
    float rotationSpeed;
    float axialTilt;
    float orbitAngle = 0.0f;
    float rotationAngle = 0.0f;
    int textureIndex = -1;
    std::vector<Moon> moons;
};
