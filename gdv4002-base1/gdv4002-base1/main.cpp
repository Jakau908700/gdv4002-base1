#include "Engine.h"
#include "Keys.h"
#include <bitset>
#include "Player.h"
#include "Enemy.h"
// Function prototypes
void myUpdate(GLFWwindow* window, double tDelta);
void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods);
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);

// Global Variables

std::bitset<5> keys{ 0x0 };


int main(void) {

	// Initialise the engine (create window, setup OpenGL backend)
	int initResult = engineInit("GDV4002 - Applied Maths for Games", 1480, 1060);

	// If the engine initialisation failed report error and exit
	if (initResult != 0) {

		fprintf(stderr, "Cannot setup game window!!!\n");
		return initResult; // exit if setup failed
	}

	//
	// Setup game scene objects here

	
		addObject("venti",
			glm::vec2(1.0f, 1.0f), 
			glm::radians(0.0f), 
			glm::vec2(0.5f, 1.0f), 
			"Resources\\Textures\\venti.png");

		addObject("agentstone",
			glm::vec2(-2.0f, -2.0f),
			glm::radians(0.0f),
			glm::vec2(2.0f, 2.0f),
			"Resources\\Textures\\agentstone.png");

		addObject("cat", 
			glm::vec2(2.0f, -1.0f),
			glm::radians(26.0f),
			glm::vec2(0.2f, 0.2f), 
			"Resources\\Textures\\awesomecat1.png");

		GLuint playerTexture = loadTexture("Resources\\Textures\\player1_ship.png");

		Player* mainPlayer = new Player(glm::vec2(-1.5f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), playerTexture, 1.0f, 1.0f);

		addObject("player", mainPlayer);


		// 1. Load enemy texture 
		GLuint enemyTexture = loadTexture("Resources\\Textures\\jq.png");

		// 2. Create enemy objects
		Enemy* enemy1 = new Enemy(glm::vec2(0.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(45.0f));

		Enemy* enemy2 = new Enemy(glm::vec2(1.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 1.0f, glm::radians(90.0f));

		Enemy* enemy3 = new Enemy(glm::vec2(2.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 2.0f, glm::radians(60.0f));

		// Add enemy objects to the engine
		addObject("enemy1", enemy1);
		addObject("enemy2", enemy2);
		addObject("enemy3", enemy3);


		listGameObjectKeys();
		listObjectCounts();
	//
	// Set callback functions
	//


	setUpdateFunction(myUpdate);
	setKeyboardHandler(myKeyboardHandler);


	// Enter main loop - this handles update and render calls
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
	return 0;
}

float enemyPhase[3] = { 1.0f, -1.0f, 0.5f };
float enemyPhaseVelocity[3] = { glm::radians(90.0f),
 glm::radians(90.0f),
 glm::radians(90.0f) };

void myUpdate(GLFWwindow* window, double tDelta) {

	GameObject2D* player = getObject("player");
	player->update(tDelta);

	GameObject2D* enemy1 = getObject("enemy1");
	enemy1->update(tDelta);
	GameObject2D* enemy2 = getObject("enemy2");
	enemy2->update(tDelta);
	GameObject2D* enemy3 = getObject("enemy3");
	enemy3->update(tDelta);

		float ventiRotationSpeed = glm::radians(90.0f);
		GameObject2D* venti = getObject("venti");
		venti->orientation += ventiRotationSpeed * tDelta;

		float catRotationSpeed = glm::radians(300.0f);
		GameObject2D* cat = getObject("cat");
		cat->orientation += catRotationSpeed * tDelta;

		
		

}

void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	// Check if the key was just pressed
	if (action == GLFW_PRESS) {

		// now check which key was pressed...
		switch (key)
		{
		case GLFW_KEY_ESCAPE:
			// If escape is pressed tell GLFW we want to close the window(and quit)
				glfwSetWindowShouldClose(window, true);
			break;
			case GLFW_KEY_W:
			keys[Key::W] = true;
			break;

			case GLFW_KEY_S:
				keys[Key::S] = true;
				break;

			case GLFW_KEY_D:
				keys[Key::D] = true;
				break;

			case GLFW_KEY_A:
				keys[Key::A] = true;
				break;





		}
	}
	// If not pressed, check the key has just been released
	else if (action == GLFW_RELEASE) {
		// handle key release events
		switch (key)
		{
		case GLFW_KEY_W:
			keys[Key::W] = false;
			break;

		case GLFW_KEY_S:
			keys[Key::S] = false;
			break;

		case GLFW_KEY_D:
			keys[Key::D] = false;
			break;

		case GLFW_KEY_A:
			keys[Key::A] = false;
			break;
		}

		// handle key release events
	}
}



/// GOT UP TO 8.3 (add gravity)