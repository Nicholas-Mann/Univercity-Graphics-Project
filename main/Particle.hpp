#pragma once

#include "../vmlib/vec3.hpp"
#include "../vmlib/vec4.hpp"
#include <glad/glad.h>
#include <vector>
#include "Light.hpp"
#include "camera.hpp"

class Particle{
public:
	Particle(Vec3f startPos, Vec3f startVelocikty, Vec4f startColour, float size, float ttl);
	~Particle();
	void update(float deltaTime, Camera camera);
	std::vector<Vec3f> get_new_positions() {
		return positions;
	}
	std::vector<Vec4f> get_new_colours() {
		return colours;
	}
	void update_time_alive(float deltaTime) {
		time_alive += deltaTime;
	}
	bool is_alive() {
		return time_alive < max_time_alive;
	}

private:
	Vec3f position;
	Vec3f velocity;
	Vec4f colour;
	float max_time_alive = 1000;
	float time_alive = 0;
	float size;

	std::vector<Vec3f> positions;
	std::vector<Vec4f> colours;
};

