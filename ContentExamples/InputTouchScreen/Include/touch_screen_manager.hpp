// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "actor_2d.hpp"
#include "input_event.hpp"

#include <vector>

using namespace rendering_engine;

namespace rendering_engine
{
}

namespace application
{
class TouchCoordinatesActor;

class TouchScreenManager : public Actor2D
{
public:
	TouchScreenManager(Scene& scene);

	void Initialize() override;

	void Update(float deltaTime) override;

	void UnregisterTouchCoordinatesActor(TouchCoordinatesActor* actor);

private:
	void ProcessInputEvent(const InputEvent& inputEvent);
	void ProcessMouseClick(const MouseButtonEvent& mouseEvent);
	void ProcessTouchInput(const TouchEvent& touchEvent);
	void SpawnTouchEffectAtPos(const glm::vec2& position);
	void SpawnTouchCoordinateLabel(const glm::vec2& screenCoord);

	void UpdateCoordinateLayout();

private:
	std::vector<TouchCoordinatesActor*> mTouchCoordinatesActors;
	static const float sTopPad;
	static const float sRowPadding;

	//const glm::vec2 mTopCenterPos{-300.0f, -300.0f};
	//const glm::vec2 mRowHeight{0.0f, 50.0f};
};

} // namespace application