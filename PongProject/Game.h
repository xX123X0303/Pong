#ifndef GAME_CLASS_H
#define GAME_CLASS_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>

enum GAMESTATE { PLAYING, COUNTDOWN };

class Game
{
	public:
		glm::vec3 paddlePlayerPos, paddleOpponentPos, ballPos;
		glm::vec3 playerCurrentDir, opponentCurrentDir, ballCurrentDir;
		int playerScore, opponentScore;
		float paddleSizeX = 0.02f;
		float paddleSizeY = 0.25f;
		float ballSizeX = 0.02f;
		float ballSizeY = 0.03f;
		float paddleSpeed = 1.0f;
		float ballSpeed = 8.0f;

		float countdownTimer;

		Game();
		void Update(float deltaTime);
		void ProcessInput(GLFWwindow* window);

	private:
		void paddleUpdate(float deltaTime);
		void ballUpdate(float deltaTime);
};

#endif