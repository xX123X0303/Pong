#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include "shaderClass.h"
#include "VBO.h"
#include "VAO.h"
#include "Game.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

const int SCR_WIDTH = 1200;
const int SCR_HEIGHT = 800;


void framebuffer_size_callback(GLFWwindow* window, int width, int height);

int main()
{
	if(!glfwInit()) return -1;
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Pong", NULL, NULL);
	if (window == NULL) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to load GLAD function" << std::endl;
		return -1;
	}

	float paddleSize[] = {
		-0.02f, -0.25f, 0.0f,
		 0.02f, -0.25f, 0.0f,
		 0.02f,  0.25f, 0.0f,

		-0.02f, -0.25f, 0.0f,
		-0.02f,  0.25f, 0.0f,
		 0.02f,  0.25f, 0.0f
	};

	float ballSize[] = {
		-0.02f, -0.03f, 0.0f,
		 0.02f, -0.03f, 0.0f,
		 0.02f,  0.03f, 0.0f,

		-0.02f, -0.03f, 0.0f,
		-0.02f,  0.03f, 0.0f,
		 0.02f,  0.03f, 0.0f
	};

	Shader shaderProgram("default.vert", "default.frag");

	VAO VAO1, VAO2;

	VAO1.Bind();
	VBO VBO1(paddleSize, sizeof(paddleSize));
	VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, 3 * sizeof(float), (void*)0);
	
	VAO2.Bind();
	VBO VBO2(ballSize, sizeof(ballSize));
	VAO2.LinkAttrib(VBO2, 0, 3, GL_FLOAT, 3 * sizeof(float), (void*)0);

	Game pong;

	while (!glfwWindowShouldClose(window))
	{
		float currentTimer = glfwGetTime();
		static float lastTime = 0.0f;
		float deltaTime = currentTimer - lastTime;
		lastTime = currentTimer;

		pong.ProcessInput(window);
		pong.Update(deltaTime);

		std::string display_score = "     " + std::to_string(pong.playerScore) + " : " + std::to_string(pong.opponentScore);

		if (pong.countdownTimer >= 0.0f) {
			std::string title = "Statring in..." + std::to_string((int)ceil(pong.countdownTimer)) + display_score;
			glfwSetWindowTitle(window, title.c_str());
		} else {
			std::string title = "Pong" + display_score;
			glfwSetWindowTitle(window, title.c_str());
		}

		glClearColor(0.074f, 0.066f, 0.392f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glm::mat4 playerModel = glm::translate(glm::mat4(1.0f), pong.paddlePlayerPos);
		glm::mat4 opponentModel = glm::translate(glm::mat4(1.0f), pong.paddleOpponentPos);
		glm::mat4 ballModel = glm::translate(glm::mat4(1.0f), pong.ballPos);

		shaderProgram.Use();

		VAO1.Bind();
		shaderProgram.SetMat4("transform", playerModel);
		glDrawArrays(GL_TRIANGLES, 0, 6);
		shaderProgram.SetMat4("transform", opponentModel);
		glDrawArrays(GL_TRIANGLES, 0, 6);

		VAO2.Bind();
		shaderProgram.SetMat4("transform", ballModel);
		glDrawArrays(GL_TRIANGLES, 0, 6);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	VAO1.Delete();
	VBO1.Delete();
	shaderProgram.Delete();

	std::string winner = (pong.playerScore == pong.opponentScore) ? "TIED" :
		(pong.playerScore > pong.opponentScore) ? "PLAYER WIN" : "OPPONENT WIN";
	std::cout << winner << std::endl;
	std::cout << std::to_string(pong.playerScore) + " : " + std::to_string(pong.opponentScore) << std::endl;

	glfwTerminate();
	return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

