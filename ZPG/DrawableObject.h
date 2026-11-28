#pragma once

#include "Model.h"
#include "Material.h"
#include "Transformation/CompositeTransformation.h"
#include "Transformation/ParametricLine.h"
#include "Transformation/CubicLine.h"
#include "Transformation/CubicSpline.h"
#include "Transformation/Translation.h"

// Include GLM
#include <glm/glm.hpp>
#include <memory>

//Michal Poncza
class DrawableObject
{
public:
	DrawableObject(Model model, Material material,
		float scale = 1.0f, glm::vec3 offset = glm::vec3(0.0f), float speed = 0.0f, glm::vec3 velocity = glm::vec3(0.0f));
	
	void update(float deltaTime);
	void draw();

	void addTransformation(std::unique_ptr<Transformation> transformation);
	void setTransformation(std::unique_ptr<CompositeTransformation> transformation);

	glm::mat4 getModelMatrix();

	void setIndex(int idx) { index = idx; }
	int getIndex(){ return index; }

	void setCanBePicked(bool canBePicked) { canBePicked_ = canBePicked; }
	bool canBePicked() { return canBePicked_; }

	void setParametricLine(glm::vec3 start, glm::vec3 end, float speed = 0.2f);
	glm::vec3 getPosition() { return getModelMatrix()[3]; }

	CubicLine* setCubicLine(glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, glm::vec3 p4, float speed);

	void setPosition(glm::vec3 pos);

	CubicSpline* setCubicSpline(std::vector<glm::vec3> points, float speed);
	void setCurvePoint(Transformation* curve, int index) { curve_ = curve; curveIndex_ = index; }
	Transformation* getCurve() { return path_; }
	void detachCurve(Transformation* curve) { if (curve_ == curve) curve_ = nullptr; }

private:
	Model model_;
	std::unique_ptr<CompositeTransformation> transformation_;
	Material material_;
	int index = 0;
	bool canBePicked_ = true;
	Translation* translation_ = nullptr;
	Transformation* curve_ = nullptr;
	int curveIndex_ = -1;

	void setPath(std::unique_ptr<Transformation> path);
	Transformation* path_ = nullptr; // curve this object rides on (owned by transformation_)
};