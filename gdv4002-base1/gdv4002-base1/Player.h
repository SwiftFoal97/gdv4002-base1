
#pragma once

#include "GameObject2D.h"

class Player : public GameObject2D {

private:

private:

    glm::vec2 velocity;
    glm::vec2 acceleration;

    float rotationSpeed;
    float accelerationSpeed;

public:

    Player(glm::vec2 initPosition,
        float initOrientation,
        glm::vec2 initSize,
        GLuint initTextureID);

    void update(double tDelta) override;

};