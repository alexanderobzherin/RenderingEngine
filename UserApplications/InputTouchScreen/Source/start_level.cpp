#include "start_level.hpp"
#include "camera.hpp"
#include "camera_2d.hpp"
#include "scene_manager.hpp"
#include "spawn_drawables.hpp"
#include "static_mesh.hpp"
#include "quad_2d.hpp"
#include "color_space.hpp"
#include "touch_screen_manager.hpp"
#include "touch_effect_actor.hpp"

using namespace rendering_engine;

namespace application
{

StartLevel::StartLevel(SceneManager& sceneManager)
	:
	Scene(sceneManager)
{}

void StartLevel::Initialize()
{
	Scene::Initialize();

	SetBackgroundColor(ColorSpace::SRGBToLinear(glm::vec3(0.008f, 0.231f, 0.357f)));

	mTouchScreenManager = SpawnActor2D<TouchScreenManager>();
	mTestTouchEffect = SpawnActor2D<TouchEffectActor>();
}
void StartLevel::Update(float deltaTime)
{
	Scene::Update(deltaTime);
}
}