#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <numbers>
#include <typeinfo>
#include <stdexcept>

#include <cstdio>
#include <cstdlib>

#include "../support/error.hpp"
#include "../support/program.hpp"
#include "../support/checkpoint.hpp"
#include "../support/debug_output.hpp"

#include "../vmlib/vec4.hpp"
#include "../vmlib/mat44.hpp"

#include "defaults.hpp"
#include "InputHandler.hpp"

class Camera
{
public:
	Camera(float m_fov, float m_near, float m_far, Vec3f startPos, bool movement_contorls);

	void set_fov(float fov) {
		this->m_fov = DegreesToRadians(fov);
	}
	void set_near(float near) {
		this->m_near = near;
	}
	void set_far(float far) {
		this->m_far = far;
	}
	void set_position(Vec3f position) {
      	this->m_position = position;
    }
	void set_rotation(Vec3f rotation) {
		this->m_rotation = rotation;
	}
	void set_movement_controls(bool movement_controls) {
		this->m_movement_contorls = movement_controls;
	}
	float get_fov() {
		return this->m_fov;
	}
	float get_near() {
		return this->m_near;
	}
	float get_far() {
		return this->m_far;
	}
    Vec3f& get_position() {
		return this->m_position;
	}
	Vec3f get_rotation() {
		return this->m_rotation;
	}
	bool get_movement_controls() {
		return this->m_movement_contorls;
	}
	Vec3f get_forward() {

		return forward;
	}
	Vec3f get_right() {

		return right;
	}
	Vec3f get_up() {
		return up;
	}
	Mat44f get_projection(float width, float height) {
		forward = { 0, 0, 0 };
		forward.x = std::cos(DegreesToRadians(this->m_rotation.x)) * sin(DegreesToRadians(this->m_rotation.y));
		forward.y = -std::sin(DegreesToRadians(this->m_rotation.x));
		forward.z = -std::cos(DegreesToRadians(this->m_rotation.x)) * cos(DegreesToRadians(this->m_rotation.y));
		forward = normalize(forward);

		right = cross(forward, Vec3f{ 0.f,1.f,0.f });
		right = normalize(right);

		up = cross(right, forward);
		up = normalize(up);


		float f = 1.0f / std::tan(this->m_fov / 2.0f);
        Mat44f cameraProjectionn = make_perspective_projection(f, width / height, this->m_near, this->m_far);
		Mat44f cameraPos = make_translation(-this->m_position);
		Mat44f cameraRot = make_rotation_x(DegreesToRadians(this->m_rotation.x)) * make_rotation_y(DegreesToRadians(this->m_rotation.y)) * make_rotation_z(DegreesToRadians(this->m_rotation.z));
        return cameraProjectionn * cameraRot * cameraPos;
	}
	Mat44f get_look_at(float width, float height, Vec3f lookAtPos) {
		forward = normalize(lookAtPos - this->m_position);
		right = normalize(cross(forward, Vec3f{ 0.f,1.f,0.f }));
		up = normalize(cross(right, forward));
		Mat44f lookAt = {
			right.x, right.y, right.z, -dot(right, this->m_position),
			up.x, up.y, up.z, -dot(up, this->m_position),
			-forward.x, -forward.y, -forward.z, dot(forward, this->m_position),
			0.f, 0.f, 0.f, 1.f
		};

		// Rotate the camera to look at the object


		float f = 1.0f / std::tan(this->m_fov / 2.0f);
		Mat44f cameraProjectionn = make_perspective_projection(f, width / height, this->m_near, this->m_far);
		return cameraProjectionn * lookAt;
	}
    void updateKeyboard(GLFWwindow* window, float detltaTime, InputHandler* inputHandler);
	void updateMousePos(GLFWwindow* window, float detltaTime, InputHandler* inputHandler);
	void updateMouseInput(GLFWwindow* window, float detltaTime, InputHandler* inputHandler);

private:
	float m_fov;
	float m_near;
	float m_far;
	Vec3f forward;
	Vec3f right;
	Vec3f up;
    Vec3f m_position;
	Vec3f m_rotation;
	bool m_movement_contorls = true;
};

#endif // CAMERA_HPP
