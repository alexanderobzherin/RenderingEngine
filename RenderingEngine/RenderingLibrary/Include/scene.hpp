// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include <memory>
#include <vector>
#include <string>

#include "rendering_engine_export.hpp"
#include "i_application.hpp"
#include "drawable_component.hpp"
#include "collision_world_2d.hpp"
#include "interaction_router_2d.hpp"

namespace rendering_engine
{
class SceneManager;
class Camera;
class Camera2D;
class Drawable3D;
class Drawable2D;
class Actor;
class Actor2D;
class StatsOverlay;
class Gizmo;
class InputController;

/**
 * @brief Base class representing a renderable scene.
 *
 * Manages 2D and 3D actors, drawables, and their lifecycle.
 * Provides cameras, input access, 2D collision queries,
 * and interaction routing.
 *
 * Supports deferred destruction of scene-owned objects.
 *
 * @note Scenes are created and managed by SceneManager.
 * @see SceneManager, Drawable3D, Drawable2D, Camera, Camera2D
 */
class RE_API Scene
{
	friend class Drawable3D;
	friend class Drawable2D;
	friend class Actor;
	friend class Actor2D;
public:
	/**
	 * @brief Constructs a Scene instance associated with a SceneManager.
	 * @param sceneManager Reference to the SceneManager that owns this Scene.
	 */
	Scene(SceneManager& sceneManager);
	/**
	 * @brief Virtual destructor for safe polymorphic destruction.
	 */
	virtual ~Scene() = default;
	/**
	 * @brief Initializes scene resources and drawables.
	 *
	 * Called once when the scene becomes active.
	 * Derived classes should override this to load assets and create objects.
	 */
	virtual void Initialize();
	/**
	 * @brief Updates the scene and its objects.
	 *
	 * @param deltaTime Time elapsed since the last frame, in seconds.
	 * 
	 * Actors pending destruction are skipped during actor updates.
	 * The number of actors to update is captured before iterating
	 * over each actor collection. Actors spawned while their
	 * corresponding collection is being updated are first
	 * updated during the next frame.
	 *
	 * Pending destruction is processed during the destruction
	 * flush phase.
	 */
	virtual void Update(float deltaTime);
	/**
	 * @brief Renders the scene's 3D and 2D drawables.
	 *
	 * Uses the corresponding active cameras.
	 */
	virtual void Draw();
	/**
	 * @brief Releases scene-specific resources and prepares for shutdown.
	 *
	 * Called when the scene is being unloaded or replaced.
	 */
	virtual void Shutdown();
	/**
	 * @brief Gets a reference to the SceneManager that owns this scene.
	 * @return Reference to the owning SceneManager.
	 */
	SceneManager& GetSceneManager();
	/**
	 * @brief Returns the application's input controller.
	 *
	 * @return Non-owning pointer to the input controller,
	 *         or nullptr if unavailable.
	 */
	InputController* GetInputController();
	/**
	 * @brief Returns the scene's 2D interaction router.
	 *
	 * @return Reference to the interaction router.
	 */
	InteractionRouter2D& GetInteractionRouter2D();

	/**
	 * @brief Requests to load another scene.
	 * @param newSceneName The name of the registered scene to load next.
	 *
	 * This function delegates to SceneManager::LoadScene().
	 */
	void LoadScene(std::string newSceneName);

	/**
	 * @brief Returns the active 3D camera of the scene.
	 * @return Active 3D camera.
	 */
	std::shared_ptr<Camera>  GetActiveCamera3D();

	/**
	 * @brief Returns the active 2D camera of the scene.
	 * @return Active 2D camera.
	 */
	std::shared_ptr<Camera2D> GetActiveCamera2D();
	/**
	 * @brief Sets the active 2D camera.
	 *
	 * @param camera Camera to activate.
	 */
	void SetActiveCamera2D(std::shared_ptr<Camera2D> camera);

	/**
	 * @brief Returns the scene's 2D collision registry.
	 *
	 * @return Reference to the collision world.
	 */
	CollisionWorld2D& GetCollisionWorld2D();
	const CollisionWorld2D& GetCollisionWorld2D() const;
	/**
	 * @brief Finds physical geometries containing a world-space point.
	 *
	 * @param worldPoint Point to test in world coordinates.
	 * @return All matching geometries.
	 */
	std::vector<HitResult2D> QueryPoint2D(const glm::vec2& worldPoint) const;
	/**
	 * @brief Returns the current application screen settings.
	 *
	 * Provides access to the application screen configuration,
	 * including its current dimensions and fullscreen state.
	 *
	 * @return Current ScreenSettings obtained from the application.
	 */
	ScreenSettings GetScreenSettings() const;

	/**
	 * @brief Spawns and registers a drawable of type T.
	 *
	 * All drawables must be created via this function to ensure
	 * correct Scene-level ownership and lifecycle management.
	 * Creation logic is provided by explicit template specializations.
	 *
	 * @tparam T    Drawable type.
	 * @tparam V Construction argument type.
	 * @param arg  Construction argument.
	 * @return Pointer to the created drawable.
	 */
	template <typename T, typename V>
	T* Spawn(V arg);

	/**
	 * @brief Spawns and registers a 3D actor of type T.
	 *
	 * The actor is:
	 *  - Allocated and owned by the Scene.
	 *  - Stored internally in the 3D actor list.
	 *  - Automatically initialized via Initialize().
	 *
	 * The Scene manages the full lifecycle of the actor, including
	 * deferred destruction and Shutdown() invocation.
	 *
	 * @tparam T Type deriving from Actor.
	 * @return Pointer to the created actor instance.
	 *
	 * @note The returned pointer is owned by the Scene.
	 *       Do not manually delete the actor.
	 *
	 * @see DestroyActor(), SpawnActor2D()
	 */
	template <typename T>
	T* SpawnActor();

	/**
	 * @brief Spawns and registers a 2D actor of type T.
	 *
	 * The actor is:
	 *  - Allocated and owned by the Scene.
	 *  - Stored internally in the 2D actor list.
	 *  - Automatically initialized via Initialize().
	 *
	 * This function mirrors SpawnActor() but operates in the 2D domain.
	 * 2D actors use SceneComponent2D for hierarchical transformations.
	 *
	 * @tparam T Type deriving from Actor2D.
	 * @return Pointer to the created 2D actor instance.
	 *
	 * @note The returned pointer is owned by the Scene.
	 *       Do not manually delete the actor.
	 *
	 * @see SpawnActor(), DestroyActor(Actor2D*)
	 */
	template <typename T>
	T* SpawnActor2D();

protected:
	/**
	 * @brief Schedules a 3D drawable for deferred destruction.
	 *
	 * The drawable will be shut down and removed safely during
	 * the next Scene flush cycle.
	 *
	 * @param drawable3D Pointer to the drawable to destroy.
	 */
	void DestroyDrawable3D(Drawable3D* drawable3D);
	/**
	 * @brief Schedules a 2D drawable for deferred destruction.
	 *
	 * The drawable will be shut down and removed safely during
	 * the next Scene flush cycle.
	 *
	 * @param drawable2D Pointer to the drawable to destroy.
	 */
	void DestroyDrawable2D(Drawable2D* drawable2D);
	/**
	 * @brief Schedules a 3D actor for deferred destruction.
	 *
	 * The actor is not destroyed immediately. Instead, it is placed into
	 * a pending destruction queue and safely removed during the next
	 * Scene update cycle.
	 *
	 * This ensures that destruction does not invalidate iterators or
	 * interfere with the current update/draw pass.
	 *
	 * @param actor Pointer to the actor to destroy.
	 *
	 * @note Do not delete actors manually. Always use Actor::Destroy().
	 */
	void DestroyActor(Actor* actor);
	/**
	 * @brief Schedules a 2D actor for deferred destruction.
	 *
	 * Mirrors DestroyActor(Actor*) but operates on the 2D actor list.
	 * The actor will be safely shut down and deleted during
	 * the next flush phase.
	 *
	 * @param actor2D Pointer to the 2D actor to destroy.
	 *
	 * @note Do not delete actors manually. Always use Actor2D::Destroy().
	 */
	void DestroyActor(Actor2D * actor2D);
	/**
	 * @brief Sets the scene background clear color.
	 *
	 * @param color Linear-space RGB color.
	 */
	void SetBackgroundColor(glm::vec3 color);

	void PlaceStatOverlay();
	void PlaceGizmo();

private:
	/**
	 * @brief Processes all pending destruction queues.
	 *
	 * This method:
	 *  - Shuts down and deletes pending 3D drawables
	 *  - Shuts down and deletes pending 2D drawables
	 *  - Shuts down and deletes pending 3D actors
	 *  - Shuts down and deletes pending 2D actors
	 *
	 * Called internally during Scene::Update() and Scene::Shutdown().
	 *
	 * @note Ensures safe destruction without invalidating update/draw loops.
	 */
	void FlushDestroyed();

	/**
	 * @brief Registers a 2D drawable with the scene.
	 */
	void RegisterDrawable2D(Drawable2D* drawable);

	/**
	 * @brief Marks the cached 2D rendering order as invalid.
	 */
	void InvalidateRenderOrder2D();

	/**
	 * @brief Rebuilds the ordered list of 2D drawables.
	 */
	void RebuildRenderOrder2D();

private:
	SceneManager& mSceneManager;

	float mScreenWidth;
	float mScreenHeight;

	std::shared_ptr<Camera>  mActiveCamera3D;
	std::shared_ptr<Camera2D> mActiveCamera2D;

	std::vector<Drawable3D*> mDrawables3D;
	std::vector<Drawable2D*> mDrawables2D;

	// Non-owning cache of drawables in rendering order.
	std::vector<Drawable2D*> mOrderedDrawables2D;
	bool bRenderOrder2DDirty = true;

	std::vector<Drawable3D*> mPendingDestroy3D;
	std::vector<Drawable2D*> mPendingDestroy2D;

	std::vector<Actor*> mActors;
	std::vector<Actor*> mPendingDestroyActors;

	std::vector<Actor2D*> mActors2D;
	std::vector<Actor2D*> mPendingDestroyActors2D;

	StatsOverlay* mStatsOverlay;
	Gizmo* mGizmo;

	CollisionWorld2D mCollisionWorld2D;
	InteractionRouter2D mInteractionRouter2D;
};	

template <typename T>
inline T* Scene::SpawnActor()
{
	static_assert(std::is_base_of_v<Actor, T>,
		"SpawnActor<T>: T must derive from Actor");

	mActors.push_back(new T(*this));
	T* ptr = static_cast<T*>(mActors.back());

	ptr->Initialize();
	return ptr;
}

template <typename T>
inline T* Scene::SpawnActor2D()
{
	static_assert(std::is_base_of_v<Actor2D, T>,
		"SpawnActor<T>: T must derive from Actor2D");

	mActors2D.push_back(new T(*this));
	T* ptr = static_cast<T*>(mActors2D.back());

	ptr->Initialize();
	return ptr;
}

} // namespace rendering_engine
