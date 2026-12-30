#include "Player.h"
#include "Keys.h"
#include <bitset>

extern std::bitset<5> keys;

Player::Player(
    glm::vec2 initPosition,
    float initOrientation,
    glm::vec2 initSize,
    GLuint initTextureID)
    : GameObject2D(initPosition, initOrientation, initSize, initTextureID) {

    velocity = glm::vec2(0.0f, 0.0f);
    acceleration = glm::vec2(0.0f, 0.0f);

    rotationSpeed = 3.0f;
    accelerationSpeed = 2.0f;

}

void Player::update(double tDelta) {

    // Rotate the spaceship
    if (keys.test(Key::A) == true) {
        orientation += rotationSpeed * (float)tDelta;
    }

    if (keys.test(Key::D) == true) {
        orientation -= rotationSpeed * (float)tDelta;
    }

    // Calculate acceleration
    if (keys.test(Key::W) == true) {

        acceleration.x = sin(orientation) * accelerationSpeed;
        acceleration.y = cos(orientation) * accelerationSpeed;

    }
    else {

        acceleration = glm::vec2(0.0f, 0.0f);

    }

    // Update velocity
    velocity += acceleration * (float)tDelta;

    // Update position
    position += velocity * (float)tDelta;

}