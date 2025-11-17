#include "Object.hpp"

Object::Object(Vec3f pos, Vec3f rot) {
	this->m_position = pos;
	this->m_rotation = rot;
	this->m_scale = { 1.f, 1.f, 1.f };
	this->m_meshData = SimpleMeshData{};
	this->m_material = Material(0.1f, 0.9f, 0.9f, 0.9f,Vec3f{ 0.f, 0.f, 0.f });
}

Object::~Object() {
}

void Object::add_mesh(SimpleMeshData meshData) {
	this->m_meshData = concatenate(this->m_meshData, meshData);
}

void Object::add_Object(Object *object) {
	this->m_objects.push_back(object);
}

void Object::generate_mesh() {
	this->vao = create_vao(this->m_meshData);
	this->vertexCount = m_meshData.positions.size();

	for (int i = 0; i < (int)this->m_objects.size(); i++) {
		this->m_objects[i]->generate_mesh();
	}
}

void Object::generate_mesh_textured() {
	this->vao = create_vao_texture(this->m_meshData);
	this->vertexCount = m_meshData.positions.size();
}

void Object::draw(Mat44f projection, Mat44f cameraProjection, Camera camera, GLuint prog, Vec3f globalLightDir, Light lights[]) {
	Mat44f model = make_translation(this->m_position);
	model = model * make_scaling(this->m_scale.x, this->m_scale.y, this->m_scale.z);
	model = model * make_rotation_x(DegreesToRadians( this->m_rotation.x));
	model = model * make_rotation_y(DegreesToRadians(this->m_rotation.y));
	model = model * make_rotation_z(DegreesToRadians(this->m_rotation.z));

	Mat44f modelPos = projection * model;

	Mat44f mvp = cameraProjection * modelPos;

	Mat33f normalMatrix = mat44_to_mat33(transpose(invert(model)));
	
	glUseProgram(prog);

	glUniformMatrix4fv(glGetUniformLocation(prog, "uProjCameraWorld"), 1, GL_TRUE, mvp.v);

	glUniformMatrix3fv(glGetUniformLocation(prog, "uNormalMatrix"), 1, GL_TRUE, normalMatrix.v);

	glUniformMatrix4fv(glGetUniformLocation(prog, "uModel"), 1, GL_TRUE, modelPos.v);

	glUniform3f(glGetUniformLocation(prog, "uViewPos"), camera.get_position().x, camera.get_position().y, camera.get_position().z);

	glUniform3fv(glGetUniformLocation(prog, "uLightDir"), 1, &globalLightDir.x);

	glUniform3f(glGetUniformLocation(prog, "uLightDiffuse"), 0.9f, 0.9f, 0.6f);

	glUniform3f(glGetUniformLocation(prog, "uSceneAmbient"), 0.05f, 0.05f, 0.05f);

	this->m_material.useMaterial(prog);

	for (int i = 0; i < 3; i++) {
		lights[i].renderLight(prog, i);
	}

	glBindVertexArray(this->vao);
	glDrawArrays(GL_TRIANGLES, 0, (GLsizei)this->vertexCount);

	glBindVertexArray(0);
	glUseProgram(0);
	
	for (int i = 0; i < (int)this->m_objects.size(); i++) {
		this->m_objects[i]->draw(modelPos, cameraProjection, camera, prog, globalLightDir, lights);
	}
}

void Object::draw_textured(Mat44f projection, Mat44f cameraProjection, Camera camera, GLuint prog, GLuint texturePos, Vec3f globalLightDir, Light lights[]) {
	Mat44f model = make_translation(this->m_position);
	model = model * make_scaling(this->m_scale.x, this->m_scale.y, this->m_scale.z);
	model = model * make_rotation_x(DegreesToRadians(this->m_rotation.x));
	model = model * make_rotation_y(DegreesToRadians(this->m_rotation.y));
	model = model * make_rotation_z(DegreesToRadians(this->m_rotation.z));

	Mat44f modelPos = projection * model;

	Mat44f mvp = cameraProjection * modelPos;

	Mat33f normalMatrix = mat44_to_mat33(transpose(invert(model)));

	glUseProgram(prog);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texturePos);

	glUniformMatrix4fv(glGetUniformLocation(prog, "uProjCameraWorld"), 1, GL_TRUE, mvp.v);

	glUniformMatrix3fv(glGetUniformLocation(prog, "uNormalMatrix"), 1, GL_TRUE, normalMatrix.v);

	glUniformMatrix4fv(glGetUniformLocation(prog, "uModel"), 1, GL_TRUE, modelPos.v);

	glUniform3f(glGetUniformLocation(prog, "uViewPos"), camera.get_position().x, camera.get_position().y, camera.get_position().z);

	glUniform3fv(glGetUniformLocation(prog, "uLightDir"), 1, &globalLightDir.x);

	glUniform3f(glGetUniformLocation(prog, "uLightDiffuse"), 0.9f, 0.9f, 0.6f);

	glUniform3f(glGetUniformLocation(prog, "uSceneAmbient"), 0.05f, 0.05f, 0.05f);

	this->m_material.useMaterial(prog);

	for (int i = 0; i < 3; i++) {
		lights[i].renderLight(prog, i);
	}

	glBindVertexArray(this->vao);
	glDrawArrays(GL_TRIANGLES, 0, (GLsizei)this->vertexCount);

	glBindTexture(GL_TEXTURE_2D, 0);
	glBindVertexArray(0);
	glUseProgram(0);

	for (int i = 0; i < (int)this->m_objects.size(); i++) {
		this->m_objects[i]->draw(modelPos, cameraProjection, camera, prog, globalLightDir, lights);
	}
}