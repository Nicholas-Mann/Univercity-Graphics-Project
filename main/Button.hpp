#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "../vmlib/vec4.hpp"
#include "../vmlib/vec3.hpp"
#include "../vmlib/vec2.hpp"
#include "TextHandler.hpp"
#include "InputHandler.hpp"
#include <vector>
#include <string>

class Button
{
public:
	Button(Vec2f size, Vec4f colour, Word* word);
	~Button();

	void render(float x, float y, float windowWidth, float windowHeight, GLuint prog, GLuint progtext, TextHandler* textHandler);
	void update(InputHandler* inputHandler);
	bool isClicked() {
		return clicked;
	}
	bool isHovered() {
		return hovered;
	}


private:
	Vec2f position = Vec2f{ 0.f, 0.f };
	Vec2f size = Vec2f{ 0.f, 0.f };
	Vec4f colour = Vec4f{ 0.f, 0.f, 0.f, 0.f };
	Word* word;
	GLuint VAO, posVBO, colourVBO;
	bool clicked = false;
	bool hovered = false;

	bool mouseHovered(float x, float y) {
		return x > position.x && x < position.x + size.x && y > position.y && y < position.y + size.y;
	}
};

