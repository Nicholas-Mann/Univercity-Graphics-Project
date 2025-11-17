#pragma once

#include "../vmlib/mat44.hpp"
#include "../vmlib/mat33.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>

class Light
{
public:
	Light(Vec3f m_position, Vec3f m_colour, float m_intensity);
	~Light();

	void set_position(Vec3f position) {
		this->m_position = position;
	}
	void set_colour(Vec3f colour) {
		this->m_colour = colour;
	}
	void set_intensity(float intensity) {
		this->m_intensity = intensity;
	}
	Vec3f get_position() {
		return this->m_position;
	}
	Vec3f get_colour() {
		return this->m_colour;
	}
	float get_intensity() {
		return this->m_intensity;
	}

	void renderLight(GLuint prog, int lightIndex);

private:
	Vec3f m_position;
	Vec3f m_colour;
	float m_intensity;
};