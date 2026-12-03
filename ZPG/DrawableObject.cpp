 #include "DrawableObject.h"

#include "Transformation/CompositeTransformation.h"
#include "Transformation/Rotation.h"
#include "Transformation/Scale.h"
#include "Transformation/Translation.h"

// Include GLM
#include <glm/gtc/constants.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>

DrawableObject::DrawableObject(Model model, Material material,
	float scale, glm::vec3 offset, float speed, glm::vec3 velocity)
	: model_(model), material_(material)
{
	transformation_ = std::make_unique<CompositeTransformation>();
	//transformation_->addTransformation(std::make_unique<Rotation>(glm::vec3(0.0f, 0.0f, 1.0f), 0.0f, speed));
	auto translation = std::make_unique<Translation>(offset, velocity);
	translation_ = translation.get();
	transformation_->addTransformation(std::move(translation));
	transformation_->addTransformation(std::make_unique<Rotation>(glm::vec3(0.0f, 1.0f, 0.0f), 0.0f, speed));
	transformation_->addTransformation(std::make_unique<Scale>(scale));
}

void DrawableObject::addTransformation(std::unique_ptr<Transformation> transformation)
{
	transformation_->addTransformation(std::move(transformation));
}

void DrawableObject::setTransformation(std::unique_ptr<CompositeTransformation> transformation)
{
	transformation_ = std::move(transformation);
	translation_ = nullptr;
}

void DrawableObject::update(float deltaTime)
{
	transformation_->update(deltaTime); // updates the curve too
}

glm::mat4 DrawableObject::getModelMatrix()
{
	return transformation_->getModelMatrix(); // curve (if any) is the first item of the composite
}

void DrawableObject::setPath(std::unique_ptr<Transformation> path)
{
	path_ = path.get();
	if (translation_) translation_->setOffset(glm::vec3(0.0f)); // position comes from the curve
	transformation_->addTransformationFront(std::move(path));   // must be first: Curve * T * R * S
}

void DrawableObject::setParametricLine(glm::vec3 start, glm::vec3 end, float speed)
{
	setPath(std::make_unique<ParametricLine>(start, end, speed));
}

CubicLine* DrawableObject::setCubicLine(glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, glm::vec3 p4, float speed)
{
	auto line = std::make_unique<CubicLine>(p1, p2, p3, p4, speed);
	CubicLine* ptr = line.get();
	setPath(std::move(line));
	return ptr;
}

void DrawableObject::draw()
{
	material_.bind();

	ShaderProgram* shaderProgram = material_.getShaderProgram();
	if (!shaderProgram) return;

	shaderProgram->updateCameraUniforms();
	shaderProgram->setUniform("modelMatrix", getModelMatrix());
	if (model_.isInstanced()) model_.drawInstanced();
	else model_.draw();
}

void DrawableObject::setPosition(glm::vec3 pos) {
	if (translation_) translation_->setOffset(pos);
	if (curve_) curve_->setPoint(curveIndex_, pos);
}

CubicSpline* DrawableObject::setCubicSpline(std::vector<glm::vec3> points, float speed)
{
	auto spline = std::make_unique<CubicSpline>(std::move(points), speed);
	CubicSpline* ptr = spline.get();
	setPath(std::move(spline));
	return ptr;
}
