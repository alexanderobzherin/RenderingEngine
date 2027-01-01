// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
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
class TouchScreenManager;

class TouchCoordinatesActor : public Actor2D
{
	friend class TouchScreenManager;
public:
	TouchCoordinatesActor(Scene& scene);

	void Initialize() override;
	void Update(float deltaTime) override;
	void SetCoordinateLabel(const glm::vec2& screenCoordinate);
	glm::vec2 GetLabelDimensions() const;

protected:
	void SetParent(TouchScreenManager* parent);
	void OnLifetimeIsOver() override;

private:
	static const glm::vec3 sTextColor;
	TouchScreenManager* mParent;
	TextBlock2D* mTouchPosTextLabel;
};

} // namespace application