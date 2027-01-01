// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "rendering_engine_export.hpp"
#include "physical_geometry_definitions.hpp"

#include <glm/glm.hpp>
#include <functional>

namespace rendering_engine
{

class SceneComponent2D;
/**
 * @brief Abstract base class for 2D physical geometries.
 *
 * Associates a geometric shape with a scene component's
 * transform and provides an interface for point hit-testing.
 */
class RE_API PhysicalGeometry2D
{
friend class CollisionWorld2D;
public:
    /**
     * @brief Constructs a physical geometry associated with a scene component.
     *
     * @param transform Scene component providing the geometry's transform.
     * @param properties Physical geometry configuration.
     */
    PhysicalGeometry2D(SceneComponent2D& transform, PhysicalProperties2D properties);
    /**
     * @brief Virtual destructor.
     */
    virtual ~PhysicalGeometry2D();

    PhysicalGeometry2D(const PhysicalGeometry2D&) = delete;
    PhysicalGeometry2D& operator=(const PhysicalGeometry2D&) = delete;
    /**
     * @brief Tests whether a world-space point lies inside the geometry.
     *
     * @param worldPoint Point to test in world coordinates.
     * @return True if the point is contained within the geometry.
     */
    virtual bool ContainsPoint(const glm::vec2& worldPoint) const = 0;
    /**
     * @brief Returns the shape type of the physical geometry.
     * @return Physical geometry type.
     */
    virtual PhysicalGeometryType GetType() const = 0;
    /**
     * @brief Returns the physical geometry configuration.
     * @return Read-only reference to the geometry properties.
     */
    const PhysicalProperties2D& GetProperties() const;
    /**
     * @brief Returns the scene component associated with this geometry.
     * @return Reference to the scene component.
     */
    SceneComponent2D& GetTransform() const;

    const PhysicalState2D& GetPhysicalState() const
    {
        return mPhysicalState;
    }

    void SetPhysicalState(const PhysicalState2D& state)
    {
        mPhysicalState = state;
    }

    /// World-space linear velocity in units per second.
    const glm::vec2& GetLinearVelocity() const
    {
        return mPhysicalState.linearVelocity;
    }

    void SetLinearVelocity(const glm::vec2& velocity)
    {
        mPhysicalState.linearVelocity = velocity;
    }

    /// Angular velocity in radians per second.
    float GetAngularVelocity() const
    {
        return mPhysicalState.angularVelocity;
    }

    void SetAngularVelocity(float velocity)
    {
        mPhysicalState.angularVelocity = velocity;
    }

    /*
    Callbacks must not immediately delete or replace physical geometries, 
    modify collision-world registration or recursively invoke collision processing.
    */
    void RegisterCollisionBeginEvent(std::function<void(const HitResult2D&)> onCollisionBegin);
    void RegisterCollisionEndEvent(std::function<void(const PhysicalGeometry2D&)> onCollisionEnd);

protected:
    void NotifyCollisionBegin(const HitResult2D& hitResult);
    void NotifyCollisionEnd(const PhysicalGeometry2D& geometry);

protected:
    SceneComponent2D& mTransform;
    const PhysicalProperties2D mProperties;
    PhysicalState2D mPhysicalState;
    std::function<void(const HitResult2D&)> mOnCollisionBegin{nullptr};
    std::function<void(const PhysicalGeometry2D&)> mOnCollisionEnd{nullptr};

};

} // namespace rendering_engine
