#include "circle_actor.hpp"
#include "create_actor_2d_subobject.hpp"
#include "scene_component_2d.hpp"

#include "interaction_router_2d.hpp"
#include "start_level.hpp"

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

    Circle2D::Properties properties;
    properties.radius = sRadius;
    properties.color = glm::vec4(0.45f, 0.78f, 0.96f, 1.0f);
    properties.outlineColor = glm::vec4(1.0f);
    properties.outlineThickness = 2.0f;
    properties.physical.collisionEnabled = true;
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
}

void CircleActor::Update(float deltaTime)
{
	Actor2D::Update(deltaTime);

    UpdateMovement(deltaTime);
    UpdateColor();
}

void CircleActor::SetVelocity(const glm::vec2& velocity)
{
    mVelocity = velocity;
}

const glm::vec2& CircleActor::GetVelocity() const
{
    return mVelocity;
}

void CircleActor::OnLifetimeIsOver()
{
    auto& level = static_cast<StartLevel&>(GetScene());
    level.RequestCircleSpawn();
}

void CircleActor::OnPressed()
{
    if (bIsExpiring)
    {
        return;
    }

    bIsExpiring = true;
    mVelocity = glm::vec2(0.0f);
    mExpirationStartTime = GetTimeElapsed();
    mLifetime = mExpirationStartTime + sExpirationDuration;
    mCircle->SetColor(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
}

void CircleActor::UpdateMovement(float deltaTime)
{
    const auto& level = static_cast<const StartLevel&>(GetScene());
    const glm::vec2 halfExtent = level.GetSimulationHalfExtent();

    if (halfExtent.x < sRadius || halfExtent.y < sRadius)
    {
        return;
    }

    const glm::vec2 limit = halfExtent - glm::vec2(sRadius);
    glm::vec2 position = GetPosition() + mVelocity * deltaTime;

    if (position.x < -limit.x)
    {
        position.x = -limit.x;
        mVelocity.x = std::abs(mVelocity.x);
    }
    else if (position.x > limit.x)
    {
        position.x = limit.x;
        mVelocity.x = -std::abs(mVelocity.x);
    }

    if (position.y < -limit.y)
    {
        position.y = -limit.y;
        mVelocity.y = std::abs(mVelocity.y);
    }
    else if (position.y > limit.y)
    {
        position.y = limit.y;
        mVelocity.y = -std::abs(mVelocity.y);
    }

    SetPosition(position);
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

} // namespace application
