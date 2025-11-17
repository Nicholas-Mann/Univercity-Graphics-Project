#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

class InputHandler
{
public:
	InputHandler();
	~InputHandler();
	void handleKeyInputEvent(GLFWwindow* window, int aKey, int aAction);
	void handleMouseInputEvent(GLFWwindow* window, int aKey, int aAction);
	void handleMouseMoveInputEvent(GLFWwindow* window, double xpos, double ypos);
	void update();
	bool isKeyPressed(int key);
	bool isKeyHeld(int key);
	bool isMouseButtonPressed(int button);
	bool isMouseButtonHeld(int button);
	double getMouseRelitiveX();
	double getMouseRelitiveY();
	double getMouseX();
	double getMouseY();
	void setWindowSize(double width, double height) {
		m_windowWidth = width;
		m_windowHeight = height;
	}

	struct Button
	{
		bool pressed = false;
		bool held = false;
	};
private:
	Button m_keys[GLFW_KEY_LAST + 1];
	Button m_mouseButtons[GLFW_MOUSE_BUTTON_LAST + 1];
	double m_mouse_RelitiveX = 0.0;
	double m_mouse_RelitiveY = 0.0;
	double m_mouseX = 0.0;
	double m_mouseY = 0.0;
	double m_windowWidth = 0.0;
	double m_windowHeight = 0.0;
	bool m_mouseActive = false;
};
