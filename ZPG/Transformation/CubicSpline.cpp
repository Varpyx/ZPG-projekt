#include "CubicSpline.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>

CubicSpline::CubicSpline(std::vector<glm::vec3> points, float speed)
	: speed_(speed), t_(0.0f), direction(1), points_(std::move(points))
{
	A_ = glm::mat4(glm::vec4(-1.0f, 3.0f, -3.0f, 1.0f),
		glm::vec4(3.0f, -6.0f, 3.0f, 0.0f),
		glm::vec4(-3.0f, 3.0f, 0.0f, 0.0f),
		glm::vec4(1.0f, 0.0f, 0.0f, 0.0f));
}

glm::mat4 CubicSpline::getModelMatrix()
{
	// num of segments + check if we have enough points for at least one segment
	int segments = (static_cast<int>(points_.size()) - 1) / 3;
	if (segments < 1) return glm::mat4(1.0f);

	float scaled = t_ * segments;
	//calc actual segment
	int seg = std::min(static_cast<int>(scaled), segments - 1);

	//where am i in actual segment? like 40% of segment 2
	float u = scaled - seg;

	// start index of segment 0,3,6,9...
	int i = 3 * seg;

	//normal bezier
	glm::mat4x3 B = glm::mat4x3(points_[i], points_[i + 1], points_[i + 2], points_[i + 3]);
	glm::vec4 parameters = glm::vec4(u * u * u, u * u, u, 1.0f);
	glm::vec3 position = parameters * A_ * glm::transpose(B);

	// tangent P'(u) = 3(1-u)^2 (P1-P0) + 6(1-u)u (P2-P1) + 3u^2 (P3-P2)
	float mu = 1.0f - u;
	glm::vec3 tangent = 3.0f * mu * mu * (B[1] - B[0]) + 6.0f * mu * u * (B[2] - B[1]) + 3.0f * u * u * (B[3] - B[2]);

	// turn left/right
	float turnAngle = std::atan2(-tangent.z, tangent.x);

	// height gain vs. distance travelled
	float ground = std::sqrt(tangent.x * tangent.x + tangent.z * tangent.z);
	float angle = std::atan2(tangent.y, ground);

	glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
	m = glm::rotate(m, turnAngle, glm::vec3(0.0f, 1.0f, 0.0f));
	return glm::rotate(m, angle, glm::vec3(0.0f, 0.0f, 1.0f));
}

void CubicSpline::update(float deltaTime)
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

void CubicSpline::setPoint(int index, glm::vec3 pos)
{
	if (index < 0 || index >= static_cast<int>(points_.size())) return;
	points_[index] = pos;
}
