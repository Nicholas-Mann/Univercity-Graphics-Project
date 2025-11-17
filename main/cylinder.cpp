#include "cylinder.hpp"

#include <numbers>

SimpleMeshData make_cylinder(bool aCapped, std::size_t aSubdivs, Vec3f aColor, float length, float thickness)
{
	std::vector<Vec3f> pos;
	std::vector<Vec3f> normals;

	float prevY = std::cos(0.f) * thickness;
	float prevZ = std::sin(0.f) * thickness;

	for (std::size_t i = 0; i < aSubdivs; i++) {
		float const angle = (i + 1) / float(aSubdivs) * 2.f * std::numbers::pi_v<float>;
		float y = std::cos(angle) * thickness;
		float z = std::sin(angle) * thickness;
		pos.emplace_back(Vec3f{ 0.f, prevY, prevZ });
		normals.emplace_back(normalize(Vec3f{ 0.f, prevY, prevZ }));
		pos.emplace_back(Vec3f{ 0.f, y, z });
		normals.emplace_back(normalize(Vec3f{ 0.f, y, z }));
		pos.emplace_back(Vec3f{ length, prevY, prevZ });
		normals.emplace_back(normalize(Vec3f{ length, prevY, prevZ }));
		pos.emplace_back(Vec3f{ 0.f, y, z });
		normals.emplace_back(normalize(Vec3f{ 0.f, y, z }));
		pos.emplace_back(Vec3f{ length, y, z });
		normals.emplace_back(normalize(Vec3f{ length, y, z }));
		pos.emplace_back(Vec3f{ length, prevY, prevZ });
		normals.emplace_back(normalize(Vec3f{ length, prevY, prevZ }));

		// Add ends
		if (aCapped) {
			pos.emplace_back(Vec3f{ 0.f, y, z });
			pos.emplace_back(Vec3f{ 0.f, prevY, prevZ });
			pos.emplace_back(Vec3f{ 0.f, 0.f, 0.f });

			normals.emplace_back(Vec3f{ -1.f, 0.f, 0.f });
			normals.emplace_back(Vec3f{ -1.f, 0.f, 0.f });
			normals.emplace_back(Vec3f{ -1.f, 0.f, 0.f });

			pos.emplace_back(Vec3f{ length, 0.f, 0.f });
			pos.emplace_back(Vec3f{ length, prevY, prevZ });
			pos.emplace_back(Vec3f{ length, y, z });

			normals.emplace_back(Vec3f{ 1.f, 0.f, 0.f });
			normals.emplace_back(Vec3f{ 1.f, 0.f, 0.f });
			normals.emplace_back(Vec3f{ 1.f, 0.f, 0.f });
		}

		// add the normals


		prevY = y;
		prevZ = z;
	}

	std::vector col(pos.size(), aColor);
	SimpleMeshData smd = SimpleMeshData{ std::move(pos), std::move(col) };
	smd.normals = std::move(normals);
	return smd;
}
