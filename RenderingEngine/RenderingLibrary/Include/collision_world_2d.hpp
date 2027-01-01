// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.


#pragma once

#include "rendering_engine_export.hpp"
#include "physical_geometry_definitions.hpp"

#include <glm/glm.hpp>
#include <vector>
#include <functional>
#include <cstddef>
#include <cstdint>

namespace rendering_engine
{

/**
 * @brief Performance statistics of a single 2D collision
 *        detection pass.
 *
 * Timing values are expressed in milliseconds.
 * Collision counts represent geometry pairs rather than
 * individual participant notifications.
 */
struct CollisionStatistics2D
{
    std::size_t staticGeometryCount = 0;
    std::size_t movableGeometryCount = 0;

    std::uint64_t candidatePairCount = 0;
    std::uint64_t collisionTestCount = 0;
    std::uint64_t overlappingPairCount = 0;

    std::uint64_t collisionBeginCount = 0;
    std::uint64_t collisionEndCount = 0;

    double spatialUpdateMilliseconds = 0.0;
    double detectionMilliseconds = 0.0;
    double notificationMilliseconds = 0.0;
    double totalMilliseconds = 0.0;
};

class PhysicalGeometry2D;
class CirclePhysicalGeometry2D;
class RectanglePhysicalGeometry2D;
/**
 * @brief Scene-level registry and query system for 2D physical geometry.
 *
 * Stores non-owning pointers to registered geometries.
 * Geometry owners must unregister their geometry before destroying it.
 */
class RE_API CollisionWorld2D
{
public:
    /**
     * @brief Registers a physical geometry for collision queries.
     *
     * Null pointers, disabled geometries, and duplicate registrations
     * are ignored.
     *
     * @param geometry Geometry to register.
     */
    void Register(PhysicalGeometry2D* geometry);
    /**
     * @brief Removes a physical geometry from the registry.
     *
     * Has no effect if the geometry is not registered.
     *
     * @param geometry Geometry to unregister.
     */
    void Unregister(PhysicalGeometry2D* geometry);
    /**
     * @brief Returns all registered geometry containing
     *        the specified world-space point.
     *
     * Results are returned in registration order within
     * each collection, with static geometry first.
     * @param worldPoint Point to test in world coordinates.
     * @return All geometries containing the specified point.
     */
    std::vector<HitResult2D> QueryPoint(const glm::vec2& worldPoint) const;
    /**
     * @brief Returns the first registered geometry containing
     *        the specified world-space point.
     *
     * Static geometry is searched first, followed by movable
     * geometry. Within each collection, registration order
     * determines which geometry is returned first.
     *
     * @warning This method does not account for rendering
     * order, visual depth, or interaction priority.
     * It must not be used to select the topmost UI element.
     *
     * @param worldPoint Point to test in world coordinates.
     * 
     * @return Pointer to the first matching geometry,
     *         or nullptr if no match is found.
     */
    PhysicalGeometry2D* QueryFirstPoint(const glm::vec2& worldPoint) const;
    /**
     * @brief Checks whether a geometry is registered.
     *
     * @param geometry Geometry to check.
     * @return True if the geometry is registered.
     */
    bool IsRegistered(const PhysicalGeometry2D* geometry) const;
    /**
     * @brief Removes all registered geometries.
     *
     * Does not destroy the geometry objects.
     */
    void Clear();
    /**
     * @brief Returns the number of registered static geometries.
     * @return Static geometry count.
     */
    std::size_t GetStaticCount() const;
    /**
     * @brief Returns the number of registered movable geometries.
     * @return Movable geometry count.
     */
    std::size_t GetMovableCount() const;
    /**
     * @brief Returns the total number of registered geometries.
     * @return Total geometry count.
     */
    std::size_t GetTotalCount() const;
    /**
     * @brief Tests two physical geometries for intersection.
     *
     * The hit result is expressed from the perspective
     * of geometryA.
     *
     * @param source Geometry initiating the query.
     * @param target Geometry being tested.
     * @param hit Result of the collision test.
     * @return True if an intersection is detected.
     */
    bool TestCollision(PhysicalGeometry2D& source, PhysicalGeometry2D& target, HitResult2D& hit) const;
    /**
     * @brief Checks whether two geometries were overlapping
     * during the most recent collision detection pass.
     */
    bool IsOverlapping(PhysicalGeometry2D* source, PhysicalGeometry2D* target) const;

    void TestCollisions();

    /**
     * @brief Enables or disables collision performance
     *        statistics collection.
     *
     * Disabled by default.
     */
    void SetStatisticsEnabled(bool enabled)
    {
        bStatisticsEnabled = enabled;
        mLastStatistics = CollisionStatistics2D{};
    }

    /**
     * @brief Returns statistics from the most recent
     *        instrumented collision detection pass.
     */
    const CollisionStatistics2D& GetLastStatistics() const
    {
        return mLastStatistics;
    }

private:
    static bool TestCircleCircle(const CirclePhysicalGeometry2D& source, const CirclePhysicalGeometry2D& target, HitResult2D& hit);
    static bool TestCircleRectangle(const CirclePhysicalGeometry2D& source, const RectanglePhysicalGeometry2D& target, HitResult2D& hit);
    static bool TestRectangleCircle(const RectanglePhysicalGeometry2D& source, const CirclePhysicalGeometry2D& target, HitResult2D& hit);
    static bool TestRectangleRectangle(const RectanglePhysicalGeometry2D& source, const RectanglePhysicalGeometry2D& target, HitResult2D& hit);
    
    static void NotifyCollisionBegin(PhysicalGeometry2D& source, const HitResult2D& hit);

    struct CollisionPair
    {
        PhysicalGeometry2D* first = nullptr;
        PhysicalGeometry2D* second = nullptr;

        bool operator<(const CollisionPair& other) const
        {
            const std::less<PhysicalGeometry2D*> less;
            if (first != other.first)
            {
                return less(first, other.first);
            }
            return less(second, other.second);
        }
    };
    static CollisionPair MakeCollisionPair(PhysicalGeometry2D* first, PhysicalGeometry2D* second);

    void TestCollisionsBruteForce(CollisionStatistics2D* statistics);

    void CollectCollision(PhysicalGeometry2D* source, PhysicalGeometry2D* target, CollisionStatistics2D* statistics);
    
private:
    std::vector<PhysicalGeometry2D*> mStaticGeometry;
    std::vector<PhysicalGeometry2D*> mMovableGeometry;

    struct PendingCollision
    {
        PhysicalGeometry2D* source = nullptr;
        HitResult2D hit;
    };

    std::vector<CollisionPair> mOverlappingPairs;
    std::vector<CollisionPair> mNextOverlappingPairs;
    std::vector<PendingCollision> mPendingCollisionBegins;

    bool bStatisticsEnabled = false;
    CollisionStatistics2D mLastStatistics;
};

} // namespace rendering_engine
