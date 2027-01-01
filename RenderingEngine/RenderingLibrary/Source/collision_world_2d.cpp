#include "collision_world_2d.hpp"
#include "physical_geometry_2d.hpp"
#include "circle_physical_geometry_2d.hpp"
#include "rectangle_physical_geometry_2d.hpp"
#include "scene_component_2d.hpp"

#include <algorithm>
#include <cmath>
#include <functional>
#include <utility>
#include <limits>
#include <chrono>

namespace rendering_engine
{

void CollisionWorld2D::Register(PhysicalGeometry2D* geometry)
{
    if (!geometry)
    {
        return;
    }

    if (!geometry->GetProperties().collisionEnabled)
    {
        return;
    }

    if (IsRegistered(geometry))
    {
        return;
    }

    if (geometry->GetProperties().mobility == Mobility::Static)
    {
        mStaticGeometry.push_back(geometry);
    }
    else
    {
        mMovableGeometry.push_back(geometry);
    }
}

void CollisionWorld2D::Unregister(PhysicalGeometry2D* geometry)
{
    if (!geometry)
    {
        return;
    }

    const auto removeGeometry = [geometry](std::vector<PhysicalGeometry2D*>& collection)
    {
        collection.erase(
            std::remove(
                collection.begin(),
                collection.end(),
                geometry),
            collection.end());
    };

    removeGeometry(mStaticGeometry);
    removeGeometry(mMovableGeometry);

    const auto removePairs = [geometry](std::vector<CollisionPair>& pairs)
    {
        pairs.erase(
            std::remove_if(
                pairs.begin(),
                pairs.end(),
                [geometry](const CollisionPair& pair)
                {
                    return pair.first == geometry ||
                        pair.second == geometry;
                }),
            pairs.end());
    };

    removePairs(mOverlappingPairs);
    removePairs(mNextOverlappingPairs);
}

std::vector<HitResult2D>
CollisionWorld2D::QueryPoint(const glm::vec2& worldPoint) const
{
    std::vector<HitResult2D> results;

    const auto collect =[&results, &worldPoint](const std::vector<PhysicalGeometry2D*>& collection)
    {
        for (PhysicalGeometry2D* geometry : collection)
        {
            if (geometry->ContainsPoint(worldPoint))
            {
                results.push_back({geometry, worldPoint});
            }
        }
    };

    collect(mStaticGeometry);
    collect(mMovableGeometry);

    return results;
}

PhysicalGeometry2D*
CollisionWorld2D::QueryFirstPoint(const glm::vec2& worldPoint) const
{
    // Registry order is not visual stacking order.
    // Use QueryPoint() and an appropriate selection policy
    // when multiple overlapping geometries are possible.
    const auto findFirst = [&worldPoint](const std::vector<PhysicalGeometry2D*>& collection)
            -> PhysicalGeometry2D*
    {
        for (PhysicalGeometry2D* geometry : collection)
        {
            if (geometry->ContainsPoint(worldPoint))
            {
                return geometry;
            }
        }

        return nullptr;
    };

    if (auto* geometry = findFirst(mStaticGeometry))
    {
        return geometry;
    }

    return findFirst(mMovableGeometry);
}

bool CollisionWorld2D::IsRegistered(const PhysicalGeometry2D* geometry) const
{
    const auto contains = [geometry](const std::vector<PhysicalGeometry2D*>& collection)
    {
        return std::find(
            collection.begin(),
            collection.end(),
            geometry) != collection.end();
    };

    return contains(mStaticGeometry) || contains(mMovableGeometry);
}

void CollisionWorld2D::Clear()
{
    mStaticGeometry.clear();
    mMovableGeometry.clear();
    mOverlappingPairs.clear();
    mNextOverlappingPairs.clear();
    mPendingCollisionBegins.clear();

    mLastStatistics = CollisionStatistics2D{};
}

std::size_t CollisionWorld2D::GetStaticCount() const
{
    return mStaticGeometry.size();
}

std::size_t CollisionWorld2D::GetMovableCount() const
{
    return mMovableGeometry.size();
}

std::size_t CollisionWorld2D::GetTotalCount() const
{
    return GetStaticCount() + GetMovableCount();
}

bool CollisionWorld2D::TestCollision(PhysicalGeometry2D& source, PhysicalGeometry2D& target, HitResult2D& hit) const
{
    hit = HitResult2D{};

    if (&source == &target)
    {
        return false;
    }

    if (!source.GetProperties().collisionEnabled || !target.GetProperties().collisionEnabled)
    {
        return false;
    }

    const auto sourceType = source.GetType();
    const auto targetType = target.GetType();

    if (sourceType == PhysicalGeometryType::Circle)
    {
        if (targetType == PhysicalGeometryType::Circle)
        {
            const auto& circleA = static_cast<const CirclePhysicalGeometry2D&>(source);
            const auto& circleB = static_cast<const CirclePhysicalGeometry2D&>(target);

            if (TestCircleCircle(circleA, circleB, hit))
            {
                hit.geometry = &target;

                hit.sourceState = source.GetPhysicalState();
                hit.targetState = target.GetPhysicalState();

                return true;
            }
        }
        if (targetType == PhysicalGeometryType::Rectangle)
        {
            const auto& circle = static_cast<const CirclePhysicalGeometry2D&>(source);
            const auto& rectangle = static_cast<const RectanglePhysicalGeometry2D&>(target);

            if (TestCircleRectangle(circle, rectangle, hit))
            {
                hit.geometry = &target;

                hit.sourceState = source.GetPhysicalState();
                hit.targetState = target.GetPhysicalState();

                return true;
            }
        }
    }

    if (sourceType == PhysicalGeometryType::Rectangle)
    {
        if (targetType == PhysicalGeometryType::Circle)
        {
            const auto& rectangle = static_cast<const RectanglePhysicalGeometry2D&>(source);
            const auto& circle = static_cast<const CirclePhysicalGeometry2D&>(target);

            if (TestRectangleCircle(rectangle, circle, hit))
            {
                hit.geometry = &target;

                hit.sourceState = source.GetPhysicalState();
                hit.targetState = target.GetPhysicalState();

                return true;
            }
        }
        if (targetType == PhysicalGeometryType::Rectangle)
        {
            const auto& rectangleA = static_cast<const RectanglePhysicalGeometry2D&>(source);
            const auto& rectangleB = static_cast<const RectanglePhysicalGeometry2D&>(target);

            if (TestRectangleRectangle(rectangleA, rectangleB, hit))
            {
                hit.geometry = &target;

                hit.sourceState = source.GetPhysicalState();
                hit.targetState = target.GetPhysicalState();

                return true;
            }
        }
    }

    return false;
}

bool CollisionWorld2D::IsOverlapping(PhysicalGeometry2D* source, PhysicalGeometry2D* target) const
{
    if (!source || !target || source == target)
    {
        return false;
    }
    const auto pair = MakeCollisionPair(source, target);
    return std::binary_search(mOverlappingPairs.begin(), mOverlappingPairs.end(), pair);
}

void CollisionWorld2D::TestCollisions()
{
    using Clock = std::chrono::steady_clock;
    using Milliseconds = std::chrono::duration<double, std::milli>;

    const bool collectStatistics = bStatisticsEnabled;
    CollisionStatistics2D statistics;
    const auto startTime = collectStatistics ? Clock::now() : Clock::time_point{};

    if (collectStatistics)
    {
        statistics.staticGeometryCount = mStaticGeometry.size();
        statistics.movableGeometryCount = mMovableGeometry.size();
    }

    mNextOverlappingPairs.clear();
    mPendingCollisionBegins.clear();

    // Collision detection algorithm.
    TestCollisionsBruteForce(collectStatistics ? &statistics : nullptr);

    std::sort(mNextOverlappingPairs.begin(), mNextOverlappingPairs.end());

    // Publish the current overlap state before notifications.
    // mNextOverlappingPairs now contains the previous state.
    mOverlappingPairs.swap(mNextOverlappingPairs);

    if (collectStatistics)
    {
        statistics.overlappingPairCount = mOverlappingPairs.size();
        statistics.collisionBeginCount = mPendingCollisionBegins.size();
    }

    const auto detectionEndTime = collectStatistics ? Clock::now() : Clock::time_point{};

    // Notify participants about newly established overlaps.
    for (const auto& pending : mPendingCollisionBegins)
    {
        NotifyCollisionBegin(*pending.source, pending.hit);
    }

    // Notify participants about ended overlaps.
    for (const auto& pair : mNextOverlappingPairs)
    {
        if (!std::binary_search(mOverlappingPairs.begin(), mOverlappingPairs.end(), pair))
        {
            if (collectStatistics)
            {
                ++statistics.collisionEndCount;
            }

            pair.first->NotifyCollisionEnd(*pair.second);
            pair.second->NotifyCollisionEnd(*pair.first);
        }
    }

    mNextOverlappingPairs.clear();
    mPendingCollisionBegins.clear();

    if (collectStatistics)
    {
        const auto endTime = Clock::now();
        statistics.detectionMilliseconds = Milliseconds(detectionEndTime - startTime).count();
        statistics.notificationMilliseconds = Milliseconds(endTime - detectionEndTime).count();
        statistics.totalMilliseconds = Milliseconds(endTime - startTime).count();
        mLastStatistics = statistics;
    }
}

bool CollisionWorld2D::TestCircleCircle(const CirclePhysicalGeometry2D& source, const CirclePhysicalGeometry2D& target, HitResult2D& hit)
{
    glm::vec2 sourceCenter;
    glm::vec2 targetCenter;

    float sourceRadius = 0.0f;
    float targetRadius = 0.0f;

    if (!source.TryGetWorldCircle(sourceCenter, sourceRadius) ||
        !target.TryGetWorldCircle(targetCenter, targetRadius))
    {
        return false;
    }

    const glm::vec2 delta = sourceCenter - targetCenter;

    const float distanceSquared = glm::dot(delta, delta);
    const float radiusSum = sourceRadius + targetRadius;
    const float radiusSumSquared = radiusSum * radiusSum;

    if (!std::isfinite(distanceSquared) ||
        !std::isfinite(radiusSumSquared) ||
        distanceSquared > radiusSumSquared)
    {
        return false;
    }

    const float distance = std::sqrt(distanceSquared);

    if (distance > 0.0f)
    {
        hit.normal = delta / distance;
    }
    else
    {
        // Coincident centers have no unique contact normal.
        // Preserve opposite normals for reversed queries.
        const std::less<const PhysicalGeometry2D*> less;
        hit.normal = less(&source, &target) ? glm::vec2(-1.0f, 0.0f) : glm::vec2(1.0f, 0.0f);
    }

    hit.penetrationDepth = std::max(0.0f, radiusSum - distance);
    const glm::vec2 sourcePoint = sourceCenter - hit.normal * sourceRadius;
    const glm::vec2 targetPoint = targetCenter + hit.normal * targetRadius;
    hit.worldPoint = 0.5f * sourcePoint + 0.5f * targetPoint;

    return true;
}

bool CollisionWorld2D::TestCircleRectangle(const CirclePhysicalGeometry2D& source, const RectanglePhysicalGeometry2D& target, HitResult2D& hit)
{
    glm::vec2 circleCenter;
    float circleRadius = 0.0f;

    glm::vec2 rectangleCenter;
    glm::vec2 axisX;
    glm::vec2 axisY;
    glm::vec2 halfExtent;

    if (!source.TryGetWorldCircle(circleCenter, circleRadius) ||
        !target.TryGetWorldRectangle(rectangleCenter, axisX, axisY, halfExtent))
    {
        return false;
    }

    // Express the circle center in the rectangle's
    // coordinate system, using world-space units.
    const glm::vec2 delta = circleCenter - rectangleCenter;
    const glm::vec2 localCenter(glm::dot(delta, axisX), glm::dot(delta, axisY));

    // Find the closest point inside the rectangle.
    const glm::vec2 closestPoint = glm::clamp(localCenter, -halfExtent, halfExtent);
    const glm::vec2 offset = localCenter - closestPoint;
    const float distanceSquared = glm::dot(offset, offset);
    const float radiusSquared = circleRadius * circleRadius;

    if (!std::isfinite(distanceSquared) || !std::isfinite(radiusSquared) ||
        distanceSquared > radiusSquared)
    {
        return false;
    }

    glm::vec2 targetPoint;

    if (distanceSquared > 0.0f)
    {
        // Circle center is outside the rectangle.
        const float distance = std::sqrt(distanceSquared);
        const glm::vec2 localNormal = offset / distance;

        hit.normal = axisX * localNormal.x + axisY * localNormal.y;
        hit.penetrationDepth = std::max(0.0f, circleRadius - distance);
        targetPoint = rectangleCenter + axisX * closestPoint.x + axisY * closestPoint.y;
    }
    else
    {
        // Circle center is inside or on the rectangle.
        // Select the nearest face for separation.
        const glm::vec2 faceDistance = halfExtent - glm::abs(localCenter);
        float distance = 0.0f;

        if (faceDistance.x <= faceDistance.y)
        {
            hit.normal = localCenter.x >= 0.0f ? axisX : -axisX;
            distance = faceDistance.x;
        }
        else
        {
            hit.normal = localCenter.y >= 0.0f ? axisY : -axisY;
            distance = faceDistance.y;
        }

        hit.penetrationDepth = circleRadius + distance;
        targetPoint = circleCenter + hit.normal * distance;
    }

    // Corresponding point on the circle surface.
    const glm::vec2 sourcePoint = circleCenter - hit.normal * circleRadius;
    // Representative contact point between the surfaces.
    hit.worldPoint = 0.5f * sourcePoint + 0.5f * targetPoint;

    return true;
}

bool CollisionWorld2D::TestRectangleCircle(const RectanglePhysicalGeometry2D& source, const CirclePhysicalGeometry2D& target, HitResult2D& hit)
{
    if (!TestCircleRectangle(target, source, hit))
    {
        return false;
    }

    hit.normal = -hit.normal;

    return true;
}

bool CollisionWorld2D::TestRectangleRectangle(const RectanglePhysicalGeometry2D& source, const RectanglePhysicalGeometry2D& target, HitResult2D& hit)
{
    // Use a consistent ordering to resolve ambiguous cases.
    // Reversing the query must reverse the contact normal.
    const std::less<const PhysicalGeometry2D*> less;

    if (less(&target, &source))
    {
        if (!TestRectangleRectangle(target, source, hit))
        {
            return false;
        }

        hit.normal = -hit.normal;

        return true;
    }

    glm::vec2 sourceCenter;
    glm::vec2 sourceAxisX;
    glm::vec2 sourceAxisY;
    glm::vec2 sourceHalfExtent;

    glm::vec2 targetCenter;
    glm::vec2 targetAxisX;
    glm::vec2 targetAxisY;
    glm::vec2 targetHalfExtent;

    if (!source.TryGetWorldRectangle(sourceCenter, sourceAxisX, sourceAxisY, sourceHalfExtent) ||
        !target.TryGetWorldRectangle(targetCenter, targetAxisX, targetAxisY, targetHalfExtent))
    {
        return false;
    }

    const glm::vec2 delta = sourceCenter - targetCenter;
    const glm::vec2 axes[] =
    {
        sourceAxisX,
        sourceAxisY,
        targetAxisX,
        targetAxisY
    };

    float minimumPenetration = std::numeric_limits<float>::max();
    glm::vec2 collisionNormal(0.0f);

    for (const auto& axis : axes)
    {
        const float sourceRadius = sourceHalfExtent.x * std::abs(glm::dot(sourceAxisX, axis)) +
            sourceHalfExtent.y * std::abs(glm::dot(sourceAxisY, axis));
        const float targetRadius = targetHalfExtent.x * std::abs(glm::dot(targetAxisX, axis)) +
            targetHalfExtent.y * std::abs(glm::dot(targetAxisY, axis));
        const float projectedDistance = glm::dot(delta, axis);
        const float penetration = sourceRadius + targetRadius - std::abs(projectedDistance);

        if (!std::isfinite(penetration) || penetration < 0.0f)
        {
            // Separating axis found.
            return false;
        }

        if (penetration < minimumPenetration)
        {
            minimumPenetration = penetration;
            collisionNormal = projectedDistance < 0.0f ? -axis : axis;
        }
    }

    hit.normal = collisionNormal;
    hit.penetrationDepth = minimumPenetration;

    const glm::vec2 tangent(
        -hit.normal.y,
        hit.normal.x);

    // Determine the support feature of a rectangle.
    // Its tangent projection represents either a point
    // or an interval for a supporting face.
    const auto getSupportInterval = [&tangent](
            const glm::vec2& center,
            const glm::vec2& axisX,
            const glm::vec2& axisY,
            const glm::vec2& halfExtent,
            const glm::vec2& direction)
    {
        glm::vec2 supportCenter = center;
        float tangentRadius = 0.0f;

        constexpr float tolerance = 1e-5f;
        const auto processAxis = [&](const glm::vec2& axis, float extent)
        {
            const float alignment = glm::dot(axis, direction);
            if (std::abs(alignment) <= tolerance)
            {
                tangentRadius += extent * std::abs(glm::dot(axis, tangent));
            }
            else
            {
                supportCenter += axis * extent * (alignment > 0.0f ? 1.0f : -1.0f);
            }
        };

        processAxis(axisX, halfExtent.x);
        processAxis(axisY, halfExtent.y);

        const float projection = glm::dot(supportCenter, tangent);

        return glm::vec2(projection - tangentRadius, projection + tangentRadius);
    };

    // Work relative to the target center.
    const glm::vec2 sourceInterval = getSupportInterval(
        delta,
        sourceAxisX,
        sourceAxisY,
        sourceHalfExtent,
        -hit.normal);

    const glm::vec2 targetInterval = getSupportInterval(
        glm::vec2(0.0f),
        targetAxisX,
        targetAxisY,
        targetHalfExtent,
        hit.normal);

    const float lower = std::max(sourceInterval.x, targetInterval.x);
    const float upper = std::min(sourceInterval.y, targetInterval.y);
    const float tangentCoordinate = 0.5f * lower + 0.5f * upper;
    const float targetRadius = targetHalfExtent.x * std::abs(glm::dot(targetAxisX, hit.normal)) +
                               targetHalfExtent.y * std::abs(glm::dot(targetAxisY, hit.normal));
    const float normalCoordinate = targetRadius - 0.5f * hit.penetrationDepth;
    hit.worldPoint = targetCenter + hit.normal * normalCoordinate + tangent * tangentCoordinate;

    return true;
}

void CollisionWorld2D::NotifyCollisionBegin(PhysicalGeometry2D& source, const HitResult2D& hit)
{
    HitResult2D reversedHit = hit;

    reversedHit.geometry = &source;
    reversedHit.normal = -hit.normal;

    std::swap(reversedHit.sourceState, reversedHit.targetState);

    source.NotifyCollisionBegin(hit);
    hit.geometry->NotifyCollisionBegin(reversedHit);
}

CollisionWorld2D::CollisionPair CollisionWorld2D::MakeCollisionPair(PhysicalGeometry2D* first, PhysicalGeometry2D* second)
{
    const std::less<PhysicalGeometry2D*> less;

    if (less(second, first))
    {
        std::swap(first, second);
    }

    return { first, second };
}

void CollisionWorld2D::TestCollisionsBruteForce(CollisionStatistics2D* statistics)
{
    for (std::size_t sourceIndex = 0U; sourceIndex < mMovableGeometry.size(); ++sourceIndex)
    {
        auto* source = mMovableGeometry[sourceIndex];

        if (!source->GetProperties().overlapEnabled)
        {
            continue;
        }

        // Movable against movable.
        for (std::size_t targetIndex = sourceIndex + 1U; targetIndex < mMovableGeometry.size(); ++targetIndex)
        {
            CollectCollision(source, mMovableGeometry[targetIndex], statistics);
        }

        // Movable against static.
        for (auto* target : mStaticGeometry)
        {
            CollectCollision(source, target, statistics);
        }
    }
}

void CollisionWorld2D::CollectCollision(PhysicalGeometry2D* source, PhysicalGeometry2D* target, CollisionStatistics2D* statistics)
{
    if (statistics)
    {
        ++statistics->candidatePairCount;
    }

    if (!target->GetProperties().overlapEnabled)
    {
        return;
    }

    if (statistics)
    {
        ++statistics->collisionTestCount;
    }

    HitResult2D hit;

    if (!TestCollision(*source, *target, hit))
    {
        return;
    }

    const auto pair = MakeCollisionPair(source, target);

    mNextOverlappingPairs.push_back(pair);

    if (!std::binary_search(mOverlappingPairs.begin(), mOverlappingPairs.end(), pair))
    {
        mPendingCollisionBegins.push_back({ source, hit });
    }
}

} // namespace rendering_engine
