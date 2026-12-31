
#include "Engine.h"
#include "Player.h"
#include "Asteroid.h"
#include "Keys.h"
#include <bitset>

// Function prototype
void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods);

// Global variable
std::bitset<5> keys{ 0x0 };

int main(void) {

    // Initialise the engine
    int initResult = engineInit("GDV4002 - Applied Maths for Games", 1024, 1024);

    // Check if engine initialisation failed
    if (initResult != 0) {

        fprintf(stderr, "Cannot setup game window!!!\n");
        return initResult;
    }

    // Load the player spaceship texture
    GLuint playerTexture = loadTexture("Resources\\Textures\\player_ship.png");

    // Load the new asteroid textures
    GLuint largeAsteroidTexture = loadTexture("Resources\\Textures\\asteroid_large.png");
    GLuint mediumAsteroidTexture = loadTexture("Resources\\Textures\\asteroid_medium.png");
    GLuint smallAsteroidTexture = loadTexture("Resources\\Textures\\asteroid_small.png");

    // Load the bullet texture
    GLuint bulletTexture = loadTexture("Resources\\Textures\\bullet_energy.png");


    // Create the player object
    Player* mainPlayer = new Player(
        glm::vec2(0.0f, 0.0f),
        0.0f,
        glm::vec2(0.5f, 0.5f),
        playerTexture,
        bulletTexture
    );

    // Add the player to the game
    addObject("player", mainPlayer);


    // Create first asteroid - large and slow
    Asteroid* asteroid1 = new Asteroid(
        glm::vec2(3.0f, 2.0f),
        0.0f,
        glm::vec2(0.8f, 0.8f),
        largeAsteroidTexture,
        glm::vec2(0.8f, 0.4f),
        0.5f
    );

    addObject("asteroid", asteroid1);


    // Create second asteroid - small and fast
    Asteroid* asteroid2 = new Asteroid(
        glm::vec2(-3.0f, 1.0f),
        0.0f,
        glm::vec2(0.3f, 0.3f),
        smallAsteroidTexture,
        glm::vec2(1.5f, -1.0f),
        -2.0f
    );

    addObject("asteroid", asteroid2);


    // Create third asteroid - medium size and fast rotation
    Asteroid* asteroid3 = new Asteroid(
        glm::vec2(1.0f, -2.0f),
        0.0f,
        glm::vec2(0.5f, 0.5f),
        mediumAsteroidTexture,
        glm::vec2(-1.2f, 0.8f),
        3.0f
    );

    addObject("asteroid", asteroid3);


    // Create fourth asteroid - small and fast
    Asteroid* asteroid4 = new Asteroid(
        glm::vec2(-2.0f, -3.0f),
        0.0f,
        glm::vec2(0.3f, 0.3f),
        smallAsteroidTexture,
        glm::vec2(-1.4f, 0.7f),
        2.5f
    );

    addObject("asteroid", asteroid4);


    // Create fifth asteroid - medium size
    Asteroid* asteroid5 = new Asteroid(
        glm::vec2(2.0f, 3.0f),
        0.0f,
        glm::vec2(0.5f, 0.5f),
        mediumAsteroidTexture,
        glm::vec2(0.7f, -1.2f),
        -1.0f
    );

    addObject("asteroid", asteroid5);


    // Set keyboard handler
    setKeyboardHandler(myKeyboardHandler);

    // Enter main game loop
    engineMainLoop();

    // Clean up engine resources
    engineShutdown();

    return 0;
}


void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    // Check if a key has been pressed
    if (action == GLFW_PRESS)
    {
        switch (key)
        {
        case GLFW_KEY_ESCAPE:
            glfwSetWindowShouldClose(window, true);
            break;

        case GLFW_KEY_W:
            keys[Key::W] = true;
            break;

        case GLFW_KEY_A:
            keys[Key::A] = true;
            break;

        case GLFW_KEY_S:
            keys[Key::S] = true;
            break;

        case GLFW_KEY_D:
            keys[Key::D] = true;
            break;

        case GLFW_KEY_SPACE:
            keys[Key::SPACE] = true;
            break;
        }
    }

    // Check if a key has been released
    else if (action == GLFW_RELEASE)
    {
        switch (key)
        {
        case GLFW_KEY_W:
            keys[Key::W] = false;
            break;

        case GLFW_KEY_A:
            keys[Key::A] = false;
            break;

        case GLFW_KEY_S:
            keys[Key::S] = false;
            break;

        case GLFW_KEY_D:
            keys[Key::D] = false;
            break;

        case GLFW_KEY_SPACE:
            keys[Key::SPACE] = false;
            break;
        }
    }
}
