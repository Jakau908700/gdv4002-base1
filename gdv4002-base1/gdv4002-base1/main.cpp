#include "Engine.h"


// Function prototypes
void myUpdate(GLFWwindow* window, double tDelta);


// Global Variables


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

		addObject("cat", 
			glm::vec2(2.0f, -1.0f),
			glm::radians(26.0f),
			glm::vec2(0.2f, 0.2f), 
			"Resources\\Textures\\awesomecat1.png");

		addObject("player", glm::vec2(-1.5f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), "Resources\\Textures\\player1_ship.png");

		addObject("jq", glm::vec2(0.0f, 0.0f), 0.0f, glm::vec2(0.75f, 0.75f), "Resources\\Textures\\jq.png");

		addObject("jq", glm::vec2(1.0f, 0.0f), 0.0f, glm::vec2(0.75f, 0.75f), "Resources\\Textures\\jq.png");

		addObject("jq", glm::vec2(2.0f, 0.0f), 0.0f, glm::vec2(0.75f, 0.75f), "Resources\\Textures\\jq.png");


		listGameObjectKeys();
		listObjectCounts();
	//
	// Set callback functions
	//
	setUpdateFunction(myUpdate);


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

		float ventiRotationSpeed = glm::radians(90.0f);
		GameObject2D* venti = getObject("venti");
		venti->orientation += ventiRotationSpeed * tDelta;

		float catRotationSpeed = glm::radians(300.0f);
		GameObject2D* cat = getObject("cat");
		cat->orientation += catRotationSpeed * tDelta;

		GameObjectCollection jqObjects = getObjectCollection("jq");

		for (int i = 0; i < jqObjects.objectCount; i++)
		{
			jqObjects.objectArray[i]->position.y = sinf(enemyPhase[i]); // assume phase stored in radians so no conversion needed
			enemyPhase[i] += enemyPhaseVelocity[i] * tDelta;
		}
}
