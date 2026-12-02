#include "Window.h"
#include "Camera.h"

namespace Callbacks
{
	static void framebuffer_size_callback(GLFWwindow* window, int width, int height)
	{
		glViewport(0, 0, width, height);
		Config::width = width;
		Config::height = height;
	}

	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
	{
		
		Window* win = (Window*)(glfwGetWindowUserPointer(window));

		if (win)
		{
			win->OnKeyEvent(key, action);
		}

		if (action != GLFW_PRESS && action != GLFW_REPEAT)
		{
			return;
		}


		if (key == GLFW_KEY_UP)
		{
			if (Config::mix == 1.0f)
			{
				return;
			}
			
			if ((1.0f - Config::mix) < 0.05f)
			{
				Config::mix += 1.0f - Config::mix;
				std::cout << Config::mix << std::endl;
				return;
			}

			Config::mix += 0.05f;
			std::cout << Config::mix << std::endl;
		}

		if (key == GLFW_KEY_DOWN)
		{
			if (Config::mix == 0.0f)
			{
				return;
			}

			if (Config::mix < 0.05f)
			{
				Config::mix -= Config::mix;
				std::cout << Config::mix << std::endl;
				return;
			}

			Config::mix -= 0.05f;
			std::cout << Config::mix << std::endl;
		}

		if (key == GLFW_KEY_ESCAPE)
		{
			glfwSetWindowShouldClose(window, true);
		}
	}


	static void mouse_callback(GLFWwindow* window, double xpos, double ypos)
	{
		Window* win = (Window*)(glfwGetWindowUserPointer(window));

		if (win)
		{
			win->OnMouseEvent(xpos, ypos);
		}
	}

	static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
	{
		Window* win = (Window*)(glfwGetWindowUserPointer(window));

		if (win)
		{
			win->OnScrollEvent(xoffset, yoffset);
		}
	}
}

Window::~Window()
{
	glfwDestroyWindow(window_);
}

void Window::DestroyWindow()
{
	glfwDestroyWindow(window_);
	window_ = nullptr;
}

void Window::GLFWInit()
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
}

GLFWwindow* Window::InitWindow(int width, int height, const char* title, GLFWmonitor* monitor, GLFWwindow* share)
{
	if (window_)
	{
		DestroyWindow();
	}

	window_ = glfwCreateWindow(width, height, title, monitor, share);

	if (window_ == nullptr)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return nullptr;
	}

	glfwMakeContextCurrent(window_);

	return window_;
}

GLFWwindow* Window::GetWindow() const
{
	return window_;
}

void Window::SetViewPortSize(GLint x, GLint y, GLsizei width, GLsizei height)
{
	glViewport(x, y, width, height);
}

void Window::SetViewPortSize()
{
	int width, height;

	glfwGetFramebufferSize(window_, &width, &height);
	glViewport(0, 0, width, height);
}

void Window::SetCallbacks()
{
	glfwSetWindowUserPointer(window_, this);

	glfwSetFramebufferSizeCallback(window_, Callbacks::framebuffer_size_callback);

	glfwSetKeyCallback(window_, Callbacks::key_callback);

	glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(window_, Callbacks::mouse_callback);

	glfwSetScrollCallback(window_, Callbacks::scroll_callback);
}

void Window::OnKeyEvent(int key, int action)
{
	if (key < 0 || key > GLFW_KEY_LAST)
	{
		return;
	}

	if (action == GLFW_PRESS)
	{
		keys_[key] = true;
	}

	if (action == GLFW_RELEASE)
	{
		keys_[key] = false;
	}
}

void Window::OnMouseEvent(double xpos, double ypos)
{
	if (firstMouse)
	{
		mouselastX_ = xpos;
		mouselastY_ = ypos;
		firstMouse = false;
		return;
	}

	mouseDeltaX += float(xpos - mouselastX_);
	mouseDeltaY += float(-(ypos - mouselastY_));

	mouselastX_ = xpos;
	mouselastY_ = ypos;
}

void Window::OnScrollEvent(float xoffset, float yoffset)
{
	fovOffset += yoffset;
}

void Window::ProccessCameraInput(Camera& camera, float deltaTime)
{

	if (mouseDeltaX != 0.0f || mouseDeltaY != 0.0f)
	{
		camera.MoveMouse(mouseDeltaX, mouseDeltaY);

		mouseDeltaX = 0.0f;
		mouseDeltaY = 0.0f;
	}

	if (fovOffset != 0.0f)
	{
		camera.Zoom(fovOffset);

		fovOffset = 0.0f;
	}


	if (keys_[GLFW_KEY_W])
		camera.Move(CameraMovement::Forward, deltaTime);

	if (keys_[GLFW_KEY_S])
		camera.Move(CameraMovement::Backward, deltaTime);

	if (keys_[GLFW_KEY_D])
		camera.Move(CameraMovement::Right, deltaTime);

	if (keys_[GLFW_KEY_A])
		camera.Move(CameraMovement::Left , deltaTime);

	if (keys_[GLFW_KEY_N])
		Config::rotate += 0.5f;

	if (keys_[GLFW_KEY_M])
		Config::rotate -= 0.5f;
}

Window& Window::operator=(Window&& other)
{
	if (this != &other)
	{
		DestroyWindow();

		window_ = other.window_;
		other.window_ = nullptr;
	}

	return *this;
}