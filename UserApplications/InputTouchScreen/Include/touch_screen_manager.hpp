// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2026 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "actor_2d.hpp"
#include "input_event.hpp"

using namespace rendering_engine;

namespace rendering_engine
{

}

namespace application
{

class TouchScreenManager : public Actor2D
{
public:
	TouchScreenManager(Scene& scene);

	void Initialize() override;

	void Update(float deltaTime) override;

private:
	void ProcessInputEvent(const InputEvent& inputEvent);
	void ProcessMouseClick(const MouseButtonEvent& mouseEvent);
	void ProcessTouchInput(const TouchEvent& touchEvent);
	void SpawnTouchEffectAtPos(const glm::vec2& position);
};

} // namespace application