#include "CubicLine.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

CubicLine::CubicLine(glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, glm::vec3 p4, float speed)
	: speed_(speed), t_(0.0f), direction(1) 
{
	//mat 4,4
	A_ = glm::mat4(glm::vec4(-1.0f, 3.0f, -3.0f, 1.0f),
		glm::vec4(3.0f, -6.0f, 3.0f, 0.0f),
		glm::vec4(-3.0f, 3.0f, 0.0f, 0.0f),
		glm::vec4(1.0f, 0.0f, 0.0f, 0.0f));

	//mat 3,4
	B_ = glm::mat4x3(p1, p2, p3, p4);
}

glm::mat4 CubicLine::getModelMatrix()
{
	//coeficients
	glm::vec4 parameters = glm::vec4(t_ * t_ * t_, t_ * t_, t_, 1.0f);

	
	glm::vec3 position = parameters * A_ * glm::transpose(B_); //B is transpozed so we can multiply it with A and parameters

	float mu = 1.0f - t_; // (1-t)

	// P'(t) = 3(1-t)^2 (P1-P0) + 6(1-t)t (P2-P1) + 3t^2 (P3-P2)
	glm::vec3 tangent = 3.0f * mu * mu * (B_[1] - B_[0]) + 6.0f * mu * t_ * (B_[2] - B_[1]) + 3.0f * t_ * t_ * (B_[3] - B_[2]);

	// calc angle of rotation
	float angle = std::atan2(tangent.y, tangent.x);

	//insert calculated positions into matrix
	glm::mat4 m = glm::translate(glm::mat4(1.0f), position);

	//rotate around z axis
	return glm::rotate(m, angle, glm::vec3(0.0f, 0.0f, 1.0f));
}

void CubicLine::update(float deltaTime)
{
	t_ += direction * speed_ * deltaTime;

	if (t_ >= 1.0f) {
		t_ = 1.0f;
		direction = -1;
	}
	else if (t_ <= 0.0f) {
		t_ = 0.0f;
		direction = 1;
	}
}

void CubicLine::setPoint(int index, glm::vec3 pos)
{
	B_[index] = pos;
}
