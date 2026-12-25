// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2026 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.
#pragma once

#include "text_block_3d.hpp"
#include "rendering_engine_export.hpp"

namespace rendering_engine
{

class RE_API TextBlockBillboard : public TextBlock3D
{
public:
	using TextBlock3D::TextBlock3D;

protected:
	glm::mat4 CalculateModelMatrix(const Camera& camera) override;

};

} // namespace rendering_engine