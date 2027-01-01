// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.
#pragma once

#include "rendering_engine_export.hpp"
#include "text_block_types.hpp"
#include "material_types.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <glm/glm.hpp>

namespace rendering_engine
{
/*
penX, penY  - current cursor (baseline)
x = penX + bearingX
y = penY - bearingY
width, height - quad size
penX += advanceX
*/
class TextRenderer;
class FontResources;
struct GlyphIndex;

/**
 * @brief Identifies the prepared mesh and material
 * required to construct a text render batch.
 */
struct PreparedRenderBatch
{
    std::string meshName;
    std::string materialName;
};

/**
 * @brief Provides shared text processing functionality
 * for 2D and 3D text drawables.
 *
 * Responsible for font resource preparation, UTF-8 processing,
 * text shaping, glyph layout, mesh generation and preparation
 * of rendering resources.
 *
 * Separates text geometry construction from spatial
 * transformations and rendering of individual drawables.
 */
class RE_API TextBlockProcessor
{
public:
    using Properties = TextBlockProperties;

    /**
     * @struct Mesh
     * @brief CPU-side mesh data for glyph quads.
     */
    struct Mesh
    {
        std::vector<glm::vec2> positions2D;
        std::vector<glm::vec2> texCoords;
        std::vector<glm::vec4> colors;
        std::vector<std::uint32_t> indices;
    };

    using MeshMap = std::unordered_map<std::string, Mesh>;

    TextBlockProcessor(std::shared_ptr<TextRenderer> textRenderer, Properties properties = Properties());
	/**
	 * @brief Processes text and constructs CPU-side glyph meshes.
	 *
	 * Prepares required font resources and applies the configured
	 * text layout and shaping rules.
	 *
	 * @param text UTF-8 encoded text.
	 * @return Glyph meshes grouped by font atlas resources.
	 */
    MeshMap Process(std::string text);
	/**
	 * @brief Uploads prepared glyph meshes and prepares materials
	 * for the specified rendering domain.
	 *
	 * @param meshes CPU-side meshes produced by Process().
	 * @param materialDomain Target rendering domain.
	 * @return Prepared mesh and material identifiers.
	 */
    std::vector<PreparedRenderBatch> UploadMeshes(const MeshMap& meshes, MaterialDomain materialDomain);
	/// Returns the currently processed text.
    const std::string& GetText() const;
	/// Returns the dimensions calculated during text layout.
    glm::vec2 GetDimensions() const;
	/// Returns the configured effective outline thickness in pixels.
    float GetOutlineThickness() const;

protected:
    /**
 * @struct GlyphQuad
 * @brief Renderable quad representing a single glyph.
 */
    struct GlyphQuad
    {
        float x0;
        float y0;
        float x1;
        float y1;

        float u0;
        float v0;
        float u1;
        float v1;

        std::string fontAtlasMaterialName;
        std::int32_t advanceX;
    };
    /**
     * @struct ShapedGlyph
     * @brief Result of text shaping for a single glyph.
     *
     * Contains glyph index, pen offsets, and advance values.
     */
    struct ShapedGlyph
    {
        std::uint32_t glyphIndex;   // FT glyph index (font-specific)
        std::uint32_t cluster;
        float xAdvance;        // pen movement AFTER this glyph
        float yAdvance;
        float xOffset;         // offset FROM current pen position
        float yOffset;
    };

protected:
	/**
	 * @brief Decodes a UTF-8 string into Unicode code points.
	 * @param text UTF-8 encoded string.
	 * @return List of Unicode code points.
	 */
	std::vector<std::uint32_t> DecodeUtf8(const std::string& text);

	/**
	 * @brief Converts a Unicode code point to UTF-8.
	 * @param codePoint Unicode code point.
	 * @return UTF-8 encoded string.
	 */
	std::string CodepointToUtf8(std::uint32_t codePoint);

	/**
	 * @brief Shapes text and returns shaped glyphs.
	 * @param text UTF-8 encoded text.
	 * @return List of shaped glyphs.
	 */
	std::vector<ShapedGlyph> ShapeText(const std::string& text);

	/**
	 * @brief Constructs glyph geometry without shaping.
	 */
	TextBlockProcessor::MeshMap ConstructMesh();

	/**
	 * @brief Shapes text and constructs glyph geometry.
	 */
	TextBlockProcessor::MeshMap ShapeTextAndConstructMesh();
	/**
	 * @brief Creates a glyph quad at the current pen position.
	 * @param glyphIndex Glyph identifier.
	 * @param penX Horizontal pen position.
	 * @param penY Vertical pen position.
	 * @return Glyph quad.
	 */
	GlyphQuad MakeGlyphQuad(GlyphIndex glyphIndex, float penX, float penY);
	/**
	 * @brief Appends a glyph quad to a mesh.
	 * @param meshes Mesh container.
	 * @param glyphQuad Glyph quad data.
	 * @param horizontalShift Alignment offset.
	 */
	void PushQuad(std::unordered_map<std::string, Mesh>& meshes,
		GlyphQuad glyphQuad,
		float horizontalShift = 0.0f);

	/**
	 * @brief Prepares mesh slots based on glyph usage.
	 * @param glyphs Glyph collection.
	 * @return Map of mesh names to mesh data.
	 */
	template <typename T>
	std::unordered_map<std::string, TextBlockProcessor::Mesh> PrepareMeshSlots(const std::vector<T>& glyphs);
	/**
	 * @brief Splits a string by a separator.
	 * @param text Input string.
	 * @param separator Separator string.
	 * @return List of substrings.
	 */
	std::vector<std::string> SplitString(const std::string& text, std::string separator);

	std::string GetOrCreateFontMaterial(const std::string& originalMaterialName, MaterialDomain materialDomain);

private:
	static std::uint64_t sNumOfTextBlocks;
	std::string mTextBlockID;

protected:
	/*Stores material used in string and corresponding name of created mesh*/
	std::unordered_map<std::string, std::string> mMaterialMesh;
	// Original font atlas material name -> atlas texture name.
	std::unordered_map<std::string, std::string> mMaterialTexture;

	const std::shared_ptr<TextRenderer> mTextRenderer;
	std::shared_ptr<FontResources> mFontResources;

	const std::string mFontName;
	const unsigned int mFontSize;
	float mLineSpacingScale = 1.0f;
	std::string mText;
	float mMaxLineLength = 0.0f;
	const TextAlign mTextAlign;
	glm::vec2 mDimensions;

	const bool bIsTextShapeEnabled;

	const float mOutlineThicknessPx;
};



} // namespace rendering_engine