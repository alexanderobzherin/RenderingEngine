
#include "physical_geometry_2d.hpp"
#include "scene_component_2d.hpp"
#include <utility>

namespace rendering_engine
{

PhysicalGeometry2D::PhysicalGeometry2D(SceneComponent2D& transform, PhysicalProperties2D properties)
    : 
    mTransform(transform),
    mProperties(properties)
{
}

PhysicalGeometry2D::~PhysicalGeometry2D() = default;

const PhysicalProperties2D&
PhysicalGeometry2D::GetProperties() const
{
    return mProperties;
}

SceneComponent2D&
PhysicalGeometry2D::GetTransform() const
{
    return mTransform;
}

void PhysicalGeometry2D::RegisterCollisionBeginEvent(std::function<void(const HitResult2D&)> onCollisionBegin)
{
    mOnCollisionBegin = std::move(onCollisionBegin);
}

void PhysicalGeometry2D::RegisterCollisionEndEvent(std::function<void(const PhysicalGeometry2D&)> onCollisionEnd)
{
    mOnCollisionEnd = std::move(onCollisionEnd);
}

void PhysicalGeometry2D::NotifyCollisionBegin(const HitResult2D& hitResult)
{
    if (mOnCollisionBegin)
    {
        mOnCollisionBegin(hitResult);
    }
}

void PhysicalGeometry2D::NotifyCollisionEnd(const PhysicalGeometry2D& geometry)
{
    if (mOnCollisionEnd)
    {
        mOnCollisionEnd(geometry);
    }
}

} // namespace rendering_engine
