#include "Bullet.h"
#include "Engine.h"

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

    // Get screen boundaries
    float screenWidth = getViewplaneWidth();
    float screenHeight = getViewplaneHeight();

    // Calculate half the screen dimensions
    float halfWidth = screenWidth / 2.0f;
    float halfHeight = screenHeight / 2.0f;

    // Check if bullet has left the screen
    if (position.x > halfWidth ||
        position.x < -halfWidth ||
        position.y > halfHeight ||
        position.y < -halfHeight) {

        //remove bullet from the game
      // Temporary: do not delete the bullet yet
      
        return;
    }

}
// set the bullets velocity
void Bullet::setVelocity(glm::vec2 initVelocity) {

    velocity = initVelocity;

}