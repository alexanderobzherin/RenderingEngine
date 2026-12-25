#include "text_block_3d.hpp"
#include "camera.hpp"
#include "text_renderer.hpp"
#include "text_block_processor.hpp"

#include <glm/gtc/matrix_transform.hpp>

namespace rendering_engine
{

TextBlock3D::TextBlock3D(Scene& scene, std::shared_ptr<TextRenderer> textRenderer, Properties properties)
	:
    Drawable3D(textRenderer->GetRenderResourceContext(), scene),
    mTextRenderer(textRenderer),
    mColor(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f)),
    mProcessor(std::make_unique<TextBlockProcessor>(textRenderer, properties))
{
}

TextBlock3D::~TextBlock3D()
{
}

void TextBlock3D::Initialize()
{
    Drawable3D::Initialize();
}

void TextBlock3D::Update(float deltaTime)
{
    Drawable3D::Update(deltaTime);
}

void TextBlock3D::Draw(const Camera& camera)
{
    static const glm::mat4 textOrientation = glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, -1.0f, 1.0f));

    Transformations3D transformations;

    transformations.model = CalculateModelMatrix(camera);
    transformations.view = camera.ViewMatrix();
    transformations.proj = camera.ProjectionMatrix();

    for (auto& renderBatch : mRenderBatches)
    {
        renderBatch.renderResources->SubmitResources(transformations, renderBatch.materialParameters);
    }
}

void TextBlock3D::SetText(std::string text)
{
    if (mProcessor->GetText() == text)
    {
        //Text has not changes, no new ensure/mesh-construction needed.
        return;
    }

    const auto meshes = mProcessor->Process(std::move(text));

    Shutdown();

    const auto renderBatches = mProcessor->UploadMeshes(meshes, MaterialDomain::Surface3D);

    for (const auto& batch : renderBatches)
    {
        AddRenderBatch(batch.meshName, batch.materialName);
    }

    Initialize();
    SetOutlineThickness(mProcessor->GetOutlineThickness());
}

void TextBlock3D::SetTextColor(glm::vec4 color)
{
    for (auto& renderBatch : mRenderBatches)
    {
        renderBatch.materialParameters.SetMaterialVec4("FontColor", color);
    }
}

void TextBlock3D::SetOutlineColor(glm::vec4 color)
{
    for (auto& renderBatch : mRenderBatches)
    {
        renderBatch.materialParameters.SetMaterialVec4("OutlineColor", color);
    }
}

void TextBlock3D::SetOutlineThickness(float thicknessPx)
{
    for (auto& renderBatch : mRenderBatches)
    {
        renderBatch.materialParameters.SetMaterialFloat("OutlineThicknessPx", thicknessPx);
    }
}

glm::mat4 TextBlock3D::CalculateModelMatrix(const Camera& camera)
{
    static const glm::mat4 textOrientation = glm::scale(
            glm::mat4(1.0f),
            glm::vec3(1.0f, -1.0f, 1.0f));

    return mSceneComponent.GetWorldMatrix() * textOrientation;
}

} // namespace rendering_engine
