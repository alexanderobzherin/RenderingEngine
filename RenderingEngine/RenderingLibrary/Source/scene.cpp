#include "scene.hpp"
#include "scene_manager.hpp"
#include "camera_2d.hpp"
#include "camera.hpp"
#include "drawable_2d.hpp"
#include "drawable_3d.hpp"
#include "drawable_component.hpp"
#include "actor.hpp"
#include "actor_2d.hpp"
#include "logger.hpp"
#include "utility.hpp"
#include "stats_overlay.hpp"
#include "i_application.hpp"
#include "input_controller.hpp"
#include "gizmo.hpp"

#include <algorithm>

namespace rendering_engine
{


Scene::Scene(SceneManager& sceneManager)
	:
	mSceneManager(sceneManager),
	mScreenWidth(0.0f),
	mScreenHeight(0.0f),
	mStatsOverlay(nullptr),
	mGizmo(nullptr),
	mInteractionRouter2D(*this)
{
	const auto screenSettings = GetScreenSettings();

	mScreenWidth = static_cast<float>(screenSettings.width);
	mScreenHeight = static_cast<float>(screenSettings.height);
}

void Scene::Initialize()
{
	mActiveCamera3D = std::make_shared<Camera>(*mSceneManager.GetApplication());
	mActiveCamera3D->Initialize();

	mActiveCamera2D = std::make_shared<Camera2D>(*mSceneManager.GetApplication());
	mActiveCamera2D->Initialize();

	AppConfig appConfig = Utility::ReadConfigFile();
	if (appConfig.showStatsOverlay)
	{
		mStatsOverlay = SpawnActor2D<StatsOverlay>();
		PlaceStatOverlay();
	}

	if (appConfig.showOrientationGizmo)
	{
		mGizmo = SpawnActor<Gizmo>();
		mGizmo->SetScale(glm::vec3(0.01f));
		PlaceGizmo();
	}
}

void Scene::Update(float deltaTime)
{
	const auto screenSettings = GetScreenSettings();

	const float width = static_cast<float>(screenSettings.width);
	const float height = static_cast<float>(screenSettings.height);

	if (mScreenWidth != width || mScreenHeight != height)
	{
		mScreenWidth = width;
		mScreenHeight = height;

		PlaceStatOverlay();
	}
	// Synchronize the camera with the actual window dimensions.
	// This runs after GLFW event polling and before mouse hit testing.
	if (mActiveCamera2D)
	{
		if (width > 0.0f && height > 0.0f)
		{
			mActiveCamera2D->SetViewportSize(width, height);
		}

		mActiveCamera2D->Update(deltaTime);
	}
	if (mActiveCamera3D)
	{
		mActiveCamera3D->Update(deltaTime);
	}

	if (auto* input = GetInputController())
	{
		for (const auto& event : input->GetEvents())
		{
			if (const auto* mouseEvent = std::get_if<MouseButtonEvent>(&event))
			{
				mInteractionRouter2D.ProcessMouseButtonEvent(*mouseEvent);
			}
			else if (const auto* touchEvent = std::get_if<TouchEvent>(&event))
			{
				mInteractionRouter2D.ProcessTouchEvent(*touchEvent);
			}
		}
	}

	PlaceGizmo();

	const std::size_t actorCount = mActors.size();

	for (std::size_t i = 0; i < actorCount; ++i)
	{
		auto* actor = mActors[i];

		if (!actor->IsPendingDestroy())
		{
			actor->Update(deltaTime);
		}
	}
	const std::size_t actor2DCount = mActors2D.size();

	for (std::size_t i = 0; i < actor2DCount; ++i)
	{
		auto* actor2D = mActors2D[i];

		if (!actor2D->IsPendingDestroy())
		{
			actor2D->Update(deltaTime);
		}
	}

	for (auto& drawable2D : mDrawables2D)
	{
		drawable2D->Update(deltaTime);
	}
	for (auto& drawable3D : mDrawables3D)
	{
		drawable3D->Update(deltaTime);
	}

	FlushDestroyed();

	mCollisionWorld2D.TestCollisions();
}

void Scene::Draw()
{
	if (mActiveCamera3D)
	{
		for (auto& drawable3D : mDrawables3D)
		{
			drawable3D->Draw(*mActiveCamera3D);
		}
	}

	if (mActiveCamera2D)
	{
		RebuildRenderOrder2D();

		for (auto* drawable2D : mOrderedDrawables2D)
		{
			drawable2D->Draw(*mActiveCamera2D);
		}
	}
}

void Scene::Shutdown()
{
	mInteractionRouter2D.Clear();
    // Finish any queued destroys first (so we don't double-delete later)
    FlushDestroyed();

	mOrderedDrawables2D.clear();
	bRenderOrder2DDirty = true;

	// Destroy drawables FIRST (they may reference actor transforms as parents)
    for (auto* d : mDrawables2D) { if (d) { d->Shutdown(); delete d; } }
    mDrawables2D.clear();

    for (auto* d : mDrawables3D) { if (d) { d->Shutdown(); delete d; } }
    mDrawables3D.clear();

    // Now destroy actors
    for (auto* a : mActors) { if (a) { a->Shutdown(); delete a; } }
    mActors.clear();

	for (auto* a : mActors2D) { if (a) { a->Shutdown(); delete a; } }
	mActors2D.clear();

    mPendingDestroy2D.clear();
    mPendingDestroy3D.clear();
    mPendingDestroyActors.clear();
	mPendingDestroyActors2D.clear();

	mCollisionWorld2D.Clear();

	mStatsOverlay = nullptr;
	mGizmo = nullptr;
}

SceneManager& Scene::GetSceneManager()
{
	return mSceneManager;
}

InputController* Scene::GetInputController()
{
	auto* application = mSceneManager.GetApplication();
	return application ? application->GetInputController() : nullptr;
}

InteractionRouter2D& Scene::GetInteractionRouter2D()
{
	return mInteractionRouter2D;
}

void Scene::LoadScene(std::string newSceneName)
{
	mSceneManager.LoadScene(newSceneName);
}

std::shared_ptr<Camera> Scene::GetActiveCamera3D()
{
	return mActiveCamera3D;
}

std::shared_ptr<Camera2D> Scene::GetActiveCamera2D()
{
	return mActiveCamera2D;
}

void Scene::SetActiveCamera2D(std::shared_ptr<Camera2D> camera)
{
	mActiveCamera2D = std::move(camera);
}

void Scene::DestroyDrawable3D(Drawable3D* drawable3D)
{
	mPendingDestroy3D.push_back(drawable3D);
}

void Scene::DestroyDrawable2D(Drawable2D* drawable2D)
{
	mPendingDestroy2D.push_back(drawable2D);
}

void Scene::DestroyActor(Actor* actor)
{
	mPendingDestroyActors.push_back(actor);
}

void Scene::DestroyActor(Actor2D* actor2D)
{
	mPendingDestroyActors2D.push_back(actor2D);
}

void Scene::FlushDestroyed()
{
	for (auto* d : mPendingDestroy3D)
	{
		auto it = std::find(mDrawables3D.begin(), mDrawables3D.end(), d);
		if (it != mDrawables3D.end())
		{
			(*it)->Shutdown();
			delete* it;
			mDrawables3D.erase(it);
		}
	}
	mPendingDestroy3D.clear();

	for (auto* d : mPendingDestroy2D)
	{
		auto it = std::find(mDrawables2D.begin(), mDrawables2D.end(), d);

		if (it != mDrawables2D.end())
		{
			(*it)->Shutdown();
			delete* it;
			mDrawables2D.erase(it);
			InvalidateRenderOrder2D();
		}
	}
	mPendingDestroy2D.clear();

	for (auto* actor : mPendingDestroyActors)
	{
		auto it = std::find(mActors.begin(), mActors.end(), actor);
		if (it != mActors.end())
		{
			(*it)->Shutdown();
			delete* it;
			mActors.erase(it);
		}
	}
	mPendingDestroyActors.clear();

	for (auto* actor2D : mPendingDestroyActors2D)
	{
		auto it = std::find(mActors2D.begin(), mActors2D.end(), actor2D);
		if (it != mActors2D.end())
		{
			(*it)->Shutdown();
			delete* it;
			mActors2D.erase(it);
		}
	}
	mPendingDestroyActors2D.clear();
}

void Scene::RegisterDrawable2D(Drawable2D* drawable)
{
	mDrawables2D.push_back(drawable);

	InvalidateRenderOrder2D();
}

void Scene::InvalidateRenderOrder2D()
{
	bRenderOrder2DDirty = true;
}

void Scene::RebuildRenderOrder2D()
{
	if (!bRenderOrder2DDirty)
	{
		return;
	}

	mOrderedDrawables2D = mDrawables2D;

	std::stable_sort(
		mOrderedDrawables2D.begin(),
		mOrderedDrawables2D.end(),
		[](const Drawable2D* lhs, const Drawable2D* rhs)
		{
			if (lhs->GetRenderLayer() != rhs->GetRenderLayer())
			{
				return lhs->GetRenderLayer() < rhs->GetRenderLayer();
			}

			return lhs->GetRenderOrder() < rhs->GetRenderOrder();
		});

	bRenderOrder2DDirty = false;
}

void Scene::SetBackgroundColor(glm::vec3 color)
{
	mSceneManager.GetRenderResourceContext().renderer->SetDefaultColor(color.r, color.g, color.b);
}

void Scene::PlaceStatOverlay()
{
	if (mStatsOverlay)
	{
		// Place to top right corner
		const float x = mScreenWidth / 2.0f - 200.0f;
		const float y = -mScreenHeight / 2.0f + 130.0f;
		mStatsOverlay->SetPosition(glm::vec2(x, y));
	}
}

void Scene::PlaceGizmo()
{
	if (!mActiveCamera3D || !mGizmo || mScreenWidth <= 0.0f || mScreenHeight <= 0.0f)
	{
		return;
	}

	constexpr float distance = 1.0f;
	constexpr float insetX = 120.0f;
	constexpr float insetY = 120.0f;

	const auto& camera = *mActiveCamera3D;
	const auto& projection = camera.ProjectionMatrix();
	const auto& view = camera.ViewMatrix();

	// Convert viewport coordinates to normalized device coordinates.
	const float ndcX = 1.0f - 2.0f * glm::min(insetX, mScreenWidth * 0.5f) / mScreenWidth;
	const float ndcY = -1.0f + 2.0f * glm::min(insetY, mScreenHeight * 0.5f) / mScreenHeight;

	// Calculate the corresponding position in camera space.
	const glm::vec3 viewPosition(
		ndcX * distance / projection[0][0],
		ndcY * distance / projection[1][1],
		-distance);

	// Convert from camera space to world space.
	const glm::mat3 cameraRotation = glm::transpose(glm::mat3(view));
	const glm::vec3 worldPosition = cameraRotation * (viewPosition - glm::vec3(view[3]));

	mGizmo->SetPosition(worldPosition);
}

CollisionWorld2D& Scene::GetCollisionWorld2D()
{
	return mCollisionWorld2D;
}

const CollisionWorld2D& Scene::GetCollisionWorld2D() const
{
	return mCollisionWorld2D;
}

std::vector<HitResult2D> Scene::QueryPoint2D(
	const glm::vec2& worldPoint) const
{
	return mCollisionWorld2D.QueryPoint(worldPoint);
}

ScreenSettings Scene::GetScreenSettings() const
{
	const auto* application = mSceneManager.GetApplication();

	return application ? application->GetScreenSettings() : ScreenSettings{};
}

} // namespace rendering_engine
