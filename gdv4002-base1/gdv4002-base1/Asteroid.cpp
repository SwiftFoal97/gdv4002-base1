#include "Asteroid.h"
#include "Engine.h"

Asteroid::Asteroid(
    glm::vec2 initPosition,
    float initOrientation,
    glm::vec2 initSize,
    GLuint initTextureID)
    : GameObject2D(initPosition, initOrientation, initSize, initTextureID) {

    // Set the asteroid's movement speed
    velocity = glm::vec2(1.0f, 0.5f);

    // Set the asteroid's rotation speed
    rotationSpeed = 1.0f;

}
void Asteroid::update(double tDelta) {

    // Update asteroid position
    position += velocity * (float)tDelta;

    // Rotate the asteroid
    orientation += rotationSpeed * (float)tDelta;

}