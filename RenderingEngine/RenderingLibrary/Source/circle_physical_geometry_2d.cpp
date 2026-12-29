#include "circle_physical_geometry_2d.hpp"
#include "scene_component_2d.hpp"

#include <glm/gtc/matrix_inverse.hpp>

#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace rendering_engine
{

CirclePhysicalGeometry2D::CirclePhysicalGeometry2D(SceneComponent2D& transform, PhysicalProperties2D properties, float localRadius)
    :
    PhysicalGeometry2D(transform, properties),
    mLocalRadius(localRadius)
{
    if (!std::isfinite(localRadius) || localRadius <= 0.0f)
    {
        throw std::invalid_argument(
            "Circle physical geometry radius must be "
            "finite and positive.");
    }
}

bool CirclePhysicalGeometry2D::ContainsPoint(const glm::vec2& worldPoint) const
{
    if (!std::isfinite(worldPoint.x) || !std::isfinite(worldPoint.y))
    {
        return false;
    }

    const glm::mat4& worldMatrix = mTransform.GetWorldMatrix();
    const float determinant = glm::determinant(worldMatrix);

    if (!std::isfinite(determinant) || std::abs(determinant) < 1e-8f)
    {
        return false;
    }

    const glm::mat4 inverseWorld = glm::inverse(worldMatrix);
    const glm::vec4 localPoint = inverseWorld * glm::vec4(worldPoint, 0.0f, 1.0f);
    const glm::vec2 position(localPoint);

    return glm::dot(position, position) <= mLocalRadius * mLocalRadius;
}

PhysicalGeometryType CirclePhysicalGeometry2D::GetType() const
{
    return PhysicalGeometryType::Circle;
}

float CirclePhysicalGeometry2D::GetLocalRadius() const
{
    return mLocalRadius;
}

bool CirclePhysicalGeometry2D::TryGetWorldCircle(glm::vec2& center, float& radius) const
{
    const glm::mat4& worldMatrix = mTransform.GetWorldMatrix();
    center = glm::vec2(worldMatrix[3]);
    const glm::vec2 axisX(worldMatrix[0]);
    const glm::vec2 axisY(worldMatrix[1]);

    const float scaleXSquared = glm::dot(axisX, axisX);
    const float scaleYSquared = glm::dot(axisY, axisY);

    if (!std::isfinite(center.x) || !std::isfinite(center.y) ||
        !std::isfinite(scaleXSquared) || !std::isfinite(scaleYSquared) ||
        scaleXSquared <= 0.0f || scaleYSquared <= 0.0f)
    {
        return false;
    }

    constexpr float tolerance = 1e-5f;
    const float maxScaleSquared = std::max(scaleXSquared, scaleYSquared);

    // Reject non-uniform scaling.
    if (std::abs(scaleXSquared - scaleYSquared) > tolerance * maxScaleSquared)
    {
        return false;
    }

    // Reject shear transformations.
    if (std::abs(glm::dot(axisX, axisY)) > tolerance * maxScaleSquared)
    {
        return false;
    }
    radius = mLocalRadius * std::sqrt(scaleXSquared);

    return std::isfinite(radius) && radius > 0.0f;
}

} // namespace rendering_engine