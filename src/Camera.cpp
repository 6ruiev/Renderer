#include "Camera.h"

Camera::Camera(const glm::vec3& cameraPos, const glm::vec3& cameraFront, const glm::vec3& worldUp)
{
	cameraPos_ = cameraPos;
	cameraFront_ = glm::normalize(cameraFront);
	worldUp_ = glm::normalize(worldUp);
}

void Camera::Move(CameraMovement direction, float deltaTime)
{
	float velocity = speed_ * deltaTime;

	glm::vec3 right = glm::normalize(glm::cross(cameraFront_, worldUp_));

	switch (direction)
	{
	case CameraMovement::Forward:
		cameraPos_ += cameraFront_ * velocity;
		break;

	case CameraMovement::Backward:
		cameraPos_ -= cameraFront_ * velocity;
		break;

	case CameraMovement::Right:
		cameraPos_ += right * velocity;
		break;

	case CameraMovement::Left:
		cameraPos_ -= right * velocity;
		break;
	}
}

void Camera::MoveMouse(float xoffset, float yoffset)
{
	yaw += xoffset * sensetivity;
	pitch += yoffset * sensetivity;

	pitch = glm::clamp(pitch, -89.0f, 89.0f);

	glm::vec3 direction;

	direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	direction.y = sin(glm::radians(pitch));
	direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

	cameraFront_ = glm::normalize(direction);
}

void Camera::Zoom(float offSet)
{
	fov -= offSet;

	fov = glm::clamp(fov, 1.0f, 120.0f);
}

glm::mat4 Camera::GetViewMatrix() const
{
	return glm::lookAt(cameraPos_, cameraPos_ + cameraFront_, worldUp_);
}

float Camera::getFov() const
{
	return fov;
}