#include "InputHandler.hpp"

InputHandler::InputHandler() {
}

InputHandler::~InputHandler() {
}

void InputHandler::handleKeyInputEvent(GLFWwindow* window, int aKey, int aAction) {
	if (aKey >= 0 && aKey <= GLFW_KEY_LAST) {
		if (aAction == GLFW_PRESS) {
			m_keys[aKey].pressed = true;
			m_keys[aKey].held = true;
		}
		else if (aAction == GLFW_RELEASE) {
			m_keys[aKey].held = false;
		}
	}
}

void InputHandler::handleMouseInputEvent(GLFWwindow* window, int aKey, int aAction) {
	if (aKey >= 0 && aKey <= GLFW_MOUSE_BUTTON_LAST) {
		if (aAction == GLFW_PRESS) {
			m_mouseButtons[aKey].pressed = true;
			m_mouseButtons[aKey].held = true;
		}
		else if (aAction == GLFW_RELEASE) {
			m_mouseButtons[aKey].held = false;
		}
	}
	if (isMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT)) {
		m_mouseActive = !m_mouseActive;
	}
}

void InputHandler::handleMouseMoveInputEvent(GLFWwindow* window, double xpos, double ypos) {
	if (m_mouseActive) {
		double x = xpos - m_windowWidth / 2;
		double y = m_windowHeight / 2 - ypos;

		m_mouse_RelitiveX = x;
		m_mouse_RelitiveY = y;

		// reset the cursor position
		glfwSetCursorPos(window, m_windowWidth / 2, m_windowHeight / 2);
	}



	m_mouseX = xpos;
	m_mouseY = ypos;
}

void InputHandler::update() {
	for (int i = 0; i <= GLFW_KEY_LAST; i++) {
		m_keys[i].pressed = false;
	}

	for (int i = 0; i <= GLFW_MOUSE_BUTTON_LAST; i++) {
		m_mouseButtons[i].pressed = false;
	}
}

bool InputHandler::isKeyPressed(int key) {
	if (key >= 0 && key <= GLFW_KEY_LAST) {
		return m_keys[key].pressed;
	}
	return false;
}

bool InputHandler::isKeyHeld(int key) {
	if (key >= 0 && key <= GLFW_KEY_LAST) {
		return m_keys[key].held;
	}
	return false;
}

bool InputHandler::isMouseButtonPressed(int button) {
	if (button >= 0 && button <= GLFW_MOUSE_BUTTON_LAST) {
		return m_mouseButtons[button].pressed;
	}
	return false;
}

bool InputHandler::isMouseButtonHeld(int button) {
	if (button >= 0 && button <= GLFW_MOUSE_BUTTON_LAST) {
		return m_mouseButtons[button].held;
	}
	return false;
}

double InputHandler::getMouseRelitiveX() {
	double x = m_mouse_RelitiveX;
	m_mouse_RelitiveX = 0;
	return x;
}

double InputHandler::getMouseRelitiveY() {
	double y = m_mouse_RelitiveY;
	m_mouse_RelitiveY = 0;
	return y;
}

double InputHandler::getMouseX() {
	return m_mouseX;
}

double InputHandler::getMouseY() {
	return m_mouseY;
}


