#include "quad_2d.hpp"
#include "camera_2d.hpp"
#include "i_render_resources.hpp"
#include "scene_component_2d.hpp"
#include "scene.hpp"

namespace rendering_engine
{

Quad2D::Quad2D(std::string materialName, RenderResourceContext renderContext, Scene& scene)
	:
	Drawable2D(renderContext, scene),
	mMaterialName(materialName)
{}

void Quad2D::Initialize()
{
	const std::string meshName = "Quad2D";

	AddRenderBatch(meshName, mMaterialName);

	Drawable2D::Initialize();
}

void Quad2D::Update(float deltaTime)
{
	Drawable2D::Update(deltaTime);
}

void Quad2D::Draw(const Camera2D& camera)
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

void Quad2D::SetMaterialParameter(const std::string& name, float value)
{
	for (auto& renderBatch : mRenderBatches)
	{
		renderBatch.materialParameters.SetMaterialFloat(name, value);
	}
}

void Quad2D::SetMaterialParameter(const std::string& name, const glm::vec2& value)
{
	for (auto& renderBatch : mRenderBatches)
	{
		renderBatch.materialParameters.SetMaterialVec2(name, value);
	}
}

void Quad2D::SetMaterialParameter(const std::string& name, const glm::vec3& value)
{
	for (auto& renderBatch : mRenderBatches)
	{
		renderBatch.materialParameters.SetMaterialVec3(name, value);
	}
}

void Quad2D::SetMaterialParameter(const std::string& name, const glm::vec4& value)
{
	for (auto& renderBatch : mRenderBatches)
	{
		renderBatch.materialParameters.SetMaterialVec4(name, value);
	}
}

} // namespace rendering_engine
