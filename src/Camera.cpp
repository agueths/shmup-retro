#include "Camera.h"

Camera::Camera()
    : y(0.0f), scrollSpeed(80.0f)  // 80 pixels/segundo = ritmo tranquilo para começar
{}

void Camera::update(float dt) {
    y += scrollSpeed * dt;
}