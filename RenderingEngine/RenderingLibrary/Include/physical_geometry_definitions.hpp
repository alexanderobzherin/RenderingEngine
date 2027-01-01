// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include <glm/glm.hpp>

namespace rendering_engine
{
/**
 * @brief Defines the shape of a 2D physical geometry.
 */
enum class PhysicalGeometryType
{
    Rectangle,
    Circle,
    Polygon
};
/**
 * @brief Defines whether a physical geometry can move.
 */
enum class Mobility
{
    Static,
    Movable
};
/**
 * @brief Configuration properties for a 2D physical geometry.
 */
struct PhysicalProperties2D
{
    /// Enables collision detection for the geometry.
    bool collisionEnabled = false;
    /// Shape used for collision detection.
    PhysicalGeometryType geometryType = PhysicalGeometryType::Rectangle;
    /// Defines whether the geometry is static or movable.
    Mobility mobility = Mobility::Static;
    /// Enables participation in automatic geometry overlap detection.
    /// Applies to both static and movable geometries.
    bool overlapEnabled = false;
};

struct PhysicalState2D
{
    glm::vec2 linearVelocity{ 0.0f };
    float angularVelocity = 0.0f;
};

class PhysicalGeometry2D;
/**
 * @brief Result of a two-dimensional geometrical query.
 */
struct HitResult2D
{
    /// Physical geometry that was hit.
    PhysicalGeometry2D* geometry = nullptr;
    /// Query or representative contact point in world coordinates.
    glm::vec2 worldPoint{ 0.0f };
    /// World-space contact normal, if applicable.
    glm::vec2 normal{ 0.0f };
    /// Separation distance along the contact normal, if applicable.
    float penetrationDepth = 0.0f;
    /// Physical state of the source at the time of collision detection.
    /// Applicable to geometry-pair collision queries.
    PhysicalState2D sourceState{};
    /// Physical state of the target at the time of collision detection.
    /// Applicable to geometry-pair collision queries.
    PhysicalState2D targetState{};
};

} // namespace rendering_engine
