#include "Game.h"

Game::Game() :
	paddlePlayerPos(-0.9f, 0.0f, 0.0f),
	playerCurrentDir(0.0f, 0.0f, 0.0f),
	paddleOpponentPos(0.9f, 0.0f, 0.0f),
	opponentCurrentDir(0.0f, 0.0f, 0.0f),
	ballPos(0.0f, 0.0f, 0.0f),             
	ballCurrentDir(0.2f, 0.08f, 0.0f),     
	playerScore(0),                        
	opponentScore(0),                      
	countdownTimer(3.0f) {}

void Game::Update( float deltaTime)
{
	if (countdownTimer >= 0.0f) {
		countdownTimer -= deltaTime;
	}

	paddleUpdate(deltaTime);
	ballUpdate(deltaTime);
}

void Game::ProcessInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) playerCurrentDir = { 0.0f, 1.0f, 0.0f };
	else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) playerCurrentDir = { 0.0f, -1.0f, 0.0f };
	else playerCurrentDir = { 0.0f, 0.0f, 0.0f };

	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) opponentCurrentDir = { 0.0f, 1.0f, 0.0f };
	else if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) opponentCurrentDir = { 0.0f, -1.0f, 0.0f };
	else opponentCurrentDir = { 0.0f, 0.0f, 0.0f };
}

void Game::paddleUpdate(float deltaTime)
{
	paddlePlayerPos += playerCurrentDir * paddleSpeed * deltaTime;
	if (paddlePlayerPos.y >= 0.75f) paddlePlayerPos.y = 0.75f;
	if (paddlePlayerPos.y <= -0.75f) paddlePlayerPos.y = -0.75f;

	paddleOpponentPos += opponentCurrentDir * paddleSpeed * deltaTime;
	if (paddleOpponentPos.y >= 0.75f) paddleOpponentPos.y = 0.75f;
	if (paddleOpponentPos.y <= -0.75f) paddleOpponentPos.y = -0.75f;
}

void Game::ballUpdate(float deltaTime)
{
	if (countdownTimer >= 0.0f) return;
	ballPos += ballCurrentDir * ballSpeed * deltaTime;

	if (ballPos.x >= 1.2f || ballPos.x <= -1.2f) {
		countdownTimer = 3.0f;
		ballPos = { 0.0f, 0.0f, 0.0f };
		ballCurrentDir.x = -ballCurrentDir.x;

		if (ballCurrentDir.x < 0) playerScore++;
		else opponentScore++;
	}

	if (ballPos.y >= 1.0f) {
		ballPos.y = 1.0f - ballSizeY - 0.01f;
		ballCurrentDir.y = -ballCurrentDir.y;
	}
	else if (ballPos.y <= -1.0f) {
		ballPos.y = -1.0f + ballSizeY + 0.01f;
		ballCurrentDir.y = -ballCurrentDir.y;
	}


	if (paddlePlayerPos.x - paddleSizeX < ballPos.x + ballSizeX && paddlePlayerPos.x + paddleSizeX >= ballPos.x - ballSizeX) {
		if (paddlePlayerPos.y + paddleSizeY >= ballPos.y - ballSizeY && paddlePlayerPos.y - paddleSizeY <= ballPos.y + ballSizeY) {
			ballPos.x = paddlePlayerPos.x + paddleSizeX + ballSizeX + 0.01f;
			ballCurrentDir.x = abs(ballCurrentDir.x);
		}
	}

	if (paddleOpponentPos.x + paddleSizeX >= ballPos.x - ballSizeX && paddleOpponentPos.x - paddleSizeX <= ballPos.x + ballSizeX) {
		if (paddleOpponentPos.y + paddleSizeY >= ballPos.y - ballSizeY && paddleOpponentPos.y - paddleSizeY <= ballPos.y + ballSizeY) {
			ballPos.x = paddleOpponentPos.x - paddleSizeX - ballSizeX - 0.01f;
			ballCurrentDir.x = -abs(ballCurrentDir.x);
		}
	}
}