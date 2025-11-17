#include "camera.hpp"

Camera::Camera(float m_fov, float m_near, float m_far, Vec3f pos, bool movement_contorls) {
    this->m_fov = DegreesToRadians(m_fov);
    this->m_near = m_near;
    this->m_far = m_far;
	this->m_position = pos;
	this->m_rotation = { 0.f, 0.f, 0.f };
	this->m_movement_contorls = movement_contorls;
}

void Camera::updateKeyboard(GLFWwindow* window, float detltaTime, InputHandler* inputHandler) {
	if (!m_movement_contorls) {
		return;
	}

	float speed = 1.0f * detltaTime;

	// Calculate falword Vectors
	Vec3f forward = { 0, 0, 0 };
	forward.x = std::cos(DegreesToRadians(m_rotation.x)) * sin(DegreesToRadians(m_rotation.y));
	forward.y = -std::sin(DegreesToRadians(m_rotation.x));
	forward.z = -std::cos(DegreesToRadians(m_rotation.x)) * cos(DegreesToRadians(m_rotation.y));
	forward = normalize(forward);

	// Print falword
	//std::printf("x: %f, y: %f, Z: %f\n", forward.x, forward.y, forward.z);

	// Calculate right Vectors
	Vec3f right = cross(forward, Vec3f{ 0.f,1.f,0.f });
	right = normalize(right);
	Vec3f up = cross(right, forward);
	up = normalize(up);

	// Print up
	//std::printf("x: %f, y: %f, Z: %f\n", up.x, up.y, up.z);

	// is shift pressed? Yes speed up
	if (inputHandler->isKeyHeld(GLFW_KEY_LEFT_SHIFT)) {
		speed = speed * 2;
	}
	// is control pressed? Yes slow down
	if (inputHandler->isKeyHeld(GLFW_KEY_LEFT_CONTROL)) {
		speed = speed * 0.5;
	}
	// is W pressed? Yes move forward
	if (inputHandler->isKeyHeld(GLFW_KEY_W)) {
		this->m_position += forward * speed;
	}
	// is S pressed? Yes move backward
	if (inputHandler->isKeyHeld(GLFW_KEY_S)) {
		this->m_position -= forward * speed;
	}
	// is A pressed? Yes move left
	if (inputHandler->isKeyHeld(GLFW_KEY_A)) {
		this->m_position -= right * speed;
	}
	// is D pressed? Yes move right
	if (inputHandler->isKeyHeld(GLFW_KEY_D)) {
		this->m_position += right * speed;
	}
	// is Q pressed? Yes move up
	if (inputHandler->isKeyHeld(GLFW_KEY_Q)) {
		this->m_position += up * speed;
	}
	// is E pressed? Yes move down
	if (inputHandler->isKeyHeld(GLFW_KEY_E)) {
		this->m_position -= up * speed;
	}

	// Print the coords of the camera
	//std::printf("x: %f, y: %f, Z: %f\n", m_position.x, m_position.y, m_position.z);
}

void Camera::updateMousePos(GLFWwindow* window, float detltaTime, InputHandler* inputHandler) {
	if (!m_movement_contorls) {
		return;
	}

	float speed = 5.f * detltaTime;
	this->m_rotation.y += (inputHandler->getMouseRelitiveX()) * speed;
	this->m_rotation.x -= (inputHandler->getMouseRelitiveY()) * speed;

	if (m_rotation.x > 89.0f) m_rotation.x = 89.0f;
	if (m_rotation.x < -89.0f) m_rotation.x = -89.0f;
}

void Camera::updateMouseInput(GLFWwindow* window, float detltaTime, InputHandler* inputHandler) {

}