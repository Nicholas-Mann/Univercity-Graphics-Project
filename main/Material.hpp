#pragma once
#include "../vmlib/mat44.hpp"
#include "../vmlib/mat33.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>

class Material
{
public:
	Material();
	Material(float m_ambient, float m_diffuse, float m_specular, float m_shininess, Vec3f m_emissive);
	~Material();

	void useMaterial(GLuint prog);

private:
	float m_ambient;
	float m_diffuse;
	float m_specular;
	Vec3f m_emissive;
	float m_shininess;
};

