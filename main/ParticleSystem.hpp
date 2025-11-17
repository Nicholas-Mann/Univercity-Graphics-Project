#pragma once

#include <vector>
#include <glad/glad.h>
#include "../vmlib/vec3.hpp"
#include "../vmlib/vec4.hpp"
#include "../vmlib/mat44.hpp"
#include "camera.hpp"
#include "Particle.hpp"

class ParticleSystem {
public:
    ParticleSystem(size_t maxParticles, char* fileName, GLuint shader, float spread, float speed, Vec3f direction);
    void update(float deltaTime, Camera camera);
    void render(Mat44f projection, Mat44f cameraProjection, Camera camera, GLuint prog, Vec3f globalLightDir, Light lights[]);
    void emit(const Vec3f& position, const Vec3f& velocity, const Vec4f colour, float size, float ttl);
    void set_position(Vec3f position) {
        this->m_position = position;
    }
    void set_rotation(Vec3f rotation) {
        this->m_rotation = rotation;
    }
    void set_scale(Vec3f scale) {
        this->m_scale = scale;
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
    float randomFloat(float a, float b) {
        return a + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (b - a)));
    }
    Vec3f calculate_veclocity(Vec3f velocity, float localSpeed) {
        float xVelocity = randomFloat(-spread, spread);
        float yVelocity = randomFloat(-spread, spread);
        float zVelocity = randomFloat(-spread, spread);
		Vec3f randomVelocity = { xVelocity, yVelocity, zVelocity };
        randomVelocity = normalize(randomVelocity) / (1 / spread);
		randomVelocity = normalize(randomVelocity + normalize(velocity));
		randomVelocity = randomVelocity * localSpeed;
        
		randomVelocity = rotateVector(randomVelocity, m_rotation);

        return randomVelocity;
    }

private:
    Vec3f m_position;
    Vec3f m_rotation;
    Vec3f m_scale;
    std::vector<Particle> particles;
    size_t maxParticles = 1000;
	GLuint prog;
    GLuint textureID;
    GLuint positionVBO, textureVBO, colourVBO, normalVBO , vao;
    std::size_t vertexCount = 0;
	float spread = 0.1f;
	float speed = 1.f;
    Vec3f direction;

	float particleSize = 1.1f;
	Mat44f lookAt;

    void initialize(char* fileName, GLuint shader, float spread);
};
