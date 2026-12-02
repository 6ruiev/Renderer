#pragma once
#include <GLFW/glfw3.h>
#include <iostream>
#include "Config.h"

class Camera;

class Window 
{
public:
	~Window();

	void DestroyWindow();
	
	void GLFWInit();
	GLFWwindow* InitWindow(int width, int height, const char* title, GLFWmonitor* monitor, GLFWwindow* share);
	GLFWwindow* GetWindow() const;

	void SetViewPortSize(GLint x, GLint y, GLsizei width, GLsizei height);
	void SetViewPortSize();
	void SetCallbacks();

	void OnKeyEvent(int key, int action);
	void OnMouseEvent(double xpos, double ypos);
	void OnScrollEvent(float xoffset, float yoffset);
	void ProccessCameraInput(Camera& camera, float deltaTime);

	Window& operator=(Window&& other);

private:
	GLFWwindow* window_ = nullptr;

	bool keys_[GLFW_KEY_LAST + 1]{};

	bool firstMouse = true;
	double mouselastX_ = 0.0;
	double mouselastY_ = 0.0;

	float mouseDeltaX = 0.0f;
	float mouseDeltaY = 0.0f;

	float fovOffset = 0.0f;
};

