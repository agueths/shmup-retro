#pragma once

class Camera {
public:
    float y;          // posição vertical no mundo (aumenta com o tempo)
    float scrollSpeed; // pixels por segundo que o cenário avança

    Camera();
    void update(float dt);
};