#include "Bullet.h"

Bullet::Bullet(
    glm::vec2 initPosition,
    float initOrientation,
    glm::vec2 initSize,
    GLuint initTextureID)
    : GameObject2D(initPosition, initOrientation, initSize, initTextureID) {

    // Set the bullet's initial velocity
    velocity = glm::vec2(0.0f, 0.0f);

}

void Bullet::update(double tDelta) {

    // Update bullet position
    position += velocity * (float)tDelta;

}
// set the bullets velocity
void Bullet::setVelocity(glm::vec2 initVelocity) {

    velocity = initVelocity;

}