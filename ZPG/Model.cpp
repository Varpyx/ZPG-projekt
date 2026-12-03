#include "Model.h"

// Include GLAD
#include <glad/gl.h>

Model::Model(const float* data, unsigned int vertexCount, unsigned int floatPerVertex, bool hasNormal, bool hasColor, bool coloreBeforeNormal, bool hasUV)
	: vertexCount_(vertexCount)
{
	// vertex buffer object (VBO)
	GLuint VBO = 0;
	glGenBuffers(1, &VBO); // generate the VBO
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertexCount_ * floatPerVertex * sizeof(float), data, GL_STATIC_DRAW);

	//Vertex Array Object (VAO)
	glGenVertexArrays(1, &vao_); //generate the VAO
	glBindVertexArray(vao_); //bind the VAO
	glEnableVertexAttribArray(0); //enable vertex attributes

	GLuint offset = 0;
	// index, number of components, data type, normalized, vertex stride, offset
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, floatPerVertex * sizeof(float), (GLvoid*)0);
	offset += 3;

	//color berore normal???
	if (coloreBeforeNormal) {
		if (hasColor) {
			glEnableVertexAttribArray(2);
			glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, floatPerVertex * sizeof(float), (GLvoid*)(offset * sizeof(float)));
			offset += 3;
		}
		else {
			glDisableVertexAttribArray(2);
		}

		if (hasNormal) {
			glEnableVertexAttribArray(1);
			glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, floatPerVertex * sizeof(float),(GLvoid*)(offset * sizeof(float)));
			offset += 3;
		}
		else {
			glDisableVertexAttribArray(1);
		}
	}
	else {
		if (hasNormal) {
			glEnableVertexAttribArray(1);
			glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, floatPerVertex * sizeof(float), (GLvoid*)(offset * sizeof(float)));
			offset += 3;
		}
		else {
			glDisableVertexAttribArray(1);
		}

		if (hasColor) {
			glEnableVertexAttribArray(2);
			glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, floatPerVertex * sizeof(float),(GLvoid*)(offset * sizeof(float)));
			offset += 3;
		}
		else {
			glDisableVertexAttribArray(2);
		}
	}

	// uv coordinates (vec2)
	if (hasUV) {
		glEnableVertexAttribArray(3);
		glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, floatPerVertex * sizeof(float), (GLvoid*)(offset * sizeof(float)));
	}
	else {
		glDisableVertexAttribArray(3);
	}

	glBindVertexArray(0);
}

void Model::setInstances(const std::vector<glm::mat4>& matrices)
{
	instanceCount_ = static_cast<unsigned int>(matrices.size());

	glBindVertexArray(vao_);

	// second VBO with one model matrix per instance
	GLuint instanceVBO = 0;
	glGenBuffers(1, &instanceVBO);
	glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
	glBufferData(GL_ARRAY_BUFFER, matrices.size() * sizeof(glm::mat4), matrices.data(), GL_STATIC_DRAW);

	// mat4 = 4x vec4 -> attribute locations 4, 5, 6, 7
	for (int i = 0; i < 4; i++) {
		glEnableVertexAttribArray(4 + i);
		glVertexAttribPointer(4 + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (GLvoid*)(sizeof(glm::vec4) * i));
		glVertexAttribDivisor(4 + i, 1); // 1 = next matrix per instance, not per vertex
	}

	glBindVertexArray(0);
}

void Model::drawInstanced()
{
	glBindVertexArray(vao_);
	glDrawArraysInstanced(GL_TRIANGLES, 0, vertexCount_, instanceCount_); // ONE draw call
}

void Model::draw()
{
	glBindVertexArray(vao_);

	// Draw a triangles
	glDrawArrays(GL_TRIANGLES, 0, vertexCount_); //mode,first,count
}