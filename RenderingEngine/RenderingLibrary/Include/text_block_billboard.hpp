// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.
#pragma once

#include "text_block_3d.hpp"
#include "rendering_engine_export.hpp"

namespace rendering_engine
{
/**
 * @brief Represents camera-facing text in 3D space.
 *
 * Extends TextBlock3D by automatically orienting text
 * toward the camera during rendering.
 *
 * Preserves the drawable's world position and world scale
 * while replacing its orientation with the camera orientation.
 *
 * Text remains aligned with the camera image plane,
 * independently of camera rotation.
 *
 * The drawable participates in normal 3D rendering,
 * including perspective projection and depth testing.
 */
class RE_API TextBlockBillboard : public TextBlock3D
{
public:
	using TextBlock3D::TextBlock3D;

protected:
	/**
	 * @brief Calculates a camera-facing model transformation.
	 * @param camera Camera used to render the billboard.
	 * @return Camera-aligned model transformation matrix.
	 */
	glm::mat4 CalculateModelMatrix(const Camera& camera) override;

};

} // namespace rendering_engine