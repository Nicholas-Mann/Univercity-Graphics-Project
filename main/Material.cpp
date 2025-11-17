#include "Material.hpp"

Material::Material() {
	this->m_ambient = 0.1f;
	this->m_diffuse = 0.9f;
	this->m_specular = 0.9f;
	this->m_emissive = Vec3f{ 0.f, 0.f, 0.f };
	this->m_shininess = 0.9f;
}

Material::Material(float m_ambient, float m_diffuse, float m_specular, float m_shininess, Vec3f m_emissive) {
	this->m_ambient = m_ambient;
	this->m_diffuse = m_diffuse;
	this->m_specular = m_specular;
	this->m_emissive = m_emissive;
	this->m_shininess = m_shininess;
}

Material::~Material() {
}

void Material::useMaterial(GLuint prog) {
	glUniform1f(glGetUniformLocation(prog, "uMaterialAmbient"), this->m_ambient);
	glUniform1f(glGetUniformLocation(prog, "uMaterialDiffuse"), this->m_diffuse);
	glUniform1f(glGetUniformLocation(prog, "uMaterialSpec"), this->m_specular);
	glUniform3fv(glGetUniformLocation(prog, "uMaterialEmissive"), GL_TRUE, &this->m_emissive.x);
	glUniform1f(glGetUniformLocation(prog, "uMaterialShininess"), this->m_shininess);
}