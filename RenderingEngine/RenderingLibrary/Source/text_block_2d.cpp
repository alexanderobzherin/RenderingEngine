#include "text_block_2d.hpp"
#include "camera_2d.hpp"
#include "text_renderer.hpp"
#include "scene.hpp"
#include "drawable_component.hpp"

#include "i_renderer.hpp"
#include "i_render_resources.hpp"
#include "text_block_processor.hpp"

namespace rendering_engine
{
TextBlock2D::TextBlock2D(Scene& scene, std::shared_ptr<TextRenderer> textRenderer, Properties properties)
    :
    Drawable2D(textRenderer->GetRenderResourceContext(), scene),
    mTextRenderer(textRenderer),
    mColor(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f)),
    mProcessor(std::make_unique<TextBlockProcessor>(textRenderer, properties))
{
}

TextBlock2D::~TextBlock2D()
{
}

void TextBlock2D::Initialize()
{
    Drawable2D::Initialize();
}

void TextBlock2D::Update(float deltaTime)
{
    Drawable2D::Update(deltaTime);
}

void TextBlock2D::Draw(const Camera2D& camera)
{
    Transformations2D transformations;
    transformations.model = GetTransform().GetWorldMatrix();
    transformations.view = camera.GetWorldView();
    transformations.proj = camera.GetProjectionMatrix();

    for (auto& renderBatch : mRenderBatches)
    {
        renderBatch.renderResources->SubmitResources(transformations, renderBatch.materialParameters);
    }
}

void TextBlock2D::SetText(std::string text)
{
    if (mProcessor->GetText() == text)
    {
        //Text has not changes, no new ensure/mesh-construction needed.
        return;
    }

    const auto meshes = mProcessor->Process(std::move(text));

    Shutdown();

    const auto renderBatches = mProcessor->UploadMeshes(meshes, MaterialDomain::Sprite2D);

    for (const auto& batch : renderBatches)
    {
        AddRenderBatch(batch.meshName, batch.materialName);
    }

    Initialize();
    SetOutlineThickness(mProcessor->GetOutlineThickness());
}

void TextBlock2D::SetTextColor(glm::vec4 color)
{
    for (auto& renderBatch : mRenderBatches)
    {
        renderBatch.materialParameters.SetMaterialVec4("FontColor", color);
    }
}

void TextBlock2D::SetOutlineColor(glm::vec4 color)
{
    for (auto& renderBatch : mRenderBatches)
    {
        renderBatch.materialParameters.SetMaterialVec4("OutlineColor", color);
    }
}

glm::vec2 TextBlock2D::GetDimensions() const
{
    return mProcessor->GetDimensions();
}

void TextBlock2D::SetOutlineThickness(float thicknessPx)
{
    for (auto& renderBatch : mRenderBatches)
    {
        renderBatch.materialParameters.SetMaterialFloat("OutlineThicknessPx", thicknessPx);
    }
}

bool TextBlock2D::IsTextShapingRequired(std::uint32_t codePoint) const
{
    auto scriptsRequiredShaping = mTextRenderer->GetScriptsRequiredShaping();
    for (const auto& script : scriptsRequiredShaping)
    {
        auto range = mTextRenderer->GetScriptRange(script);
        if (codePoint >= range.first && codePoint <= range.second)
        {
            return true;
        }
    }

    return false;
}

} // namespace rendering_engine
