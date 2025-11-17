#include "Button.hpp"

Button::Button(Vec2f size, Vec4f colour, Word* word)
{
	this->word = word;
	this->size = size;
	this->colour = colour;

	std::vector<Vec3f> positions;
	std::vector<Vec4f> colours;

	positions.push_back(Vec3f{ 0.f, 0.f, 0.f });
	positions.push_back(Vec3f{ size.x, 0.f, 0.f });
	positions.push_back(Vec3f{ size.x, size.y, 0.f });
	positions.push_back(Vec3f{ 0.f, 0.f, 0.f });
	positions.push_back(Vec3f{ size.x, size.y, 0.f });
	positions.push_back(Vec3f{ 0.f, size.y, 0.f });

	colours.push_back(colour);
	colours.push_back(colour);
	colours.push_back(colour);
	colours.push_back(colour);
	colours.push_back(colour);
	colours.push_back(colour);

	// This creates a VAO and VBO for the text
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	glGenBuffers(1, &posVBO);
	glBindBuffer(GL_ARRAY_BUFFER, posVBO);
	glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(Vec3f), positions.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	glGenBuffers(1, &colourVBO);
	glBindBuffer(GL_ARRAY_BUFFER, colourVBO);
	glBufferData(GL_ARRAY_BUFFER, colours.size() * sizeof(Vec4f), colours.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);

	// unbind buffers
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

Button::~Button()
{
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &posVBO);
	glDeleteBuffers(1, &colourVBO);
}

void Button::render(float x, float y, float windowWidth, float windowHeight, GLuint progUI, GLuint progtext, TextHandler* textHandler)
{
	Mat44f projection = {
	2.f / windowWidth, 0.f, 0.f, -1.f,
	0.f, -2.0f / windowHeight, 0.f, 1.f,
	0.f, 0.f, 1.f, 0.f,
	0.f, 0.f, 0.f, 1.f };

	Mat44f translation = {
		1.f, 0.f, 0.f, x,
		0.f, 1.f, 0.f, y,
		0.f, 0.f, 1.f, 0.f,
		0.f, 0.f, 0.f, 1.f };

	this->position = Vec2f{ x, y };

	Mat44f mvp = projection * translation;

	glUseProgram(progUI);

	glEnable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	glDepthMask(GL_FALSE);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glUniformMatrix4fv(glGetUniformLocation(progUI, "uProjCameraWorld"), 1, GL_TRUE, mvp.v);

	glBindVertexArray(this->VAO);
	glDrawArrays(GL_TRIANGLES, 0, (GLsizei) 6);

	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);
	glDepthMask(GL_TRUE);
	glBindVertexArray(0);
	glUseProgram(0);

	textHandler->renderText(*word, x + size.x/2 - word->width/2, y + size.y/2 - word->height/2, windowWidth, windowHeight, progtext);
}

void Button::update(InputHandler* inputHandler)
{
	if (mouseHovered((float)inputHandler->getMouseX(), (float)inputHandler->getMouseY())) {
		hovered = true;
		if (inputHandler->isMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT)) {
			clicked = true;
		}
		else {
			clicked = false;
		}
	}
	else {
		hovered = false;
	}
}