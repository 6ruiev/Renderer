#pragma once
#include <glm/glm.hpp>

namespace Config
{
	inline float x_offset = 0.0f;
	inline float y_offset = 0.0f;
	inline float mix = 0.0f;

	inline float rotate = 0.0f;

	inline float width = 800.0f;
	inline float height = 600.0f;

	inline glm::vec3 cameraPos(0.0f, 0.0f, 5.0f);
	inline glm::vec3 cameraFront(0.0f, 0.0f, -1.0f);
	inline glm::vec3 worldUp(0.0f, 1.0f, 0.0f);

	inline float currentFrame = 0.0f;
	inline float deltaTime = 0.0f;
	inline float lastFrame = 0.0f;
}