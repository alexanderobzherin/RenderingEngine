// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2026 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "actor_2d.hpp"

using namespace rendering_engine;

namespace rendering_engine
{
class TextBlock2D;
}

namespace application
{

class TouchCoordinatesActor : public Actor2D
{
public:
	TouchCoordinatesActor(Scene& scene);

	void Initialize() override;

	void Update(float deltaTime) override;

protected:
	void OnLifetimeIsOver() override;

private:
	TextBlock2D* mTouchPosTextLabel;
};

} // namespace application