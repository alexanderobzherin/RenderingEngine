
#include "collision_world_2d.hpp"
#include "physical_geometry_2d.hpp"
#include "circle_physical_geometry_2d.hpp"
#include "rectangle_physical_geometry_2d.hpp"
#include "scene_component_2d.hpp"

#include <algorithm>
#include <cmath>
#include <functional>
#include <utility>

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
    mNextOverlappingPairs.clear();
    mPendingCollisionBegins.clear();

    const auto collectCollision = [this](PhysicalGeometry2D* source, PhysicalGeometry2D* target)
    {
        if (!target->GetProperties().overlapEnabled)
        {
            return;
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
    };

    for (std::size_t sourceIndex = 0U; sourceIndex < mMovableGeometry.size(); ++sourceIndex)
    {
        auto* source = mMovableGeometry[sourceIndex];
        if (!source->GetProperties().overlapEnabled)
        {
            continue;
        }

        // Movable against movable.
        for (std::size_t targetIndex = sourceIndex + 1U;
            targetIndex < mMovableGeometry.size();
            ++targetIndex)
        {
            collectCollision(source, mMovableGeometry[targetIndex]);
        }

        // Movable against static.
        for (auto* target : mStaticGeometry)
        {
            collectCollision(source, target);
        }
    }

    std::sort(mNextOverlappingPairs.begin(), mNextOverlappingPairs.end());

    // Publish the current overlap state before notifications.
    // mNextOverlappingPairs now contains the previous state.
    mOverlappingPairs.swap(mNextOverlappingPairs);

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
            pair.first->NotifyCollisionEnd(*pair.second);
            pair.second->NotifyCollisionEnd(*pair.first);
        }
    }

    mNextOverlappingPairs.clear();
    mPendingCollisionBegins.clear();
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
    return false;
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

} // namespace rendering_engine
