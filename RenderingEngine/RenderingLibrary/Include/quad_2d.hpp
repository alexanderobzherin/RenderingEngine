// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "rendering_engine_export.hpp"
#include "drawable_2d.hpp"
#include "material_types.hpp"

namespace rendering_engine
{
class Scene;
/**
 * @class Quad2D
 * @brief 2D drawable component for rendering rectangular primitives.
 *
 * Represents a simple 2D quad used for sprites, UI widgets, text, or procedural
 * materials. Provides a lightweight implementation of a 2D drawable
 * with transform and material properties inherited from Drawable2D.
 *
 * @note Not copyable or assignable.
 * @see Drawable2D, DrawableComponent, SceneComponent2D, Camera2D
 */
class RE_API Quad2D : public Drawable2D
{
public:
	/**
	 * @brief Constructs a 2D quad using a named material.
	 *
	 * The material is resolved through the engine's material
	 * cache during initialization.
	 *
	 * @param materialName Name of the material used by the quad.
	 * @param renderContext Rendering resource context.
	 * @param scene Reference to the owning Scene.
	 */
	Quad2D(std::string materialName, RenderResourceContext renderContext, Scene& scene);

	/**
	 * @copydoc DrawableComponent::Initialize
	 */
	void Initialize() override;

	/**
	 * @copydoc DrawableComponent::Update
	 */
	void Update(float deltaTime) override;

	/**
	 * @copydoc Drawable2D::Draw
	 */
	void Draw(const Camera2D& camera) override;
	/**
	 * @brief Sets a floating-point material parameter.
	 *
	 * @param name Name of the material parameter.
	 * @param value Floating-point parameter value.
	 */
	void SetMaterialParameter(const std::string& name, float value);
	/**
	 * @brief Sets a two-component vector material parameter.
	 *
	 * @param name Name of the material parameter.
	 * @param value Two-component vector value.
	 */
	void SetMaterialParameter(const std::string& name, const glm::vec2& value);
	/**
	 * @brief Sets a three-component vector material parameter.
	 *
	 * @param name Name of the material parameter.
	 * @param value Three-component vector value.
	 */
	void SetMaterialParameter(const std::string& name, const glm::vec3& value);
	/**
	 * @brief Sets a four-component vector material parameter.
	 *
	 * @param name Name of the material parameter.
	 * @param value Four-component vector value.
	 */
	void SetMaterialParameter(const std::string& name, const glm::vec4& value);

	Quad2D(const Quad2D& rhs) = delete;
	Quad2D& operator=(const Quad2D& rhs) = delete;

private:
	std::string mMaterialName;
};

} // namespace rendering_engine
