#include "cone.hpp"

#include <numbers>

SimpleMeshData make_cone( bool aCapped, std::size_t aSubdivs, Vec3f aColor, float hight, float thickness )
{
	std::vector<Vec3f> pos;

	float prevY = std::cos(0.f) * thickness;
	float prevZ = std::sin(0.f) * thickness;

	for (std::size_t i = 0; i < aSubdivs; i++) {
		float const angle = (i + 1) / float(aSubdivs) * 2.f * std::numbers::pi_v<float>;
		float y = std::cos(angle) * thickness;
		float z = std::sin(angle) * thickness;
		pos.emplace_back(Vec3f{ 0.f, prevY, prevZ });
		pos.emplace_back(Vec3f{ 0.f, y, z });
		pos.emplace_back(Vec3f{ hight, 0, 0 });

		// Add ends
		if (aCapped) {
			pos.emplace_back(Vec3f{ 0.f, y, z });
			pos.emplace_back(Vec3f{ 0.f, prevY, prevZ });
			pos.emplace_back(Vec3f{ 0.f, 0.f, 0.f });
		}

		prevY = y;
		prevZ = z;
	}

	std::vector col(pos.size(), aColor);
	return SimpleMeshData{ std::move(pos), std::move(col) };
}

