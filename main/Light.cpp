#include "Light.hpp"

Light::Light(Vec3f m_position, Vec3f m_colour, float m_intensity) {
	this->m_position = m_position;
	this->m_colour = m_colour;
	this->m_intensity = m_intensity;
}

Light::~Light() {
}

void Light::renderLight(GLuint prog, int lightIndex) {
    std::string baseName = "uLights[" + std::to_string(lightIndex) + "]";

    // Set position
    glUniform3fv(glGetUniformLocation(prog, (baseName + ".position").c_str()), GL_TRUE, &this->m_position.x);

    // Set color
	glUniform3fv(glGetUniformLocation(prog, (baseName + ".color").c_str()), GL_TRUE, &this->m_colour.x);

    // Set scalar values
	glUniform1f(glGetUniformLocation(prog, (baseName + ".intensity").c_str()), this->m_intensity);
}

