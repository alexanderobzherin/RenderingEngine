// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2026 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "actor_2d.hpp"

using namespace rendering_engine;

namespace rendering_engine
{
class Rectangle2D;
}

namespace application
{

class TouchEffectActor : public Actor2D
{
public:
	TouchEffectActor(Scene& scene);

	void Initialize() override;

	void Update(float deltaTime) override;

private:
	static const glm::vec3 sColor;
	static const glm::vec2 sSize;
	Rectangle2D* mRectangle2D;
};

} // namespace application