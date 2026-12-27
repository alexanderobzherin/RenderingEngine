#include "circle_2d.hpp"
#include "camera_2d.hpp"
#include "scene.hpp"
#include "physical_geometry_factory_2d.hpp"
#include "i_render_resources.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace rendering_engine
{

Circle2D::Circle2D(RenderResourceContext renderContext, Scene& scene, Properties properties)
    :
    Drawable2D(renderContext, scene),
    mProperties(properties)
{
    if (!std::isfinite(mProperties.radius) || mProperties.radius <= 0.0f)
    {
        throw std::invalid_argument("Circle2D radius must be finite and positive.");
    }
}

void Circle2D::Initialize()
{
    const std::string meshName = "Quad2D";
    const std::string materialName = "Circle2D";

    AddRenderBatch(meshName, materialName);

    Drawable2D::Initialize();

    SetColor(mProperties.color);
    SetOutlineColor(mProperties.outlineColor);
    SetOutlineThickness(mProperties.outlineThickness);
    InitializePhysicalGeometry();
}

void Circle2D::Update(float deltaTime)
{
    Drawable2D::Update(deltaTime);
}

void Circle2D::Draw(const Camera2D& camera)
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

void Circle2D::SetColor(glm::vec4 color)
{
    mProperties.color = color;

    for (auto& renderBatch : mRenderBatches)
    {
        renderBatch.materialParameters.SetMaterialVec4("Color", color);
    }
}

void Circle2D::SetOutlineColor(glm::vec4 color)
{
    mProperties.outlineColor = color;

    for (auto& renderBatch : mRenderBatches)
    {
        renderBatch.materialParameters.SetMaterialVec4("OutlineColor", color);
    }
}

void Circle2D::SetOutlineThickness(float thickness)
{
    if (!std::isfinite(thickness))
    {
        return;
    }

    mProperties.outlineThickness = std::clamp(thickness, 0.0f, mProperties.radius);
    const float normalizedThickness = mProperties.outlineThickness / mProperties.radius;

    for (auto& renderBatch : mRenderBatches)
    {
        renderBatch.materialParameters.SetMaterialFloat("OutlineThickness", normalizedThickness);
    }
}

float Circle2D::GetRadius() const
{
    return mProperties.radius;
}

void Circle2D::InitializePhysicalGeometry()
{
    // The underlying quad has unit dimensions.
    // Scale it to the circle diameter.
    const float diameter = mProperties.radius * 2.0f;

    SetScale(glm::vec2(diameter));

    auto geometry = PhysicalGeometryFactory2D::Create(
        GetTransform(),
        mProperties.physical,
        glm::vec2(1.0f));

    SetPhysicalGeometry(std::move(geometry));
}

} // namespace rendering_engine