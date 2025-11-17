#pragma once

#include "simple_mesh.hpp"
#include "Material.hpp"
#include "Light.hpp"
#include "camera.hpp"
#include "ParticleSystem.hpp"
#include "../vmlib/mat44.hpp"
#include "../vmlib/mat33.hpp"
#include "../support/error.hpp"
#include "../support/program.hpp"
#include "../support/checkpoint.hpp"
#include "../support/debug_output.hpp"

class Object
{
public:
	Object(Vec3f position, Vec3f rotation);
	~Object();
	void add_mesh(SimpleMeshData meshData);
	void add_Object(Object *object);
	void set_position(Vec3f position) {
		this->m_position = position;
	}
	void set_rotation(Vec3f rotation) {
		this->m_rotation = rotation;
	}
	void set_scale(Vec3f scale) {
		this->m_scale = scale;
	}
	void set_material(Material material) {
		this->m_material = material;
	}
	Vec3f get_position() {
		return this->m_position;
	}
	Vec3f get_rotation() {
		return this->m_rotation;
	}
	Vec3f get_scale() {
		return this->m_scale;
	}
	Material get_material() {
		return this->m_material;
	}
	void generate_mesh();
	void generate_mesh_textured();
	void draw(Mat44f projection, Mat44f cameraProjection, Camera camera, GLuint prog, Vec3f globalLightDir, Light lights[]);
	void draw_textured(Mat44f projection, Mat44f cameraProjection, Camera camera, GLuint prog, GLuint texturePos, Vec3f globalLightDir, Light lights[]);

private:
	Vec3f m_position = Vec3f{ 0.f, 0.f, 0.f };
	Vec3f m_rotation = Vec3f{ 0.f, 0.f, 0.f };
	Vec3f m_scale = Vec3f{ 0.f, 0.f, 0.f };
	SimpleMeshData m_meshData;
	GLuint vao = 0;
	std::size_t vertexCount = 0;
	std::vector<Object *> m_objects;
	Material m_material;
};

