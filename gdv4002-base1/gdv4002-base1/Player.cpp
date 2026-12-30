#include "Player.h"
#include "Keys.h"
#include <bitset>
#include "Engine.h"
#include "Bullet.h"

extern std::bitset<5> keys;

Player::Player(
    glm::vec2 initPosition,
    float initOrientation,
    glm::vec2 initSize,
    GLuint initTextureID,
    GLuint initBulletTexture)
    : GameObject2D(initPosition, initOrientation, initSize, initTextureID) {

    velocity = glm::vec2(0.0f, 0.0f);
    acceleration = glm::vec2(0.0f, 0.0f);

    rotationSpeed = 3.0f;
    accelerationSpeed = 2.0f;
    bulletTexture = initBulletTexture;
    orientation += glm::radians(90.0f);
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
    acceleration = glm::vec2(0.0f, 0.0f);

    // Reverse acceleration - S
    if (keys.test(Key::S) == true) {

        acceleration.x = -cos(orientation) * accelerationSpeed;
        acceleration.y = -sin(orientation) * accelerationSpeed;

    }

    // Forward acceleration - W
    if (keys.test(Key::W) == true) {

        acceleration.x += cos(orientation) * accelerationSpeed;
        acceleration.y += sin(orientation) * accelerationSpeed;

    }
    // Update velocity
    velocity += acceleration * (float)tDelta;

    // Update position
    position += velocity * (float)tDelta;
    // Screen wrapping

    float screenWidth = getViewplaneWidth();
    float screenHeight = getViewplaneHeight();

    // Calculate half the screen dimensions
    float halfWidth = screenWidth / 2.0f;
    float halfHeight = screenHeight / 2.0f;

    // Wrap around the left and right edges
    if (position.x > halfWidth) {
        position.x = -halfWidth;
    }
    else if (position.x < -halfWidth) {
        position.x = halfWidth;
    }

    // Wrap around the top and bottom edges
    if (position.y > halfHeight) {
        position.y = -halfHeight;
    }
    else if (position.y < -halfHeight) {
        position.y = halfHeight;
    }
}