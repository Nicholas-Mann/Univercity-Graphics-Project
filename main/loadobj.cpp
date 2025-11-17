#include "loadobj.hpp"

#include <rapidobj/rapidobj.hpp>

#include "../support/error.hpp"

SimpleMeshData load_wavefront_obj( char const* aPath )
{
	// This load the obj file
	// And converts it to a SimpleMeshData
	// This can the be used that same as any other mesh
	auto result = rapidobj::ParseFile(aPath);
	if (result.error) {
		throw Error("Failed to load obj file: %s : %s", aPath, result.error.code.message().c_str());
	}

	rapidobj::Triangulate(result);

	SimpleMeshData meshData;

	for (auto const& shape : result.shapes) {
		for (std::size_t i = 0; i < shape.mesh.indices.size(); i++) {
			auto const& index = shape.mesh.indices[i];
			
			meshData.positions.push_back(Vec3f{
				result.attributes.positions[index.position_index * 3 + 0],
				result.attributes.positions[index.position_index * 3 + 1],
				result.attributes.positions[index.position_index * 3 + 2]
				});

			meshData.normals.push_back(Vec3f{
				result.attributes.normals[index.normal_index * 3 + 0],
				result.attributes.normals[index.normal_index * 3 + 1],
				result.attributes.normals[index.normal_index * 3 + 2]
				});

			auto const& mat = result.materials[shape.mesh.material_ids[i/3]];

			meshData.colors.push_back(Vec3f{
				mat.ambient[0],
				mat.ambient[1],
				mat.ambient[2]
				});

			meshData.texcoords.push_back(Vec2f{
				result.attributes.texcoords[index.texcoord_index * 2 + 0],
				result.attributes.texcoords[index.texcoord_index * 2 + 1]
				});
		}
	}

	return meshData;
}

GLuint load_texture_2d(char const* aPath) {
	assert(aPath);

	stbi_set_flip_vertically_on_load(true);

	int width, height, channels;
	stbi_uc* ptr = stbi_load(aPath, &width, &height, &channels, 4);
	if (!ptr) {
		throw Error("Failed to load texture: %s", aPath);
	}

	GLuint tex = 0;
	glGenTextures(1, &tex);
	glBindTexture(GL_TEXTURE_2D, tex);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, ptr);

	stbi_image_free(ptr);

	glGenerateMipmap(GL_TEXTURE_2D);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR );

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY, 6.f);

	glBindTexture(GL_TEXTURE_2D, 0);

	return tex;
}

