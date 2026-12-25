#include "Camera.h"

#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

namespace {
constexpr float Pi = 3.14159265358979323846f;
}

Camera::Camera() {
    reset();
}

void Camera::reset() {
    yaw_ = 0.65f;
    pitch_ = 0.62f;
    distance_ = 72.0f;
    target_ = glm::vec3(0.0f);
}

glm::vec3 Camera::position() const {
    return target_ + glm::vec3(
        distance_ * std::cos(pitch_) * std::sin(yaw_),
        distance_ * std::sin(pitch_),
        distance_ * std::cos(pitch_) * std::cos(yaw_));
}

glm::mat4 Camera::viewMatrix() const {
    return glm::lookAt(position(), target_, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::projectionMatrix(float aspect, bool perspective) const {
    if (perspective) {
        return glm::perspective(glm::radians(45.0f), aspect, 0.1f, 240.0f);
    }
    const float halfHeight = std::max(16.0f, distance_ * 0.48f);
    return glm::ortho(-halfHeight * aspect, halfHeight * aspect,
                      -halfHeight, halfHeight, 0.1f, 240.0f);
}

void Camera::orbit(float deltaX, float deltaY) {
    yaw_ -= deltaX * 0.006f;
    pitch_ = std::clamp(pitch_ + deltaY * 0.006f, -1.35f, 1.35f);
}

void Camera::zoom(float amount) {
    distance_ = std::clamp(distance_ * (1.0f + amount), 12.0f, 110.0f);
}

void Camera::pan(float deltaX, float deltaY) {
    const glm::vec3 forward = glm::normalize(target_ - position());
    const glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0, 1, 0)));
    const glm::vec3 up = glm::normalize(glm::cross(right, forward));
    target_ += right * deltaX * distance_ * 0.002f;
    target_ += up * deltaY * distance_ * 0.002f;
}
