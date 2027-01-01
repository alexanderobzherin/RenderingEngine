// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "rendering_engine_export.hpp"
#include "physical_geometry_2d.hpp"

namespace rendering_engine
{

/**
    * @brief Circular physical geometry for 2D collision queries.
    *
    * Defines a circle centered at the local origin.
    * Hit-testing accounts for the associated scene
    * component's world transformation.
    */
class RE_API CirclePhysicalGeometry2D final : public PhysicalGeometry2D
{
public:
    CirclePhysicalGeometry2D(SceneComponent2D & transform, PhysicalProperties2D properties, float localRadius = 0.5f);

    bool ContainsPoint(const glm::vec2& worldPoint) const override;

    PhysicalGeometryType GetType() const override;

    float GetLocalRadius() const;

    /**
     * @brief Obtains the world-space representation of the circle.
     *
     * Supports uniform scaling and rotation.
     * Non-uniform scaling and shear are not supported.
     *
     * @param center Circle center in world coordinates.
     * @param radius Circle radius in world units.
     * @return True if a valid world-space circle can be obtained.
     */
    bool TryGetWorldCircle(glm::vec2& center, float& radius) const;

private:
    float mLocalRadius;
};

} // namespace rendering_engine