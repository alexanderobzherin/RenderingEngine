// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.
#pragma once

#include <string>

namespace rendering_engine
{
static const std::string kDefaultFontName{ "RobotoMono-Regular" };
/**
 * @enum TextAlign
 * @brief Horizontal alignment mode for text layout.
 */
enum class TextAlign
{
	Left = 0,
	Center,
	Right
};

/**
 * @struct TextBlockProperties
 * @brief Common configuration parameters for text drawables.
 *
 * Defines font selection, glyph size, horizontal alignment,
 * text shaping, outline thickness and line spacing.
 *
 * Used by TextBlock2D, TextBlock3D and TextBlockBillboard.
 */
struct TextBlockProperties
{
	/// Font family name.
	std::string fontName;
	/// Font size in pixels.
	unsigned int fontSize = 10U;
	/// Horizontal text alignment.
	TextAlign textAlign = TextAlign::Left;
	/// Maximum line length for layout; zero disables wrapping.
	float maxLineLength = 0.0f;
	/// Enables text shaping during layout.
	bool textShapeEnabled = false;
	/// Outline thickness in pixels.
	float outlineThicknessPx = 0.0f;
	/// Line height multiplier.
	float lineSpacingScale = 1.0f;

	TextBlockProperties()
		: fontName(kDefaultFontName)
	{}
};
} // namespace rendering_engine
