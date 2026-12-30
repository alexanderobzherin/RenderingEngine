
#include "rectangle_physical_geometry_2d.hpp"
#include "scene_component_2d.hpp"

#include <glm/gtc/matrix_inverse.hpp>

#include <cmath>
#include <stdexcept>

namespace rendering_engine
{

RectanglePhysicalGeometry2D::RectanglePhysicalGeometry2D( SceneComponent2D& transform, PhysicalProperties2D properties, glm::vec2 localSize)
    : 
    PhysicalGeometry2D(transform, properties),
    mLocalSize(localSize)
{
    if (!std::isfinite(localSize.x) ||
        !std::isfinite(localSize.y) ||
        localSize.x <= 0.0f ||
        localSize.y <= 0.0f)
    {
        throw std::invalid_argument(
            "Rectangle physical geometry size must be "
            "finite and positive.");
    }
}

bool RectanglePhysicalGeometry2D::ContainsPoint(const glm::vec2& worldPoint) const
{
    const glm::mat4& worldMatrix = mTransform.GetWorldMatrix();

    const float determinant = glm::determinant(worldMatrix);

    if (!std::isfinite(determinant) || std::abs(determinant) < 1e-8f)
    {
        return false;
    }

    const glm::mat4 inverseWorld = glm::inverse(worldMatrix);

    const glm::vec4 localPoint = inverseWorld * glm::vec4(worldPoint.x, worldPoint.y, 0.0f, 1.0f);

    const glm::vec2 halfSize = mLocalSize * 0.5f;

    return std::abs(localPoint.x) <= halfSize.x && std::abs(localPoint.y) <= halfSize.y;
}

PhysicalGeometryType
RectanglePhysicalGeometry2D::GetType() const
{
    return PhysicalGeometryType::Rectangle;
}

const glm::vec2&
RectanglePhysicalGeometry2D::GetLocalSize() const
{
    return mLocalSize;
}

bool RectanglePhysicalGeometry2D::TryGetWorldRectangle(glm::vec2& center, glm::vec2& axisX, glm::vec2& axisY, glm::vec2& halfExtent) const
{
    const glm::mat4& worldMatrix = mTransform.GetWorldMatrix();

    center = glm::vec2(worldMatrix[3]);
    axisX = glm::vec2(worldMatrix[0]);
    axisY = glm::vec2(worldMatrix[1]);

    const float scaleXSquared = glm::dot(axisX, axisX);
    const float scaleYSquared = glm::dot(axisY, axisY);

    if (!std::isfinite(center.x) || !std::isfinite(center.y) ||
        !std::isfinite(scaleXSquared) || !std::isfinite(scaleYSquared) ||
        scaleXSquared <= 0.0f || scaleYSquared <= 0.0f)
    {
        return false;
    }

    const float scaleX = std::sqrt(scaleXSquared);
    const float scaleY = std::sqrt(scaleYSquared);

    axisX /= scaleX;
    axisY /= scaleY;

    constexpr float tolerance = 1e-5f;

    // Rectangle axes must remain perpendicular.
    if (std::abs(glm::dot(axisX, axisY)) > tolerance)
    {
        return false;
    }

    halfExtent = mLocalSize * 0.5f * glm::vec2(scaleX, scaleY);

    return std::isfinite(halfExtent.x) && std::isfinite(halfExtent.y) &&
        halfExtent.x > 0.0f && halfExtent.y > 0.0f;
}

} // namespace rendering_engine
