#include "touch_screen_manager.hpp"
#include "create_actor_2d_subobject.hpp"
#include "scene_component_2d.hpp"

#include "scene.hpp"
#include "camera_2d.hpp"
#include "input_controller.hpp"
#include "input_event.hpp"

#include "touch_effect_actor.hpp"
#include "touch_coordinates_actor.hpp"

using namespace rendering_engine;

namespace application
{
const float TouchScreenManager::sTopPad = 50.0f;
const float TouchScreenManager::sRowPadding = 0.0f;

TouchScreenManager::TouchScreenManager(Scene& scene)
	:
	Actor2D(scene)
{}

void TouchScreenManager::Initialize()
{
	Actor2D::Initialize();

	bUpdateOnTick = true;
}

void TouchScreenManager::Update(float deltaTime)
{
	Actor2D::Update(deltaTime);
	
	if (auto* input = GetScene().GetInputController())
	{
		for (const auto& event : input->GetEvents())
		{
			ProcessInputEvent(event);
		}
	}
}

void TouchScreenManager::UpdateCoordinateLayout()
{
	for (std::size_t i = 0; i < mTouchCoordinatesActors.size(); ++i)
	{
		// Screen senter coordinate is {0, 0}
		const float labelLength = mTouchCoordinatesActors[i]->GetLabelDimensions().x;
		const float labelHeight = mTouchCoordinatesActors[i]->GetLabelDimensions().y;

		const glm::vec2 topScreen = { 0.0f, -(static_cast<float>(GetScene().GetScreenSettings().height) / 2.0f) };
		const glm::vec2 position = topScreen + glm::vec2{ 0.0f, sTopPad } +
			+glm::vec2{ -(labelLength / 2.0f), (labelHeight* static_cast<float>(i + 1)) + sRowPadding };

		mTouchCoordinatesActors[i]->SetPosition(position);
	}
}

void TouchScreenManager::UnregisterTouchCoordinatesActor(TouchCoordinatesActor* actor)
{
	const auto found = std::find(mTouchCoordinatesActors.begin(), mTouchCoordinatesActors.end(), actor);

	if (found != mTouchCoordinatesActors.end())
	{
		mTouchCoordinatesActors.erase(found);
		UpdateCoordinateLayout();
	}
}

void TouchScreenManager::ProcessInputEvent(const InputEvent& inputEvent)
{
	if (const auto* mouseEvent = std::get_if<MouseButtonEvent>(&inputEvent))
	{
		ProcessMouseClick(*mouseEvent);
	}

	if (const auto* touchEvent = std::get_if<TouchEvent>(&inputEvent))
	{
		ProcessTouchInput(*touchEvent);
	}
}

void TouchScreenManager::ProcessMouseClick(const MouseButtonEvent& mouseEvent)
{
	if (mouseEvent.action == InputAction::Press)
	{
		const float screenX = static_cast<float>(mouseEvent.x);
		const float screenY = static_cast<float>(mouseEvent.y);

		const auto camera = GetScene().GetActiveCamera2D();

		if (!camera)
		{
			return;
		}

		const glm::vec2 world2DPosition = camera->ScreenToWorld({ screenX , screenY });

		SpawnTouchEffectAtPos(world2DPosition);
		SpawnTouchCoordinateLabel({ screenX , screenY });
	}
}

void TouchScreenManager::ProcessTouchInput(const TouchEvent& touchEvent)
{
	if (touchEvent.phase == TouchPhase::Started)
	{
		const float screenX = static_cast<float>(touchEvent.position.x);
		const float screenY = static_cast<float>(touchEvent.position.y);

		const auto camera = GetScene().GetActiveCamera2D();

		if (!camera)
		{
			return;
		}

		const glm::vec2 world2DPosition = camera->ScreenToWorld({ screenX , screenY });

		SpawnTouchEffectAtPos(world2DPosition);
		SpawnTouchCoordinateLabel({ screenX , screenY });
	}
}

void TouchScreenManager::SpawnTouchEffectAtPos(const glm::vec2& position)
{
	auto* actor = GetScene().SpawnActor2D<TouchEffectActor>();
	actor->SetPosition(position);
}

void TouchScreenManager::SpawnTouchCoordinateLabel(const glm::vec2& screenCoord)
{
	auto* actor = GetScene().SpawnActor2D<TouchCoordinatesActor>();
	actor->SetParent(this);
	actor->SetCoordinateLabel(screenCoord);
	mTouchCoordinatesActors.push_back(actor);

	// Screen senter coordinate is {0, 0}
	const float labelLength = actor->GetLabelDimensions().x;
	const float labelHeight = actor->GetLabelDimensions().y;

	const glm::vec2 topScreen = { 0.0f, -(static_cast<float>(GetScene().GetScreenSettings().height) / 2.0f) };
	const glm::vec2 position = topScreen + glm::vec2{0.0f, sTopPad} +
		+ glm::vec2{ -(labelLength / 2.0f), (labelHeight * static_cast<float>(mTouchCoordinatesActors.size())) + sRowPadding };
	actor->SetPosition(position);
}

} // namespace application
