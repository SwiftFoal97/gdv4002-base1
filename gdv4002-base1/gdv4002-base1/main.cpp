#include "Engine.h"
#include "Player.h"
#include "Asteroid.h"
#include "Keys.h"
#include <bitset>
// Function prototypes

// Global Variables

// Function prototypes
void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods);

// Global Variables
std::bitset<5> keys{ 0x0 };

int main(void) {

	// Initialise the engine (create window, setup OpenGL backend)
	int initResult = engineInit("GDV4002 - Applied Maths for Games", 1024, 1024);

	// If the engine initialisation failed report error and exit
	if (initResult != 0) {

		fprintf(stderr, "Cannot setup game window!!!\n");
		return initResult; // exit if setup failed
	}
    // Load the player spaceship texture
    GLuint playerTexture = loadTexture("Resources\\Textures\\player1_ship.png");

    // Load the asteroid texture
    GLuint asteroidTexture = loadTexture("Resources\\Textures\\satellite.png");

    // Load the bullet texture
    GLuint bulletTexture = loadTexture("Resources\\Textures\\satellite.png");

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
    Asteroid* mainAsteroid = new Asteroid(
        glm::vec2(3.0f, 2.0f),
        0.0f,
        glm::vec2(0.5f, 0.5f),
        asteroidTexture
    );

    addObject("asteroid", mainAsteroid);

	//
	// Setup game scene objects here
	//
	
	
	//
	// Set callback functions
	//
	setKeyboardHandler(myKeyboardHandler);

	// Enter main loop - this handles update and render calls
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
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