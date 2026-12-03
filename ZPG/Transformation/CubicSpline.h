#pragma once
#include <vector>
#include "glm/glm.hpp"
#include "Transformation.h"

class CubicSpline : public Transformation
{
public:
	CubicSpline(std::vector<glm::vec3> points, float speed = 0.2f);

	glm::mat4 getModelMatrix() override;
	void update(float deltaTime) override;
	void setPoint(int index, glm::vec3 pos);

private:
	float speed_;
	float t_ = 0.0f;
	int direction = 1;
	glm::mat4 A_;
	std::vector<glm::vec3> points_;   // all control points (3n + 1)
};
