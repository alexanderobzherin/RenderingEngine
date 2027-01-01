// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.
#pragma once

#include "drawable_2d.hpp"
#include "rendering_engine_export.hpp"
#include "vertex_declarations.hpp"
#include "text_block_types.hpp"

#include <cstdint>
#include <string>
#include <memory>
#include <vector>
#include <iostream>
#include <unordered_map>
#include <glm/glm.hpp>

namespace rendering_engine
{

class Scene;
class TextRenderer;
class FontResources; 
class TextBlockProcessor;


/**
 * @class TextBlock2D
 * @brief 2D drawable representing a block of rendered text.
 *
 * Converts UTF-8 text into glyph quads, performs layout and alignment,
 * and submits render batches using font atlas materials.
 *
 * A TextBlock2D instance is bound to a single font and font size.
 */
class RE_API TextBlock2D : public Drawable2D 
{
public:
	using Properties = TextBlockProperties;

public:
	/**
	 * @brief Constructs a 2D text block.
	 * @param textRenderer Owning text renderer.
	 * @param properties Text block configuration.
	 */
	TextBlock2D(Scene& scene, std::shared_ptr<TextRenderer> textRenderer, Properties properties = Properties());

	~TextBlock2D() override;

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
	/**
	 * @brief Returns text block dimensions.
	 * @return Width and height in pixels.
	 */
	glm::vec2 GetDimensions() const;

protected:
	/**
	 * @brief Sets outline thickness for all render batches.
	 * @param thicknessPx Thickness in pixels.
	 */
	void SetOutlineThickness(float thicknessPx);
	/**
	 * @brief Checks whether shaping is required for a code point.
	 * @param codePoint Unicode code point.
	 * @return True if shaping is required.
	 */

	bool IsTextShapingRequired(std::uint32_t codePoint) const;

protected:
	const std::shared_ptr<TextRenderer> mTextRenderer;
	glm::vec4 mColor;
	std::unique_ptr<TextBlockProcessor> mProcessor;
};
}
