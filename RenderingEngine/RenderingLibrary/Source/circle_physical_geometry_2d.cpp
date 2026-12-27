#include "circle_physical_geometry_2d.hpp"
#include "scene_component_2d.hpp"

#include <glm/gtc/matrix_inverse.hpp>

#include <cmath>
#include <stdexcept>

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

} // namespace rendering_engine