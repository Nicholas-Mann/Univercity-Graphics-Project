#include "simple_mesh.hpp"

SimpleMeshData concatenate( SimpleMeshData aM, SimpleMeshData const& aN )
{
	aM.positions.insert( aM.positions.end(), aN.positions.begin(), aN.positions.end() );
	aM.colors.insert( aM.colors.end(), aN.colors.begin(), aN.colors.end() );
	aM.normals.insert(aM.normals.end(), aN.normals.begin(), aN.normals.end());
	aM.texcoords.insert(aM.texcoords.end(), aN.texcoords.begin(), aN.texcoords.end());
	return aM;
}


GLuint create_vao( SimpleMeshData const& aMeshData)
{
	// Not textured mesh
	// Calculate the normals for meshs that dont already have them
	std::vector<Vec3f> normals;
	if (aMeshData.normals.size() == 0) {
		// Calculate the normals for the mesh
		normals.resize(aMeshData.positions.size(), Vec3f{ 0.f, 0.f, 0.f });
		for (std::size_t i = 0; i < aMeshData.positions.size(); i += 3) {
			Vec3f const& a = aMeshData.positions[i + 0];
			Vec3f const& b = aMeshData.positions[i + 1];
			Vec3f const& c = aMeshData.positions[i + 2];
			Vec3f normal = cross(b - a, c - a);
			normals[i + 0] += normal;
			normals[i + 1] += normal;
			normals[i + 2] += normal;
		}

		for (std::size_t i = 0; i < normals.size(); i++) {
			normals[i] = normalize(normals[i]);
		}
	} else {
		normals = aMeshData.normals;
	}

	// Create the VAO
	GLuint vao = 0;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	GLuint positionVBO = 0;
	glGenBuffers(1, &positionVBO);
	glBindBuffer(GL_ARRAY_BUFFER, positionVBO);
	glBufferData(GL_ARRAY_BUFFER, aMeshData.positions.size() * sizeof(Vec3f), aMeshData.positions.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	GLuint colorVBO = 0;
	glGenBuffers(1, &colorVBO);
	glBindBuffer(GL_ARRAY_BUFFER, colorVBO);
	glBufferData(GL_ARRAY_BUFFER, aMeshData.colors.size() * sizeof(Vec3f), aMeshData.colors.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);

	GLuint normalVBO = 0;
	glGenBuffers(1, &normalVBO);
	glBindBuffer(GL_ARRAY_BUFFER, normalVBO);
	glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(Vec3f), normals.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(2);

	// unbind buffers
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	return vao;
}

GLuint create_vao_texture(SimpleMeshData const& aMeshData)
{
	// Textured mesh
	// Calculate the normals for meshs that dont already have them
	std::vector<Vec3f> normals;
	if (aMeshData.normals.size() == 0) {
		// Calculate the normals for the mesh
		normals.resize(aMeshData.positions.size(), Vec3f{ 0.f, 0.f, 0.f });
		for (std::size_t i = 0; i < aMeshData.positions.size(); i += 3) {
			Vec3f const& a = aMeshData.positions[i + 0];
			Vec3f const& b = aMeshData.positions[i + 1];
			Vec3f const& c = aMeshData.positions[i + 2];
			Vec3f normal = cross(b - a, c - a);
			normals[i + 0] += normal;
			normals[i + 1] += normal;
			normals[i + 2] += normal;
		}

		for (std::size_t i = 0; i < normals.size(); i++) {
			normals[i] = normalize(normals[i]);
		}
	}
	else {
		normals = aMeshData.normals;
	}

	// Create the VAO
	GLuint vao = 0;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	GLuint positionVBO = 0;
	glGenBuffers(1, &positionVBO);
	glBindBuffer(GL_ARRAY_BUFFER, positionVBO);
	glBufferData(GL_ARRAY_BUFFER, aMeshData.positions.size() * sizeof(Vec3f), aMeshData.positions.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	GLuint texcoordVBO = 0;
	glGenBuffers(1, &texcoordVBO);
	glBindBuffer(GL_ARRAY_BUFFER, texcoordVBO);
	glBufferData(GL_ARRAY_BUFFER, aMeshData.texcoords.size() * sizeof(Vec2f), aMeshData.texcoords.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);

	GLuint normalVBO = 0;
	glGenBuffers(1, &normalVBO);
	glBindBuffer(GL_ARRAY_BUFFER, normalVBO);
	glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(Vec3f), normals.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(2);

	// unbind buffers
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	return vao;
}

