
#include "gtest/gtest.h"

#include "collision_world_2d.hpp"
#include "rectangle_physical_geometry_2d.hpp"
#include "circle_physical_geometry_2d.hpp"
#include "scene_component_2d.hpp"

#include <glm/glm.hpp>

using namespace rendering_engine;

namespace
{

PhysicalProperties2D MakeProperties(Mobility mobility = Mobility::Static, bool enabled = true)
{
    PhysicalProperties2D properties;
    properties.geometryType = PhysicalGeometryType::Rectangle;
    properties.mobility = mobility;
    properties.collisionEnabled = enabled;
    return properties;
}

PhysicalProperties2D MakeCircleProperties(Mobility mobility = Mobility::Movable)
{
    auto properties = MakeProperties(mobility);
    properties.geometryType = PhysicalGeometryType::Circle;
    return properties;
}

} // namespace

TEST(CollisionWorld2D, InitiallyEmpty)
{
    CollisionWorld2D world;

    EXPECT_EQ(world.GetStaticCount(), 0u);
    EXPECT_EQ(world.GetMovableCount(), 0u);
    EXPECT_EQ(world.GetTotalCount(), 0u);
    EXPECT_EQ(world.QueryFirstPoint({0, 0}), nullptr);
    EXPECT_TRUE(world.QueryPoint({0, 0}).empty());
}

TEST(CollisionWorld2D, RegistersStaticGeometry)
{
    SceneComponent2D transform;
    RectanglePhysicalGeometry2D rectangle(transform, MakeProperties());

    CollisionWorld2D world;
    world.Register(&rectangle);

    EXPECT_TRUE(world.IsRegistered(&rectangle));
    EXPECT_EQ(world.GetStaticCount(), 1u);
    EXPECT_EQ(world.GetMovableCount(), 0u);
}

TEST(CollisionWorld2D, RegistersMovableGeometry)
{
    SceneComponent2D transform;
    RectanglePhysicalGeometry2D rectangle(transform, MakeProperties(Mobility::Movable));

    CollisionWorld2D world;
    world.Register(&rectangle);

    EXPECT_EQ(world.GetStaticCount(), 0u);
    EXPECT_EQ(world.GetMovableCount(), 1u);
}

TEST(CollisionWorld2D, RejectsDisabledGeometry)
{
    SceneComponent2D transform;
    RectanglePhysicalGeometry2D rectangle(transform, MakeProperties(Mobility::Static, false));

    CollisionWorld2D world;
    world.Register(&rectangle);

    EXPECT_FALSE(world.IsRegistered(&rectangle));
    EXPECT_EQ(world.GetTotalCount(), 0u);
}

TEST(CollisionWorld2D, DuplicateRegistrationIsIgnored)
{
    SceneComponent2D transform;
    RectanglePhysicalGeometry2D rectangle(transform, MakeProperties());

    CollisionWorld2D world;
    world.Register(&rectangle);
    world.Register(&rectangle);

    EXPECT_EQ(world.GetTotalCount(), 1u);
}

TEST(CollisionWorld2D, NullRegistrationIsIgnored)
{
    CollisionWorld2D world;

    world.Register(nullptr);
    world.Unregister(nullptr);

    EXPECT_FALSE(world.IsRegistered(nullptr));
    EXPECT_EQ(world.GetTotalCount(), 0u);
}

TEST(CollisionWorld2D, PointQueryFindsRectangle)
{
    SceneComponent2D transform;
    transform.SetPosition({100.0f, 50.0f});

    RectanglePhysicalGeometry2D rectangle(
        transform, MakeProperties(), {20.0f, 10.0f});

    CollisionWorld2D world;
    world.Register(&rectangle);

    auto results = world.QueryPoint({105.0f, 52.0f});

    ASSERT_EQ(results.size(), 1u);
    EXPECT_EQ(results[0].geometry, &rectangle);
    EXPECT_EQ(
        results[0].worldPoint,
        glm::vec2(105.0f, 52.0f));

    EXPECT_EQ(
        world.QueryFirstPoint({105.0f, 52.0f}),
        &rectangle);
}

TEST(CollisionWorld2D, PointQueryMissesRectangle)
{
    SceneComponent2D transform;
    RectanglePhysicalGeometry2D rectangle(
        transform, MakeProperties());

    CollisionWorld2D world;
    world.Register(&rectangle);

    EXPECT_TRUE(world.QueryPoint({100, 100}).empty());
    EXPECT_EQ(
        world.QueryFirstPoint({100, 100}),
        nullptr);
}

TEST(CollisionWorld2D, QueryReturnsOverlappingGeometry)
{
    SceneComponent2D firstTransform;
    SceneComponent2D secondTransform;

    RectanglePhysicalGeometry2D first(
        firstTransform, MakeProperties(), {20, 20});

    RectanglePhysicalGeometry2D second(
        secondTransform, MakeProperties(), {10, 10});

    CollisionWorld2D world;
    world.Register(&first);
    world.Register(&second);

    const auto results = world.QueryPoint({0, 0});

    ASSERT_EQ(results.size(), 2u);
    EXPECT_EQ(results[0].geometry, &first);
    EXPECT_EQ(results[1].geometry, &second);
}

TEST(CollisionWorld2D, StaticGeometryIsQueriedFirst)
{
    SceneComponent2D staticTransform;
    SceneComponent2D movableTransform;

    RectanglePhysicalGeometry2D movable(
        movableTransform,
        MakeProperties(Mobility::Movable));

    RectanglePhysicalGeometry2D stationary(
        staticTransform,
        MakeProperties(Mobility::Static));

    CollisionWorld2D world;

    world.Register(&movable);
    world.Register(&stationary);

    EXPECT_EQ(
        world.QueryFirstPoint({0, 0}),
        &stationary);
}

TEST(CollisionWorld2D, MovableGeometryUsesCurrentTransform)
{
    SceneComponent2D transform;

    RectanglePhysicalGeometry2D rectangle(
        transform,
        MakeProperties(Mobility::Movable),
        {10, 10});

    CollisionWorld2D world;
    world.Register(&rectangle);

    EXPECT_EQ(world.QueryFirstPoint({0, 0}), &rectangle);

    transform.SetPosition({100, 50});

    EXPECT_EQ(world.QueryFirstPoint({0, 0}), nullptr);
    EXPECT_EQ(
        world.QueryFirstPoint({100, 50}),
        &rectangle);
}

TEST(CollisionWorld2D, UnregisterRemovesGeometry)
{
    SceneComponent2D transform;
    RectanglePhysicalGeometry2D rectangle(
        transform, MakeProperties());

    CollisionWorld2D world;
    world.Register(&rectangle);

    world.Unregister(&rectangle);

    EXPECT_FALSE(world.IsRegistered(&rectangle));
    EXPECT_EQ(world.GetTotalCount(), 0u);
    EXPECT_TRUE(world.QueryPoint({0, 0}).empty());
}

TEST(CollisionWorld2D, UnregisterAllowsReregistration)
{
    SceneComponent2D transform;
    RectanglePhysicalGeometry2D rectangle(
        transform, MakeProperties());

    CollisionWorld2D world;

    world.Register(&rectangle);
    world.Unregister(&rectangle);
    world.Register(&rectangle);

    EXPECT_EQ(world.GetTotalCount(), 1u);
    EXPECT_TRUE(world.IsRegistered(&rectangle));
}

TEST(CollisionWorld2D, ClearRemovesAllRegistrations)
{
    SceneComponent2D firstTransform;
    SceneComponent2D secondTransform;

    RectanglePhysicalGeometry2D first(
        firstTransform, MakeProperties());

    RectanglePhysicalGeometry2D second(
        secondTransform,
        MakeProperties(Mobility::Movable));

    CollisionWorld2D world;
    world.Register(&first);
    world.Register(&second);

    ASSERT_EQ(world.GetTotalCount(), 2u);

    world.Clear();

    EXPECT_EQ(world.GetStaticCount(), 0u);
    EXPECT_EQ(world.GetMovableCount(), 0u);
    EXPECT_TRUE(world.QueryPoint({0, 0}).empty());
}

TEST(CollisionWorld2D, UnregisterUnknownGeometryIsSafe)
{
    SceneComponent2D transform;
    RectanglePhysicalGeometry2D rectangle(
        transform, MakeProperties());

    CollisionWorld2D world;

    world.Unregister(&rectangle);

    EXPECT_EQ(world.GetTotalCount(), 0u);
}

TEST(CollisionWorld2D, CollisionNotificationsPreservePhysicalState)
{
    SceneComponent2D sourceTransform;
    SceneComponent2D targetTransform;

    targetTransform.SetPosition({ 15.0f, 0.0f });

    PhysicalProperties2D properties;
    properties.collisionEnabled = true;
    properties.overlapEnabled = true;
    properties.geometryType = PhysicalGeometryType::Circle;
    properties.mobility = Mobility::Movable;

    CirclePhysicalGeometry2D source(sourceTransform, properties, 10.0f);
    CirclePhysicalGeometry2D target(targetTransform, properties, 10.0f);

    source.SetLinearVelocity({ 100.0f, 0.0f });
    target.SetLinearVelocity({ -50.0f, 0.0f });

    CollisionWorld2D world;

    world.Register(&source);
    world.Register(&target);

    int sourceNotifications = 0;
    int targetNotifications = 0;

    source.RegisterCollisionBeginEvent(
        [&](const HitResult2D& hit)
        {
            ++sourceNotifications;

            EXPECT_EQ(hit.geometry, &target);

            EXPECT_EQ(
                hit.sourceState.linearVelocity,
                glm::vec2(100.0f, 0.0f));

            EXPECT_EQ(
                hit.targetState.linearVelocity,
                glm::vec2(-50.0f, 0.0f));

            // Modify the live physical state.
            source.SetLinearVelocity({ -50.0f, 0.0f });
        });

    target.RegisterCollisionBeginEvent(
        [&](const HitResult2D& hit)
        {
            ++targetNotifications;

            EXPECT_EQ(hit.geometry, &source);

            EXPECT_EQ(
                hit.sourceState.linearVelocity,
                glm::vec2(-50.0f, 0.0f));

            // Snapshot must retain the original value.
            EXPECT_EQ(
                hit.targetState.linearVelocity,
                glm::vec2(100.0f, 0.0f));

            // Live physical state has already changed.
            EXPECT_EQ(
                hit.geometry->GetLinearVelocity(),
                glm::vec2(-50.0f, 0.0f));
        });

    world.TestCollisions();

    EXPECT_EQ(sourceNotifications, 1);
    EXPECT_EQ(targetNotifications, 1);
}

TEST(CollisionWorld2D, CircleRectangleFaceCollision)
{
    SceneComponent2D circleTransform;
    SceneComponent2D rectangleTransform;

    CirclePhysicalGeometry2D circle(circleTransform, MakeCircleProperties(), 8.0f);

    RectanglePhysicalGeometry2D rectangle(rectangleTransform, MakeProperties(), { 20.0f, 20.0f });

    CollisionWorld2D world;
    HitResult2D hit;

    circleTransform.SetPosition({ 15.0f, 0.0f });

    ASSERT_TRUE(world.TestCollision(circle, rectangle, hit));

    EXPECT_EQ(hit.geometry, &rectangle);
    EXPECT_EQ(hit.normal, glm::vec2(1.0f, 0.0f));
    EXPECT_FLOAT_EQ(hit.penetrationDepth, 3.0f);
    EXPECT_EQ(hit.worldPoint, glm::vec2(8.5f, 0.0f));

    // Touching the rectangle.
    circleTransform.SetPosition({ 18.0f, 0.0f });

    ASSERT_TRUE(world.TestCollision(circle, rectangle, hit));
    EXPECT_FLOAT_EQ(hit.penetrationDepth, 0.0f);

    // Separated from the rectangle.
    circleTransform.SetPosition({ 19.0f, 0.0f });

    EXPECT_FALSE(world.TestCollision(circle, rectangle, hit));
    EXPECT_EQ(hit.geometry, nullptr);
}

TEST(CollisionWorld2D, CircleRectangleCornerCollision)
{
    SceneComponent2D circleTransform;
    SceneComponent2D rectangleTransform;

    circleTransform.SetPosition({ 13.0f, 14.0f });

    CirclePhysicalGeometry2D circle(circleTransform, MakeCircleProperties(), 6.0f);

    RectanglePhysicalGeometry2D rectangle(rectangleTransform, MakeProperties(), { 20.0f, 20.0f });

    CollisionWorld2D world;
    HitResult2D hit;

    ASSERT_TRUE(world.TestCollision(circle, rectangle, hit));

    EXPECT_NEAR(hit.normal.x, 0.6f, 1e-5f);
    EXPECT_NEAR(hit.normal.y, 0.8f, 1e-5f);

    EXPECT_FLOAT_EQ(hit.penetrationDepth, 1.0f);

    EXPECT_NEAR(hit.worldPoint.x, 9.7f, 1e-5f);
    EXPECT_NEAR(hit.worldPoint.y, 9.6f, 1e-5f);
}

TEST(CollisionWorld2D, CircleInsideRectangle)
{
    SceneComponent2D circleTransform;
    SceneComponent2D rectangleTransform;

    circleTransform.SetPosition({ 6.0f, 0.0f });

    CirclePhysicalGeometry2D circle(circleTransform, MakeCircleProperties(), 3.0f);

    RectanglePhysicalGeometry2D rectangle(rectangleTransform, MakeProperties(), { 20.0f, 20.0f });

    CollisionWorld2D world;
    HitResult2D hit;

    ASSERT_TRUE(world.TestCollision(circle, rectangle, hit));

    EXPECT_EQ(hit.normal, glm::vec2(1.0f, 0.0f));
    EXPECT_FLOAT_EQ(hit.penetrationDepth, 7.0f);
}

TEST(CollisionWorld2D, CircleRotatedRectangleCollision)
{
    SceneComponent2D circleTransform;
    SceneComponent2D rectangleTransform;

    circleTransform.SetPosition({ 8.0f, 0.0f });
    rectangleTransform.SetRotation(90.0f);

    CirclePhysicalGeometry2D circle(circleTransform, MakeCircleProperties(), 4.0f);

    RectanglePhysicalGeometry2D rectangle(rectangleTransform, MakeProperties(), { 20.0f, 10.0f });

    CollisionWorld2D world;
    HitResult2D hit;

    ASSERT_TRUE(world.TestCollision(circle, rectangle, hit));

    EXPECT_NEAR(hit.normal.x, 1.0f, 1e-5f);
    EXPECT_NEAR(hit.normal.y, 0.0f, 1e-5f);

    EXPECT_NEAR(hit.penetrationDepth, 1.0f, 1e-5f);
}

TEST(CollisionWorld2D, RectangleCircleReversesHitResult)
{
    SceneComponent2D circleTransform;
    SceneComponent2D rectangleTransform;

    circleTransform.SetPosition({ 15.0f, 0.0f });

    CirclePhysicalGeometry2D circle(circleTransform, MakeCircleProperties(), 8.0f);
    RectanglePhysicalGeometry2D rectangle(rectangleTransform, MakeProperties(), { 20.0f, 20.0f });

    CollisionWorld2D world;

    HitResult2D circleHit;
    HitResult2D rectangleHit;

    ASSERT_TRUE(world.TestCollision(circle, rectangle, circleHit));

    ASSERT_TRUE(world.TestCollision(rectangle, circle, rectangleHit));

    EXPECT_EQ(circleHit.geometry, &rectangle);
    EXPECT_EQ(rectangleHit.geometry, &circle);

    EXPECT_EQ(circleHit.normal, -rectangleHit.normal);

    EXPECT_EQ(circleHit.worldPoint, rectangleHit.worldPoint);

    EXPECT_FLOAT_EQ(circleHit.penetrationDepth, rectangleHit.penetrationDepth);
}

TEST(CollisionWorld2D, RectangleRectangleCollision)
{
    SceneComponent2D sourceTransform;
    SceneComponent2D targetTransform;

    sourceTransform.SetPosition({ 15.0f, 0.0f });

    RectanglePhysicalGeometry2D source(
        sourceTransform,
        MakeProperties(Mobility::Movable),
        { 20.0f, 20.0f });

    RectanglePhysicalGeometry2D target(
        targetTransform,
        MakeProperties(),
        { 20.0f, 20.0f });

    CollisionWorld2D world;
    HitResult2D hit;

    ASSERT_TRUE(world.TestCollision(source, target, hit));

    EXPECT_EQ(hit.geometry, &target);
    EXPECT_EQ(hit.normal, glm::vec2(1.0f, 0.0f));
    EXPECT_FLOAT_EQ(hit.penetrationDepth, 5.0f);
    EXPECT_EQ(hit.worldPoint, glm::vec2(7.5f, 0.0f));

    // Touching.
    sourceTransform.SetPosition({ 20.0f, 0.0f });

    ASSERT_TRUE(world.TestCollision(source, target, hit));
    EXPECT_FLOAT_EQ(hit.penetrationDepth, 0.0f);

    // Separated.
    sourceTransform.SetPosition({ 21.0f, 0.0f });

    EXPECT_FALSE(world.TestCollision(source, target, hit));
    EXPECT_EQ(hit.geometry, nullptr);
}

TEST(CollisionWorld2D, RotatedRectangleCollision)
{
    SceneComponent2D sourceTransform;
    SceneComponent2D targetTransform;

    sourceTransform.SetPosition({ 12.0f, 0.0f });
    sourceTransform.SetRotation(90.0f);

    RectanglePhysicalGeometry2D source(
        sourceTransform,
        MakeProperties(Mobility::Movable),
        { 20.0f, 10.0f });

    RectanglePhysicalGeometry2D target(
        targetTransform,
        MakeProperties(),
        { 20.0f, 20.0f });

    CollisionWorld2D world;
    HitResult2D hit;

    ASSERT_TRUE(world.TestCollision(source, target, hit));

    EXPECT_NEAR(hit.normal.x, 1.0f, 1e-5f);
    EXPECT_NEAR(hit.normal.y, 0.0f, 1e-5f);
    EXPECT_NEAR(hit.penetrationDepth, 3.0f, 1e-5f);
}

TEST(CollisionWorld2D, RotatedRectangleSeparatingAxis)
{
    SceneComponent2D sourceTransform;
    SceneComponent2D targetTransform;

    sourceTransform.SetPosition({ 15.0f, 15.0f });
    sourceTransform.SetRotation(45.0f);

    RectanglePhysicalGeometry2D source(
        sourceTransform,
        MakeProperties(Mobility::Movable),
        { 10.0f, 10.0f });

    RectanglePhysicalGeometry2D target(
        targetTransform,
        MakeProperties(),
        { 20.0f, 20.0f });

    CollisionWorld2D world;
    HitResult2D hit;

    EXPECT_FALSE(world.TestCollision(source, target, hit));
}

TEST(CollisionWorld2D, RectangleInsideRectangle)
{
    SceneComponent2D sourceTransform;
    SceneComponent2D targetTransform;

    sourceTransform.SetPosition({ 6.0f, 0.0f });

    RectanglePhysicalGeometry2D source(
        sourceTransform,
        MakeProperties(Mobility::Movable),
        { 6.0f, 6.0f });

    RectanglePhysicalGeometry2D target(
        targetTransform,
        MakeProperties(),
        { 20.0f, 20.0f });

    CollisionWorld2D world;
    HitResult2D hit;

    ASSERT_TRUE(world.TestCollision(source, target, hit));

    EXPECT_EQ(hit.normal, glm::vec2(1.0f, 0.0f));
    EXPECT_FLOAT_EQ(hit.penetrationDepth, 7.0f);
}

TEST(CollisionWorld2D, RectangleRectangleReversesHitResult)
{
    SceneComponent2D sourceTransform;
    SceneComponent2D targetTransform;

    RectanglePhysicalGeometry2D source(
        sourceTransform,
        MakeProperties(Mobility::Movable),
        { 20.0f, 20.0f });

    RectanglePhysicalGeometry2D target(
        targetTransform,
        MakeProperties(),
        { 20.0f, 20.0f });

    CollisionWorld2D world;

    HitResult2D sourceHit;
    HitResult2D targetHit;

    ASSERT_TRUE(world.TestCollision(source, target, sourceHit));
    ASSERT_TRUE(world.TestCollision(target, source, targetHit));

    EXPECT_EQ(sourceHit.geometry, &target);
    EXPECT_EQ(targetHit.geometry, &source);

    EXPECT_EQ(sourceHit.normal, -targetHit.normal);

    EXPECT_FLOAT_EQ(
        sourceHit.penetrationDepth,
        targetHit.penetrationDepth);

    EXPECT_FLOAT_EQ(sourceHit.penetrationDepth, 20.0f);

    EXPECT_EQ(sourceHit.worldPoint, targetHit.worldPoint);
}

TEST(CollisionWorld2D, RectangleRectangleContactPoint)
{
    SceneComponent2D sourceTransform;
    SceneComponent2D targetTransform;

    sourceTransform.SetPosition({ 15.0f, 6.0f });

    RectanglePhysicalGeometry2D source(
        sourceTransform,
        MakeProperties(Mobility::Movable),
        { 20.0f, 10.0f });

    RectanglePhysicalGeometry2D target(
        targetTransform,
        MakeProperties(),
        { 20.0f, 20.0f });

    CollisionWorld2D world;
    HitResult2D hit;

    ASSERT_TRUE(world.TestCollision(source, target, hit));

    EXPECT_EQ(hit.normal, glm::vec2(1.0f, 0.0f));
    EXPECT_FLOAT_EQ(hit.penetrationDepth, 5.0f);

    EXPECT_NEAR(hit.worldPoint.x, 7.5f, 1e-5f);
    EXPECT_NEAR(hit.worldPoint.y, 5.5f, 1e-5f);
}

TEST(CollisionWorld2D, CollectsCollisionStatistics)
{
    SceneComponent2D sourceTransform;
    SceneComponent2D targetTransform;

    targetTransform.SetPosition({ 15.0f, 0.0f });

    PhysicalProperties2D sourceProperties;
    sourceProperties.collisionEnabled = true;
    sourceProperties.overlapEnabled = true;
    sourceProperties.geometryType = PhysicalGeometryType::Circle;
    sourceProperties.mobility = Mobility::Movable;

    auto targetProperties = sourceProperties;
    targetProperties.mobility = Mobility::Static;

    CirclePhysicalGeometry2D source(sourceTransform, sourceProperties, 10.0f);
    CirclePhysicalGeometry2D target(targetTransform, targetProperties, 10.0f);

    CollisionWorld2D world;

    world.Register(&source);
    world.Register(&target);

    world.SetStatisticsEnabled(true);

    // First pass: collision begins.
    world.TestCollisions();

    auto statistics = world.GetLastStatistics();

    EXPECT_EQ(statistics.staticGeometryCount, 1u);
    EXPECT_EQ(statistics.movableGeometryCount, 1u);
    EXPECT_EQ(statistics.candidatePairCount, 1u);
    EXPECT_EQ(statistics.collisionTestCount, 1u);
    EXPECT_EQ(statistics.overlappingPairCount, 1u);
    EXPECT_EQ(statistics.collisionBeginCount, 1u);
    EXPECT_EQ(statistics.collisionEndCount, 0u);

    EXPECT_GE(statistics.totalMilliseconds, 0.0);

    // Second pass: existing overlap persists.
    world.TestCollisions();

    statistics = world.GetLastStatistics();

    EXPECT_EQ(statistics.collisionTestCount, 1u);
    EXPECT_EQ(statistics.overlappingPairCount, 1u);
    EXPECT_EQ(statistics.collisionBeginCount, 0u);
    EXPECT_EQ(statistics.collisionEndCount, 0u);

    // Third pass: collision ends.
    targetTransform.SetPosition({ 100.0f, 0.0f });

    world.TestCollisions();

    statistics = world.GetLastStatistics();

    EXPECT_EQ(statistics.collisionTestCount, 1u);
    EXPECT_EQ(statistics.overlappingPairCount, 0u);
    EXPECT_EQ(statistics.collisionBeginCount, 0u);
    EXPECT_EQ(statistics.collisionEndCount, 1u);

    // Statistics collection can be disabled.
    world.SetStatisticsEnabled(false);

    world.TestCollisions();

    EXPECT_EQ(
        world.GetLastStatistics().collisionTestCount,
        0u);
}