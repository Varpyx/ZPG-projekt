#pragma once

// Include GLAD
#include <glad/gl.h>

#include <vector>
#include <glm/glm.hpp>

//Michal Poncza
class Model
{
public:
	// 0 = position, 1 = normal, 2 = color, 3 = uv
	Model(const float* data, unsigned int vertexCount, unsigned int floatPerVertex = 6, bool hasNormal = true, bool hasColor = true, bool coloreBeforeNormal = false, bool hasUV = false);
	void draw();

	void setInstances(const std::vector<glm::mat4>& matrices);
	void drawInstanced();
	bool isInstanced() { return instanceCount_ > 0; }

private:
	GLuint vao_ = 0;
	unsigned int vertexCount_ = 0;
	unsigned int instanceCount_ = 0;
};