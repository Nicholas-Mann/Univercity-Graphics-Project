#include "sphere.hpp"
#include <cmath>
#include <numbers>

SimpleMeshData make_sphere(std::size_t stacks, std::size_t slices, float radius, Vec3f color) {
    std::vector<Vec3f> pos;
    std::vector<Vec3f> col;
    std::vector<Vec3f> norm;

    for (std::size_t i = 0; i <= stacks; ++i) {
        float stackAngle = std::numbers::pi_v<float> / 2 - i * std::numbers::pi_v<float> / stacks; // from pi/2 to -pi/2
        float xy = radius * std::cos(stackAngle); // r * cos(u)
        float z = radius * std::sin(stackAngle);  // r * sin(u)

        for (std::size_t j = 0; j <= slices; ++j) {
            float sliceAngle = j * 2 * std::numbers::pi_v<float> / slices; // from 0 to 2pi
            float x = xy * std::cos(sliceAngle); // r * cos(u) * cos(v)
            float y = xy * std::sin(sliceAngle); // r * cos(u) * sin(v)

            Vec3f vertex = { x, y, z };
            Vec3f normal = { x / radius, y / radius, z / radius };

            pos.push_back(vertex);
            norm.push_back(normal);
            col.push_back(color);
        }
    }

    std::vector<Vec3f> finalPos;
    std::vector<Vec3f> finalCol;
    std::vector<Vec3f> finalNorm;

    for (std::size_t i = 0; i < stacks; ++i) {
        for (std::size_t j = 0; j < slices; ++j) {
            std::size_t first = (i * (slices + 1)) + j;
            std::size_t second = first + slices + 1;

            finalPos.push_back(pos[first]);
            finalPos.push_back(pos[second]);
            finalPos.push_back(pos[first + 1]);

            finalPos.push_back(pos[second]);
            finalPos.push_back(pos[second + 1]);
            finalPos.push_back(pos[first + 1]);

            finalNorm.push_back(norm[first]);
            finalNorm.push_back(norm[second]);
            finalNorm.push_back(norm[first + 1]);

            finalNorm.push_back(norm[second]);
            finalNorm.push_back(norm[second + 1]);
            finalNorm.push_back(norm[first + 1]);

            finalCol.push_back(color);
            finalCol.push_back(color);
            finalCol.push_back(color);

            finalCol.push_back(color);
            finalCol.push_back(color);
            finalCol.push_back(color);
        }
    }

    return SimpleMeshData{ std::move(finalPos), std::move(finalCol), std::move(finalNorm), {} };
}

