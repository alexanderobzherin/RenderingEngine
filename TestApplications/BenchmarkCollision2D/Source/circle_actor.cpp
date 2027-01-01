#include "circle_actor.hpp"
#include "create_actor_2d_subobject.hpp"
#include "scene_component_2d.hpp"

#include "interaction_router_2d.hpp"
#include "start_level.hpp"

#include <cmath>

using namespace rendering_engine;

namespace application
{
CircleActor::CircleActor(Scene& scene)
	:
	Actor2D(scene)
{}

void CircleActor::Initialize()
{
	Actor2D::Initialize();

	bUpdateOnTick = true;

    const auto& level = static_cast<StartLevel&>(GetScene());
    mRadius = level.GetCircleSpawnRadius();

    Circle2D::Properties properties;
    properties.radius = mRadius;
    properties.color = glm::vec4(0.45f, 0.78f, 0.96f, 1.0f);
    properties.outlineColor = glm::vec4(1.0f);
    properties.outlineThickness = 2.0f;
    properties.physical.collisionEnabled = true;
    properties.physical.overlapEnabled = true;
    properties.physical.geometryType = PhysicalGeometryType::Circle;
    properties.physical.mobility = Mobility::Movable;

    mCircle = CreateSubobject<Circle2D>(properties);
    mCircle->GetTransform().AttachTo(&mRootComponent);

    InteractionRouter2D::Callbacks callbacks;
    callbacks.onPressed = [this]()
    {
        OnPressed();
    };

    GetScene().GetInteractionRouter2D().RegisterTarget(
        mCircle->GetPhysicalGeometry(),
        callbacks);
    
    mCircle->GetPhysicalGeometry()->RegisterCollisionBeginEvent([this](const HitResult2D& hitResult) {OnCollisionBegin(hitResult);});
}

void CircleActor::Update(float deltaTime)
{
	Actor2D::Update(deltaTime);

    if (IsPendingDestroy())
    {
        return;
    }

    UpdateMovement(deltaTime);
    UpdateColor();
}

void CircleActor::SetVelocity(const glm::vec2& velocity)
{
    auto& level = static_cast<StartLevel&>(GetScene());

    mCircle->GetPhysicalGeometry()->SetLinearVelocity(level.LimitLinearVelocity(
                                                      velocity,
                                                      "CircleActor: non-finite linear velocity."));
}

const glm::vec2& CircleActor::GetVelocity() const
{
    return mCircle->GetPhysicalGeometry()->GetLinearVelocity();
}

void CircleActor::OnLifetimeIsOver()
{
    auto& level = static_cast<StartLevel&>(GetScene());
    level.RequestCircleSpawn(mRadius);
}

void CircleActor::OnPressed()
{
    if (bIsExpiring)
    {
        return;
    }

    bIsExpiring = true;
    SetVelocity(glm::vec2(0.0f));
    mExpirationStartTime = GetTimeElapsed();
    mLifetime = mExpirationStartTime + sExpirationDuration;
    mCircle->SetColor(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
}

void CircleActor::UpdateMovement(float deltaTime)
{
    auto& level = static_cast<StartLevel&>(GetScene());
    const glm::vec2 halfExtent = level.GetSimulationHalfExtent();

    if (halfExtent.x < mRadius || halfExtent.y < mRadius)
    {
        return;
    }

    glm::vec2 velocity = GetVelocity();
    const glm::vec2 limit = halfExtent - glm::vec2(mRadius);
    glm::vec2 newPosition = GetPosition() + velocity * deltaTime;

    if (!std::isfinite(newPosition.x) || !std::isfinite(newPosition.y))
    {
        level.ReportInvalidPhysicalState("CircleActor: non-finite position.");

        SetVelocity(glm::vec2(0.0f));

        // Preserve the last position if it is still valid.
        // Recover to the origin only if it is already corrupted.
        if (!std::isfinite(GetPosition().x) || !std::isfinite(GetPosition().y))
        {
            SetPosition(glm::vec2(0.0f));
        }

        return;
    }

    if (newPosition.x < -limit.x)
    {
        newPosition.x = -limit.x;
        velocity.x = std::abs(velocity.x);
    }
    else if (newPosition.x > limit.x)
    {
        newPosition.x = limit.x;
        velocity.x = -std::abs(velocity.x);
    }

    if (newPosition.y < -limit.y)
    {
        newPosition.y = -limit.y;
        velocity.y = std::abs(velocity.y);
    }
    else if (newPosition.y > limit.y)
    {
        newPosition.y = limit.y;
        velocity.y = -std::abs(velocity.y);
    }

    if (velocity != GetVelocity())
    {
        SetVelocity(velocity);
    }

    SetPosition(newPosition);
}

void CircleActor::UpdateColor()
{
    if (!bIsExpiring)
    {
        return;
    }

    const float progress = glm::clamp(
        (GetTimeElapsed() - mExpirationStartTime) / sExpirationDuration,
        0.0f,
        1.0f);

    const glm::vec4 red(1.0f, 0.0f, 0.0f, 1.0f);
    const glm::vec4 white(1.0f);
    mCircle->SetColor(glm::mix(red, white, progress));
}

void CircleActor::OnCollisionBegin(const HitResult2D& hitResult)
{
    if (IsPendingDestroy() || !hitResult.geometry)
    {
        return;
    }

    const glm::vec2& sourceVelocity = hitResult.sourceState.linearVelocity;
    const glm::vec2& targetVelocity = hitResult.targetState.linearVelocity;
    const glm::vec2& normal = hitResult.normal;

    if (hitResult.geometry->GetProperties().mobility == Mobility::Static)
    {
        const float normalVelocity = glm::dot(sourceVelocity, normal);

        if (normalVelocity < 0.0f)
        {
            SetVelocity(GetVelocity() - 2.0f * normalVelocity * normal);
        }

        return;
    }

    const glm::vec2 relativeVelocity = sourceVelocity - targetVelocity;
    const float normalVelocity = glm::dot(relativeVelocity, normal);

    if (normalVelocity < 0.0f)
    {
        SetVelocity(GetVelocity() - normalVelocity * normal);
    }
}

} // namespace application
