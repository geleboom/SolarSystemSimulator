#pragma once

#include <glm/glm.hpp>

class Camera {
public:
    Camera();

    void orbit(float deltaX, float deltaY);
    void zoom(float amount);
    void pan(float deltaX, float deltaY);
    glm::mat4 viewMatrix() const;
    glm::mat4 projectionMatrix(float aspect, bool perspective) const;
    glm::vec3 position() const;
    float distance() const { return distance_; }
    void reset();

private:
    float yaw_;
    float pitch_;
    float distance_;
    glm::vec3 target_;
};
