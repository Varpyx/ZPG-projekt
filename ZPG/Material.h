#pragma once

#include <glm/glm.hpp>
#include "ShaderProgram.h"
#include "Texture.h"

class Material
{
public:
	Material(ShaderProgram* shaderProgram, glm::vec3 color = glm::vec3(1.0f));

	void setTexture(Texture* texture, int textureUnit);
	void bind();

	ShaderProgram* getShaderProgram() { return shaderProgram_; }
	glm::vec3 getColor() { return color_; }

	void setUseColor(bool useColor) { useColor_ = useColor; }
	bool useColor() { return useColor_; }

	// Phong reflection coefficients: ambient, diffuse, specular and shininess
	void setCoefficients(glm::vec3 ra, glm::vec3 rd, glm::vec3 rs, float shininess)
	{ ra_ = ra; rd_ = rd; rs_ = rs; shininess_ = shininess; }

private:
	ShaderProgram* shaderProgram_ = nullptr;
	GLuint textureID_ = 0;
	int textureUnit_ = 0;
	glm::vec3 color_ = glm::vec3(1.0f);
	bool useColor_ = false;

	glm::vec3 ra_ = glm::vec3(1.0f);   // ambient reflection
	glm::vec3 rd_ = glm::vec3(1.0f);   // diffuse reflection
	glm::vec3 rs_ = glm::vec3(1.0f);   // specular reflection
	float shininess_ = 32.0f;          // bigger = smaller, sharper highlight
};