#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

enum class CameraMovement
{
	Forward,
	Backward,
	Right,
	Left
};

class Camera
{
public:
	Camera(const glm::vec3& cameraPos, const glm::vec3& cameraFront, const glm::vec3& worldUp);

	void Move(CameraMovement direction, float deltaTime);
	void MoveMouse(float xoffset, float yoffset);
	void Zoom(float zoomValue);

	glm::mat4 GetViewMatrix() const;
	float getFov() const;

private:
	glm::vec3 cameraPos_;
	glm::vec3 cameraFront_;
	glm::vec3 worldUp_;

	float speed_ = 2.5f;
	float yaw = -90.0f;
	float pitch = 0.0f;
	float sensetivity = 0.1f;
	float fov = 90.0f;
};