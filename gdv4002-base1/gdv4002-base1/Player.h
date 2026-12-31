
#pragma once

#include "GameObject2D.h"

class Player : public GameObject2D {

private:

private:

    glm::vec2 velocity;
    glm::vec2 acceleration;

    float rotationSpeed;
    float accelerationSpeed;

    GLuint bulletTexture;
    float bulletSpeed;
    float fireCooldown;
    float fireTimer;

public:

    Player(glm::vec2 initPosition,
        float initOrientation,
        glm::vec2 initSize,
        GLuint initTextureID,
        GLuint initBulletTexture);

    void update(double tDelta) override;

    void fireBullet();

};