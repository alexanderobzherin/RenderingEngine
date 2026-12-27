#include "material_cache.hpp"
#include "i_renderer.hpp"
#include "material.hpp"
#include "i_material_render_resources.hpp"
#include "logger.hpp"
#include "utility.hpp"

#include <chrono>
#include <algorithm>
#include <filesystem>
#include <stdexcept>

namespace rendering_engine
{

MaterialCache::MaterialCache(IRenderer* renderer)
	:
	mRenderer(renderer)
{
	LOG_DEBUG("MaterialCache created.");
	mRenderer->RegisterObserver(this);
}

MaterialCache::~MaterialCache()
{
	LOG_DEBUG("MaterialCache destroyed.");
	mRenderer->UnregisterObserver(this);
}



void MaterialCache::CreateBuildInMaterials()
{
	LOG_INFO("Creating built-in materials...");
	auto start = std::chrono::steady_clock::now();
	// BasicTexture3D material
	MaterialSettings setBasicTexture3D;
	setBasicTexture3D.materialName = std::string{ "BasicTexture3D" };
	setBasicTexture3D.materialDomain = MaterialDomain::Surface3D;
	setBasicTexture3D.shadingModel = ShadingModel::Unlit;
	setBasicTexture3D.blendMode = BlendMode::Opaque;

	AddMaterial(setBasicTexture3D);
	Material* basicTexture3DMat = GetMaterial(setBasicTexture3D.materialName);
	if (basicTexture3DMat)
	{
		basicTexture3DMat->AddTexture("test_cube_color");
		//basicTexture3DMat->AddTexture("PNG_transparency_demonstration_1");
	}
	LOG_DEBUG("Creating material: BasicTexture3D");
	basicTexture3DMat->InitializeRenderResources();

	// FlatColorFiltering material
	MaterialSettings setFlatColorFiltering;
	setFlatColorFiltering.materialName = std::string{ "FlatColorFiltering" };
	setFlatColorFiltering.materialDomain = MaterialDomain::Surface3D;
	setFlatColorFiltering.shadingModel = ShadingModel::Unlit;
	setFlatColorFiltering.blendMode = BlendMode::Opaque;
	
	AddMaterial(setFlatColorFiltering);
	Material* flatColorFilteringMat = GetMaterial(setFlatColorFiltering.materialName);
	if (flatColorFilteringMat)
	{
		flatColorFilteringMat->AddTexture("D4FontTextureSegoeScript");
	}
	LOG_DEBUG("Creating material: FlatColorFiltering");
	flatColorFilteringMat->InitializeRenderResources();

	// Test sprite 2d
	MaterialSettings setTestSprite2d;
	setTestSprite2d.materialName = std::string{ "Quad2D" };
	setTestSprite2d.materialDomain = MaterialDomain::Sprite2D;
	setTestSprite2d.shadingModel = ShadingModel::Unlit;
	setTestSprite2d.blendMode = BlendMode::Translucent;
	setTestSprite2d.parameterLayout = Rectangle2DLayout;

	AddMaterial(setTestSprite2d);
	Material* testSprite2dMat = GetMaterial(setTestSprite2d.materialName);
	if (testSprite2dMat)
	{
		testSprite2dMat->AddTexture("PNG_transparency_demonstration_1");
	}
	LOG_DEBUG("Creating material: Quad2D");
	testSprite2dMat->InitializeRenderResources();

	MaterialSettings rectangle2D;
	rectangle2D.materialName = std::string{ "Rectangle2D" };
	rectangle2D.materialDomain = MaterialDomain::Sprite2D;
	rectangle2D.shadingModel = ShadingModel::Unlit;
	rectangle2D.blendMode = BlendMode::Translucent;
	rectangle2D.parameterLayout = Rectangle2DLayout;

	AddMaterial(rectangle2D);
	Material* rectangle2DMat = GetMaterial(rectangle2D.materialName);
	rectangle2DMat->SetVec4("Color", glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
	LOG_DEBUG("Creating material: Rectangle2D");
	rectangle2DMat->InitializeRenderResources();

	// Circle2D material
	MaterialSettings circle2D;
	circle2D.materialName = "Circle2D";
	circle2D.materialDomain = MaterialDomain::Sprite2D;
	circle2D.shadingModel = ShadingModel::Unlit;
	circle2D.blendMode = BlendMode::Translucent;
	circle2D.parameterLayout = Circle2DLayout;

	AddMaterial(circle2D);
	Material* circle2DMat = GetMaterial(circle2D.materialName);
	if (circle2DMat)
	{
		circle2DMat->SetVec4("Color", glm::vec4(1.0f));
		circle2DMat->SetVec4("OutlineColor", glm::vec4(1.0f));
		circle2DMat->SetFloat("OutlineThickness", 0.0f);
		LOG_DEBUG("Creating material: Circle2D");
		circle2DMat->InitializeRenderResources();
	}

	// FlatColor3D material
	MaterialSettings setFlatColor3D;
	setFlatColor3D.materialName = "FlatColor3D";
	setFlatColor3D.materialDomain = MaterialDomain::Surface3D;
	setFlatColor3D.shadingModel = ShadingModel::Unlit;
	setFlatColor3D.blendMode = BlendMode::Opaque;
	setFlatColor3D.parameterLayout = FlatColor3DLayout;

	AddMaterial(setFlatColor3D);

	Material* flatColor3DMat = GetMaterial(setFlatColor3D.materialName);

	if (flatColor3DMat)
	{
		flatColor3DMat->SetVec4("Color", glm::vec4(1.0f));

		LOG_DEBUG("Creating material: FlatColor3D");

		flatColor3DMat->InitializeRenderResources();
	}

	auto end = std::chrono::steady_clock::now();
	float totalMs =	std::chrono::duration<float, std::milli>(end - start).count();

	LOG_INFO("Built-in materials created in " +
		std::to_string(totalMs) + " ms.");
}

void MaterialCache::BuildMaterials()
{
	LOG_INFO("Building application materials...");

	const auto start = std::chrono::steady_clock::now();

	std::vector<std::string> materialFiles;

	if (Utility::IsPackageProvided())
	{
		for (const auto& entry : Utility::GetPackEntries())
		{
			const std::filesystem::path entryPath(entry.first);

			if (entryPath.parent_path() == "Materials" &&
				entryPath.extension() == ".json")
			{
				materialFiles.push_back(entry.first);
			}
		}
	}
	else
	{
		const auto materialsPath = Utility::GetMaterialsFolderPath();

		if (std::filesystem::exists(materialsPath))
		{
			for (const auto& entry : std::filesystem::directory_iterator(materialsPath))
			{
				if (entry.is_regular_file() &&
					entry.path().extension() == ".json")
				{
					materialFiles.push_back(entry.path().string());
				}
			}
		}
	}

	std::sort(materialFiles.begin(), materialFiles.end());

	for (const auto& filename : materialFiles)
	{
		MaterialSettings settings = Utility::ReadMaterialSettings(filename);
		const std::string materialName = settings.materialName;
		if (GetMaterial(materialName))
		{
			LOG_WARNING("Material already registered: " + materialName);
			continue;
		}

		AddMaterial(settings);

		Material* material = GetMaterial(materialName);

		if (!material)
		{
			throw std::runtime_error("Failed to register material: " + materialName);
		}

		LOG_DEBUG("Creating material: " + materialName);

		material->InitializeRenderResources();
	}

	const auto end = std::chrono::steady_clock::now();

	const float totalMs = std::chrono::duration<float, std::milli>(end - start).count();

	LOG_INFO(
		"Application materials created: " +
		std::to_string(materialFiles.size()) +
		", in " + std::to_string(totalMs) + " ms.");
}

void MaterialCache::AddMaterial(MaterialSettings matSettings)
{
	if (matSettings.materialName.empty())
	{
		LOG_ERROR("Attempted to add material with empty name.");
        return;
	}

    auto it = mMaterials.find(matSettings.materialName);
    if (it != mMaterials.end() && it->second)
    {
		LOG_WARNING("Replacing existing material: " + matSettings.materialName);
        it->second->ReleaseRenderResources();
    }

    mMaterials[matSettings.materialName] =
        std::make_shared<Material>(mRenderer, matSettings);
	LOG_DEBUG("Material added: " + matSettings.materialName);
}

Material* MaterialCache::GetMaterial(std::string materialName)
{
	if (auto search = mMaterials.find(materialName); search == mMaterials.end())
	{
		return nullptr;
	}

	return mMaterials.at(materialName).get();
}

void MaterialCache::RemoveMaterial(std::string materialName)
{
	if (auto it = mMaterials.find(materialName); it != mMaterials.end())
	{
		LOG_INFO("Removing material: " + materialName);
		it->second->ReleaseRenderResources();
		mMaterials.erase(it);
	}
}

void MaterialCache::ReleaseAll()
{
	LOG_INFO("Releasing all materials.");
	OnRenderResourcesRelease();
}

void MaterialCache::OnRenderResourcesRelease()
{
	for (auto& material : mMaterials)
	{
		material.second->ReleaseRenderResources();
	}
}

void MaterialCache::OnRenderResourcesRebuild()
{
	for (auto& material : mMaterials)
	{
		material.second->InitializeRenderResources();
	}
}

}