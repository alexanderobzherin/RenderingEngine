// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.
#pragma once

#include "drawable_3d.hpp"
#include "rendering_engine_export.hpp"
#include "vertex_declarations.hpp"
#include "text_block_types.hpp"

namespace rendering_engine
{

class Scene;
class TextRenderer;
class FontResources;
class TextBlockProcessor;

/**
 * @brief Represents a text drawable positioned in 3D space.
 *
 * Text geometry is constructed in the local XY plane
 * and transformed using the drawable's scene component.
 *
 * Supports UTF-8 text, text shaping, font atlas resources,
 * text color and outline rendering.
 *
 * Font size determines the glyph geometry resolution,
 * while the drawable's scale determines its size in world space.
 *
 * Text processing functionality is shared with TextBlock2D
 * through TextBlockProcessor.
 */
class RE_API TextBlock3D : public Drawable3D
{
public:
	using Properties = TextBlockProperties;

public:
	TextBlock3D(Scene& scene, std::shared_ptr<TextRenderer> textRenderer, Properties properties = Properties());

	~TextBlock3D() override;

	/**
	 * @copydoc Drawable3D::Initialize
	 */
	void Initialize() override;

	/**
	 * @copydoc Drawable3D::Update
	 */
	void Update(float deltaTime) override;

	/**
	 * @copydoc Drawable3D::Draw
	 */
	void Draw(const Camera& camera) override;

	/**
	 * @brief Sets the displayed text.
	 * @param text UTF-8 encoded text string.
	 */
	virtual void SetText(std::string text);
	/**
	 * @brief Sets the text color.
	 * @param color RGBA color.
	 */
	void SetTextColor(glm::vec4 color);
	/**
	 * @brief Sets the outline color.
	 * @param color RGBA color.
	 */
	void SetOutlineColor(glm::vec4 color);

protected:
	/**
	 * @brief Sets outline thickness for all render batches.
	 * @param thicknessPx Thickness in pixels.
	 */
	void SetOutlineThickness(float thicknessPx);
	/**
	 * @brief Calculates the model transformation for text rendering.
	 *
	 * Applies the world transformation and converts the
	 * text layout coordinate convention to 3D space.
	 *
	 * Derived classes may use camera information to implement
	 * camera-dependent orientation.
	 *
	 * @param camera Camera used to render the text block.
	 * @return Model transformation matrix.
	 */
	virtual glm::mat4 CalculateModelMatrix(const Camera& camera);

protected:
	const std::shared_ptr<TextRenderer> mTextRenderer;
	glm::vec4 mColor;
	std::unique_ptr<TextBlockProcessor> mProcessor;
};


} // namespace rendering_engine