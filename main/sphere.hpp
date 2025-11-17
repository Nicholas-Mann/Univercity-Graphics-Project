#ifndef SPHERE_HPP
#define SPHERE_HPP


#include <vector>

#include <cstdlib>

#include "simple_mesh.hpp"

#include "../vmlib/vec3.hpp"
#include "../vmlib/mat44.hpp"

SimpleMeshData make_sphere(std::size_t stacks, std::size_t slices, float radius, Vec3f color);

#endif // SPHERE_HPP