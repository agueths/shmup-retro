#include "Camera.h"

Camera::Camera()
    : y(0.0f), scrollSpeed(0.0f)  // scroll = 0, movimento livre
{}

void Camera::update(float dt) {
    // O scroll precisa ser ajustado pelo fator ISO
    // pois cada tile ocupa menos espaço vertical na tela
    y += scrollSpeed * dt;;
}