// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "rendering_engine_export.hpp"
#include "drawable_2d.hpp"
#include "physical_geometry_definitions.hpp"

namespace rendering_engine
{

/**
    * @brief Drawable circle in 2D space.
    *
    * Supports configurable radius, body color,
    * outline color and outline thickness.
    *
    * Reuses the built-in Quad2D mesh and renders
    * a circle procedurally using the Circle2D material.
    *
    * Supports optional physical geometry for
    * collision queries and pointer interactions.
    */
class RE_API Circle2D : public Drawable2D
{
public:
/**
 * @brief Configuration properties for a 2D circle.
 */
struct Properties
{
    /// Circle radius before additional transformations.
    float radius = 25.0f;
    /// Circle body color.
    glm::vec4 color = glm::vec4(1.0f);
    /// Outline color.
    glm::vec4 outlineColor = glm::vec4(1.0f);
    /// Outline thickness in the same units as radius.
    float outlineThickness = 0.0f;
    /// Optional physical geometry configuration.
    PhysicalProperties2D physical
    {
        false,
        PhysicalGeometryType::Circle,
        Mobility::Static
    };
};

public:
    Circle2D(RenderResourceContext renderContext, Scene& scene, Properties properties);

    void Initialize() override;

    void Update(float deltaTime) override;

    void Draw(const Camera2D& camera) override;

    void SetColor(glm::vec4 color);

    void SetOutlineColor(glm::vec4 color);

    void SetOutlineThickness(float thickness);

    /// Returns the configured radius before transformations.
    float GetRadius() const;

    void InitializePhysicalGeometry();

protected:
    Properties mProperties;
};

} // namespace rendering_engine