#include "Particle.hpp"
#include <vector>

Particle::Particle(Vec3f startPos, Vec3f startVelocikty, Vec4f startColour, float size, float ttl)
{
	this->position = startPos;
	this->velocity = startVelocikty;
	this->colour = startColour; 
	this->size = size;
	this->max_time_alive = ttl;

	std::vector<Vec3f> positions;
	std::vector<Vec4f> colours;

	positions.push_back(startPos - Vec3f{ -size, -size, 0.f });
	colours.push_back(startColour);
	
	positions.push_back(startPos - Vec3f{ size, -size, 0.f });
	colours.push_back(startColour);

	positions.push_back(startPos - Vec3f{ -size, size, 0.f });
	colours.push_back(startColour);

	positions.push_back(startPos - Vec3f{ size, -size, 0.f });
	colours.push_back(startColour);

	positions.push_back(startPos - Vec3f{ size, size, 0.f });
	colours.push_back(startColour);

	positions.push_back(startPos - Vec3f{ -size, size, 0.f });
	colours.push_back(startColour);

	this->positions = positions;
	this->colours = colours;
}

Particle::~Particle()
{
}

void Particle::update(float deltaTime, Camera camera)
{
	// Update the position of the particle
	this->position += this->velocity * deltaTime;

	// Update colour
	if (colour.w > 0)
		this->colour.w = 1 - this->time_alive/this->max_time_alive;

	// Update the VBO
	std::vector<Vec3f> positions;
	std::vector<Vec4f> colours;

	// get camera right and up vectors
	Vec3f right = camera.get_right();
	Vec3f up = camera.get_up();

	// resize the vectors
	right = right * size;
	up = up * size;

	positions.push_back(position - right - up);
	colours.push_back(colour);

	positions.push_back(position + right - up);
	colours.push_back(colour);

	positions.push_back(position - right + up);
	colours.push_back(colour);

	positions.push_back(position + right - up);
	colours.push_back(colour);

	positions.push_back(position + right + up);
	colours.push_back(colour);

	positions.push_back(position - right + up);
	colours.push_back(colour);

	this->positions = positions;
	this->colours = colours;
}