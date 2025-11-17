#include "ParticleSystem.hpp"
#include <GLFW/glfw3.h>
#include <stb_image.h>
#include "camera.hpp"
#include "loadobj.hpp"
#include "../vmlib/mat44.hpp"
#include "../vmlib/mat33.hpp"
#include "../support/error.hpp"
#include "../support/program.hpp"
#include "../support/checkpoint.hpp"
#include "../support/debug_output.hpp"
#include <cstdlib>
#include <cmath>

ParticleSystem::ParticleSystem(size_t maxParticles, char* fileName, GLuint shader, float spread, float speed, Vec3f direction){
	this->maxParticles = maxParticles;
    initialize(fileName, shader, spread);
	m_position = { 0.f, 0.f, 0.f };
	m_rotation = { 0.f, 0.f, 0.f };
	m_scale = { 1.f, 1.f, 1.f };
	this->speed = speed;
	this->direction = direction;
}

void ParticleSystem::initialize(char* fileName, GLuint shader, float spread) {
    // Load particle texture
    textureID = load_texture_2d(fileName);

	this->spread = spread;

	prog = shader;

	std::vector<Vec3f> positions;
	std::vector<Vec2f> texcoords;
	std::vector<Vec4f> colours;

    // Generate VAO and VBO

	for (int i = 0; i < (int)maxParticles; i++) {
		float ttl = randomFloat(0.1, 10);

		emit(Vec3f{ 0.f, 0.f, 0.f }, calculate_veclocity(direction, speed), Vec4f{1,1,1,0}, 0.1, ttl);
	}

	for (int i = 0; i < (int)particles.size(); i++) {
		std::vector<Vec3f> particlePositions = particles[i].get_new_positions();
		positions.insert(positions.end(), particlePositions.begin(), particlePositions.end());

		std::vector<Vec4f> particleColours = particles[i].get_new_colours();
		colours.insert(colours.end(), particleColours.begin(), particleColours.end());

		texcoords.push_back(Vec2f{ 0.f, 0.f });
		texcoords.push_back(Vec2f{ 1.f, 0.f });
		texcoords.push_back(Vec2f{ 0.f, 1.f });
		texcoords.push_back(Vec2f{ 0.f, 1.f });
		texcoords.push_back(Vec2f{ 1.f, 1.f });		
		texcoords.push_back(Vec2f{ 1.f, 0.f });
	}

	vertexCount = positions.size();

	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	glGenBuffers(1, &positionVBO);
	glBindBuffer(GL_ARRAY_BUFFER, positionVBO);
	glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(Vec3f), positions.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	glGenBuffers(1, &textureVBO);
	glBindBuffer(GL_ARRAY_BUFFER, textureVBO);
	glBufferData(GL_ARRAY_BUFFER, texcoords.size() * sizeof(Vec2f), texcoords.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);

	glGenBuffers(1, &colourVBO);
	glBindBuffer(GL_ARRAY_BUFFER, colourVBO);
	glBufferData(GL_ARRAY_BUFFER, colours.size() * sizeof(Vec4f), colours.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(2);

	//glGenBuffers(1, &normalVBO);
	//glBindBuffer(GL_ARRAY_BUFFER, normalVBO);
	//glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(Vec3f), normals.data(), GL_STATIC_DRAW);
	//glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, 0);
	//glEnableVertexAttribArray(2);

	// unbind buffers
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}


void ParticleSystem::emit(const Vec3f& position, const Vec3f& velocity, const Vec4f colour, float size, float ttl) {
    if (particles.size() < maxParticles) {
		Particle p = Particle(position, velocity, colour, size, ttl);
		particles.push_back(p);
    }
}

void ParticleSystem::update(float deltaTime, Camera camera) {   
    std::vector<Vec3f> positions;
    std::vector<Vec3f> normals;
    std::vector<Vec4f> colours;

	for (int i = 0; i < (int)particles.size(); i++) {
		particles[i].update_time_alive(deltaTime);
		if (!particles[i].is_alive()) {
			particles.erase(particles.begin() + i);

			emit(Vec3f{ 0.f, 0.f, 0.f }, calculate_veclocity(direction, speed), Vec4f{ 1, 1, 1, 1 }, 0.1, 10);
		}
	}

    for (int i = 0; i < (int)particles.size(); i++) {
		particles[i].update(deltaTime, camera);

        std::vector<Vec3f> particlePositions = particles[i].get_new_positions();
        positions.insert(positions.end(), particlePositions.begin(), particlePositions.end());

        std::vector<Vec4f> particleColours = particles[i].get_new_colours();
        colours.insert(colours.end(), particleColours.begin(), particleColours.end());
    }

	vertexCount = positions.size();

	glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, positionVBO);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(Vec3f), positions.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, colourVBO);
    glBufferData(GL_ARRAY_BUFFER, colours.size() * sizeof(Vec4f), colours.data(), GL_STATIC_DRAW);

	glBindVertexArray(0);

    //glBindBuffer(GL_ARRAY_BUFFER, normalVBO);
    //glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(Vec3f), normals.data(), GL_STATIC_DRAW);
}

void ParticleSystem::render(Mat44f projection, Mat44f cameraProjection, Camera camera, GLuint prog, Vec3f globalLightDir, Light lights[]) {
	Mat44f model = make_translation(this->m_position);
	model = model * make_scaling(this->m_scale.x, this->m_scale.y, this->m_scale.z);

	Mat44f modelPos = projection * model;

	Mat44f mvp = cameraProjection * modelPos;

	glUseProgram(prog);

	glEnable(GL_BLEND);
	glDepthMask(GL_FALSE);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textureID);

	glUniformMatrix4fv(glGetUniformLocation(prog, "uProjCameraWorld"), 1, GL_TRUE, mvp.v);

	//this->m_material.useMaterial(prog);

	glBindVertexArray(vao);
	glDrawArrays(GL_TRIANGLES, 0, (GLsizei)this->vertexCount);

	glBindTexture(GL_TEXTURE_2D, 0);
	glDisable(GL_BLEND);
	glDepthMask(GL_TRUE);
	glBindVertexArray(0);
	glUseProgram(0);
}
