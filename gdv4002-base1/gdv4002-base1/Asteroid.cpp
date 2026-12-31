
#include "Asteroid.h"
#include "Engine.h"

Asteroid::Asteroid(
    glm::vec2 initPosition,
    float initOrientation,
    glm::vec2 initSize,
    GLuint initTextureID,
    glm::vec2 initVelocity,
    float initRotationSpeed)
    : GameObject2D(initPosition, initOrientation, initSize, initTextureID) {

    // Set the asteroid's movement speed
    velocity = initVelocity;

    // Set the asteroid's rotation speed
    rotationSpeed = initRotationSpeed;
}

void Asteroid::update(double tDelta) {

    // Update asteroid position
    position += velocity * (float)tDelta;

    // Rotate the asteroid
    orientation += rotationSpeed * (float)tDelta;

    // Get screen boundaries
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
