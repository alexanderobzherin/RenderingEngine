// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "rendering_engine_export.hpp"
#include "drawable_3d.hpp"

#include <unordered_map>
#include <string>
#include <cstdint>

namespace rendering_engine
{
class Scene;
struct StaticMeshParams
{
	std::string meshName;

	// {slot number, material name}
	std::unordered_map<uint32_t, std::string> materials;

	bool castShadows = false;
	bool receiveShadows = false;
};

/**
 * @class StaticMesh
 * @brief 3D drawable component for rendering static (non-animated) meshes.
 *
 * @note Not copyable or assignable.
 * @see Drawable3D, DrawableComponent, SceneComponent, Camera
 */
class RE_API StaticMesh : public Drawable3D
{
public:
	/**
	 * @brief Constructs a StaticMesh component associated with a given render context.
	 * @param renderContext Rendering resource context for material and mesh initialization.
	 */
	StaticMesh(RenderResourceContext renderContext, Scene& scene, StaticMeshParams params);

	/**
	 * @copydoc DrawableComponent::Initialize
	 */
	void Initialize() override;

	/**
	 * @copydoc DrawableComponent::Update
	 */
	void Update(float deltaTime) override;

	/**
	 * @copydoc Drawable3D::Draw
	 */
	void Draw(const Camera& camera) override;

	/**
	 * @brief Updates a material parameter for a render batch.
	 *
	 * The modification applies to this drawable's material
	 * parameters without modifying the shared material definition.
	 *
	 * If the render batch index or parameter name does not exist,
	 * or the parameter type does not match, no modification occurs.
	 *
	 * @param slot Zero-based render batch index.
	 * @param name Material parameter name.
	 * @param value New parameter value.
	 */
	void SetMaterialParameter(uint32_t slot, std::string name, float value);
	/// @overload
	void SetMaterialParameter(uint32_t slot, std::string name, glm::vec2 value);
	/// @overload
	void SetMaterialParameter(uint32_t slot, std::string name, glm::vec3 value);
	/// @overload
	void SetMaterialParameter(uint32_t slot, std::string name, glm::vec4 value);

	StaticMesh(const StaticMesh& rhs) = delete;
	StaticMesh& operator=(const StaticMesh& rhs) = delete;

protected:
	StaticMeshParams mParams;
};


} // namespace rendering_engine
