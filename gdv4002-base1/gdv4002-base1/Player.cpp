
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
    bulletSpeed = 8.0f;

    fireCooldown = 0.3f;
    fireTimer = 0.0f;

    orientation += glm::radians(90.0f);
}

void Player::update(double tDelta) {

    // Update the firing timer
    fireTimer += (float)tDelta;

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

    float halfWidth = screenWidth / 2.0f;
    float halfHeight = screenHeight / 2.0f;

    // Wrap left and right edges
    if (position.x > halfWidth) {
        position.x = -halfWidth;
    }
    else if (position.x < -halfWidth) {
        position.x = halfWidth;
    }

    // Wrap top and bottom edges
    if (position.y > halfHeight) {
        position.y = -halfHeight;
    }
    else if (position.y < -halfHeight) {
        position.y = halfHeight;
    }

    // Fire bullet when Space is pressed and cooldown has finished
    if (keys.test(Key::SPACE) == true && fireTimer >= fireCooldown) {

        fireBullet();

        fireTimer = 0.0f;

    }

}

// Create and fire a bullet
void Player::fireBullet() {

    // Create a bullet at the player's current position
    Bullet* newBullet = new Bullet(
        position,
        orientation,
        glm::vec2(0.2f, 0.2f),
        bulletTexture
    );

    // Set the bullet's velocity
    newBullet->setVelocity(glm::vec2(
        cos(orientation) * bulletSpeed,
        sin(orientation) * bulletSpeed
    ));

    // Add the bullet to the game
    addObject("bullet", newBullet);

}
