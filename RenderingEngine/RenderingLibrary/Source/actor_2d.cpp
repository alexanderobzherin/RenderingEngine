#include "actor_2d.hpp"
#include "scene.hpp"
#include "scene_manager.hpp"
#include "drawable_2d.hpp"

namespace rendering_engine
{
Actor2D::Actor2D(Scene& scene)
	:
	bUpdateOnTick(true),
	bPendingDestroy(false),
	mLifetime(0.0f),
	mScene(scene),
	mElapsedTime(0.0f)
{
	mRenderContext = mScene.GetSceneManager().GetRenderResourceContext();
}

Actor2D::~Actor2D()
{
}

void Actor2D::Initialize()
{
}

void Actor2D::SetPosition(const glm::vec2& position)
{
	mRootComponent.SetPosition(position);
}

void Actor2D::SetRotation(float angleDegrees)
{
	mRootComponent.SetRotation(angleDegrees);
}

void Actor2D::SetScale(const glm::vec2& scale)
{
	mRootComponent.SetScale(scale);
}

const glm::vec2& Actor2D::GetPosition() const
{
	return mRootComponent.GetPosition();
}

float Actor2D::GetRotation() const
{
	return mRootComponent.GetRotation();
}

const glm::vec2& Actor2D::GetScale() const
{
	return mRootComponent.GetScale();
}

SceneComponent2D& Actor2D::GetTransform()
{
	return mRootComponent;
}

const SceneComponent2D& Actor2D::GetTransform() const
{
	return mRootComponent;
}

void Actor2D::Update(float deltaTime)
{
	mElapsedTime += deltaTime;
	if ((mLifetime > 0.0f) && (mElapsedTime >= mLifetime))
	{
		OnLifetimeIsOver();
		Destroy();
		return;
	}

	if (!bUpdateOnTick)
		return;

	mRootComponent.UpdateWorldMatrix();
}

RenderResourceContext Actor2D::GetRenderContext() const
{
	return mRenderContext;
}

void Actor2D::Destroy()
{
    if (bPendingDestroy)
        return;

    bPendingDestroy = true;

    // Detach wards while they are still valid objects
    for (auto* ward : mWards)
    {
        if (ward)
            ward->GetTransform().AttachTo(nullptr);
    }

    // Now schedule ward destruction
    for (auto* ward : mWards)
    {
        if (ward)
            ward->Destroy();
    }

    mScene.DestroyActor(this);
}

void Actor2D::Shutdown()
{
	mWards.clear();

	mRootComponent.AttachTo(nullptr);
}

Scene& Actor2D::GetScene()
{
	return mScene;
}

void Actor2D::OnLifetimeIsOver()
{
}




} // namespace rendering_engine
