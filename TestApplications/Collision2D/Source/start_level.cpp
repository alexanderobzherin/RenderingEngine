#include "start_level.hpp"
#include "camera.hpp"
#include "camera_2d.hpp"
#include "scene_manager.hpp"
#include "spawn_drawables.hpp"
#include "static_mesh.hpp"
#include "quad_2d.hpp"
#include "circle_actor.hpp"
#include "rectangle_actor.hpp"
#include "moving_rectangle_actor.hpp"

#include <glm/gtc/constants.hpp>
#include <cmath>

using namespace rendering_engine;

namespace application
{

StartLevel::StartLevel(SceneManager& sceneManager)
	:
	Scene(sceneManager)
{}

StartLevel::~StartLevel() = default;

void StartLevel::Initialize()
{
	Scene::Initialize();

	auto* rectangleActor1 = SpawnActor2D<RectangleActor>();
	rectangleActor1->SetPosition({-100.0f, 0.0f});
	auto* rectangleActor2 = SpawnActor2D<RectangleActor>();
	rectangleActor2->SetPosition({100.0f, 0.0f });

	SetBackgroundColor(glm::vec3(0.02f, 0.03f, 0.06f));
	UpdateSimulationBounds();

	mPendingSpawns = sCircleCount;

	SpawnPendingCircles();

	std::uniform_real_distribution<float> randomAngle(0.0f, glm::two_pi<float>());
	std::uniform_real_distribution<float> randomAngularVelocity(-glm::half_pi<float>(), glm::half_pi<float>());

	const float direction = randomAngle(mRandomGenerator);

	auto* rectangle = SpawnActor2D<MovingRectangleActor>();
	rectangle->SetPosition({ 0.0f, 0.0f });
	rectangle->SetRotation(glm::degrees(randomAngle(mRandomGenerator)));
	rectangle->SetVelocity(glm::vec2(std::cos(direction), std::sin(direction)) * 80.0f);
	rectangle->SetAngularVelocity(randomAngularVelocity(mRandomGenerator));
}
void StartLevel::Update(float deltaTime)
{
	UpdateSimulationBounds();

	Scene::Update(deltaTime);

	SpawnPendingCircles();
}
void StartLevel::RequestCircleSpawn()
{
	++mPendingSpawns;
}
const glm::vec2& StartLevel::GetSimulationHalfExtent() const
{
	return mSimulationHalfExtent;
}
void StartLevel::UpdateSimulationBounds()
{
	const auto screenSettings = GetScreenSettings();

	mSimulationHalfExtent = glm::vec2(
		static_cast<float>(screenSettings.width),
		static_cast<float>(screenSettings.height))
		* 0.5f;
}
void StartLevel::SpawnPendingCircles()
{
	if (mSimulationHalfExtent.x < CircleActor::sRadius ||
		mSimulationHalfExtent.y < CircleActor::sRadius)
	{
		return;
	}

	while (mPendingSpawns > 0)
	{
		SpawnCircle();
		--mPendingSpawns;
	}
}
void StartLevel::SpawnCircle()
{
	const glm::vec2 limit = mSimulationHalfExtent - glm::vec2(CircleActor::sRadius);

	std::uniform_real_distribution<float> randomX(-limit.x, limit.x);
	std::uniform_real_distribution<float> randomY(-limit.y, limit.y);
	std::uniform_real_distribution<float> randomAngle(0.0f, glm::two_pi<float>());

	const glm::vec2 position(randomX(mRandomGenerator), randomY(mRandomGenerator));
	const float angle = randomAngle(mRandomGenerator);
	const glm::vec2 velocity = glm::vec2(std::cos(angle), std::sin(angle)) * sCircleSpeed;
	auto* circle = SpawnActor2D<CircleActor>();
	circle->SetPosition(position);
	circle->SetVelocity(velocity);
}
}