// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "rendering_engine_export.hpp"
#include "actor.hpp"

namespace rendering_engine
{
class StaticMesh;
class TextBlockBillboard;

/**
 * @brief Visualizes the orientation of a 3D coordinate system.
 *
 * Represents the three coordinate axes using colored
 * arrows and camera-facing text labels:
 *
 * - X axis: red
 * - Y axis: green
 * - Z axis: blue
 *
 * Can be used as a regular scene actor or as a
 * camera-relative orientation indicator.
 */
class RE_API Gizmo : public Actor
{
public:
	Gizmo(Scene& scene);

	void Initialize() override;
	void Update(float deltaTime) override;

private:
	StaticMesh* mOrigin;
	StaticMesh* mArrowBodyX;
	StaticMesh* mArrowHeadX;
	StaticMesh* mArrowBodyY;
	StaticMesh* mArrowHeadY;
	StaticMesh* mArrowBodyZ;
	StaticMesh* mArrowHeadZ;
	TextBlockBillboard* mLabelX;
	TextBlockBillboard* mLabelY;
	TextBlockBillboard* mLabelZ;
};

} // namespace rendering_engine