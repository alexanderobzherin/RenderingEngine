#include "utility.hpp"
#include <nlohmann/json.hpp>
#include <limits>
#include <stdexcept>
#include <unordered_set>

namespace rendering_engine
{
using namespace std::filesystem;

path const Utility::sDefaultShadersBinaryRelativePath = {"/Content/Shaders/"};
path const Utility::sContentRelativePathFolder = path{} / "Content";
path const Utility::sTextureRelativePathFolder = sContentRelativePathFolder / "Textures";
path const Utility::sModelsRelativePathFolder = sContentRelativePathFolder / "Models";
path const Utility::sFontsRelativePathFolder = sContentRelativePathFolder / "Fonts";
path const Utility::sShadersRelativePathFolder = sContentRelativePathFolder / "Shaders";
path const Utility:: sAppConfigFilePath = path{} / "Config" / "app_config.json";
path const Utility::sLogFolderPath = path{} / "Logs";
path const Utility::sMaterialsRelativePathFolder = sContentRelativePathFolder / "Materials";

path Utility::sShadersBinaryPath;
path Utility::sApplicationPath;
path Utility::sBuildPath;

static PackEntries sPackEntries;
static bool sPackEntriesLoaded = false;
path const Utility::sContentPackageFilePath = path{} / "Content" / "Pack.bin";
path const Utility::sContentPackEntriesFilePath = path{} / "Content" / "Pack.json";

void Utility::InitializePaths(int argc, char* argv[])
{
	static_cast<void>(argc);

	sApplicationPath = std::filesystem::path(argv[0]);

	sBuildPath = FindPath( "Build" );
	sShadersBinaryPath = sBuildPath += sDefaultShadersBinaryRelativePath;
}

AppConfig Utility::ReadConfigFile()
{
	AppConfig cfg;

	std::ifstream f(GetConfigFilePath().string());
	if (!f.is_open())
	{
		return cfg;
	}

	try
	{
		nlohmann::json appConfigData = nlohmann::json::parse(f);

		if (appConfigData.contains("appName"))
			cfg.appName = appConfigData["appName"].get<std::string>();

		if (appConfigData.contains("isFullScreen"))
			cfg.isFullScreen = appConfigData["isFullScreen"].get<bool>();

		if (appConfigData.contains("screenWidth"))
			cfg.screenWidth = appConfigData["screenWidth"].get<float>();

		if (appConfigData.contains("screenHeight"))
			cfg.screenHeight = appConfigData["screenHeight"].get<float>();

		if (appConfigData.contains("text"))
		{
			const auto& textNode = appConfigData["text"];

			if (textNode.contains("scripts") && textNode["scripts"].is_array())
			{
				for (const auto& script : textNode["scripts"])
				{
					if (script.is_string())
					{
						auto found = std::find(cfg.textScripts.begin(), cfg.textScripts.end(), script);
						if(found == cfg.textScripts.end())
						{
							cfg.textScripts.push_back(script.get<std::string>());
						}
					}
				}
			}

			if (textNode.contains("fontSizePreload") && textNode["fontSizePreload"].is_array())
			{
				for (const auto& fontSize : textNode["fontSizePreload"])
				{
					auto found = std::find(cfg.fontSizePreload.begin(), cfg.fontSizePreload.end(), fontSize);
					if (found == cfg.fontSizePreload.end())
					{
						cfg.fontSizePreload.push_back(fontSize.get<unsigned int>());
					}
				}
			}
		}

		if (appConfigData.contains("logLevel"))
			cfg.logLevel = appConfigData["logLevel"].get<std::string>();

		if (appConfigData.contains("useSmoothedFPS"))
			cfg.useSmoothedFPS = appConfigData["useSmoothedFPS"].get<bool>();

		if (appConfigData.contains("targetFPS"))
			cfg.targetFPS = appConfigData["targetFPS"].get<float>();

		if (appConfigData.contains("showStatsOverlay"))
			cfg.showStatsOverlay = appConfigData["showStatsOverlay"].get<bool>();

		if (appConfigData.contains("showOrientationGizmo"))
			cfg.showOrientationGizmo = appConfigData["showOrientationGizmo"].get<bool>();
		
	}
	catch (const std::exception&)
	{
		return cfg;
	}

	return cfg;
}

MaterialSettings Utility::ReadMaterialSettings(const std::string& filename)
{
	try
	{
		nlohmann::json materialData;

		if (IsPackageProvided())
		{
			const auto data = ReadPackedFile(filename);

			if (data.empty())
			{
				throw std::runtime_error("Failed to read packed material file.");
			}

			materialData = nlohmann::json::parse(data);
		}
		else
		{
			std::ifstream file(filename);

			if (!file.is_open())
			{
				throw std::runtime_error("Failed to open material file.");
			}

			materialData = nlohmann::json::parse(file);
		}

		MaterialSettings settings;

		settings.materialName = materialData.at("materialName").get<std::string>();
		settings.parentMaterialName = materialData.value("parentMaterialName", std::string{});

		if (settings.materialName.empty())
		{
			throw std::runtime_error("Material name cannot be empty.");
		}

		// Material domain
		const auto domain = materialData.at("materialDomain").get<std::string>();

		if (domain == "Surface3D")
		{
			settings.materialDomain = MaterialDomain::Surface3D;
		}
		else if (domain == "Sprite2D")
			settings.materialDomain = MaterialDomain::Sprite2D;
		else
			throw std::runtime_error(
				"Unknown material domain: " + domain);


		// Vertex layout
		const auto vertexLayout = materialData.value("vertexLayout", std::string("Default"));

		if (vertexLayout == "Default")
		{
			settings.vertexLayout = VertexLayout::Default;
		}
		else if (vertexLayout == "Position2DColorTexture")
		{
			settings.vertexLayout = VertexLayout::Position2DColorTexture;
		}
		else if (vertexLayout == "Position3DColorTexture")
		{
			settings.vertexLayout = VertexLayout::Position3DColorTexture;
		}
		else if (
			vertexLayout == "Position3DColorTextureNormalTangent")
		{
			settings.vertexLayout = VertexLayout::Position3DColorTextureNormalTangent;
		}
		else
		{
			throw std::runtime_error("Unknown vertex layout: " + vertexLayout);
		}

		// Cull mode
		const auto cullMode = materialData.value("cullMode", std::string("Default"));

		if (cullMode == "Default")
		{
			settings.cullMode = CullMode::Default;
		}
		else if (cullMode == "Disabled")
		{
			settings.cullMode = CullMode::Disabled;
		}
		else if (cullMode == "Front")
		{
			settings.cullMode = CullMode::Front;
		}
		else if (cullMode == "Back")
		{
			settings.cullMode = CullMode::Back;
		}
		else
		{
			throw std::runtime_error("Unknown culling mode: " + cullMode);
		}

		// Shading model
		const auto shadingModel = materialData.at("shadingModel").get<std::string>();

		if (shadingModel == "Lit")
			settings.shadingModel = ShadingModel::Lit;
		else if (shadingModel == "Unlit")
			settings.shadingModel = ShadingModel::Unlit;
		else
			throw std::runtime_error(
				"Unknown shading model: " + shadingModel);

		// Blend mode
		const auto blendMode = materialData.at("blendMode").get<std::string>();

		if (blendMode == "Opaque")
			settings.blendMode = BlendMode::Opaque;
		else if (blendMode == "Translucent")
			settings.blendMode = BlendMode::Translucent;
		else
			throw std::runtime_error("Unknown blend mode: " + blendMode);

		// Material parameters
		if (!materialData.contains("parameters"))
			return settings;

		const auto& parameters = materialData.at("parameters");

		if (!parameters.is_array())
		{
			throw std::runtime_error("Material parameters must be an array.");
		}

		std::size_t offset = 0;
		std::unordered_set<std::string> parameterNames;

		using ParameterType = MaterialParameterLayoutEntry::Type;

		for (const auto& parameter : parameters)
		{
			MaterialParameterLayoutEntry entry{};

			entry.name = parameter.at("name").get<std::string>();
			const auto type = parameter.at("type").get<std::string>();

			if (entry.name.empty() || !parameterNames.insert(entry.name).second)
			{
				throw std::runtime_error("Empty or duplicate parameter name: " + entry.name);
			}

			std::size_t alignment = 0;

			if (type == "Float")
			{
				entry.type = ParameterType::Float;
				entry.size = 4;
				alignment = 4;
			}
			else if (type == "Vec2")
			{
				entry.type = ParameterType::Vec2;
				entry.size = 8;
				alignment = 8;
			}
			else if (type == "Vec3")
			{
				entry.type = ParameterType::Vec3;
				entry.size = 12;
				alignment = 16;
			}
			else if (type == "Vec4")
			{
				entry.type = ParameterType::Vec4;
				entry.size = 16;
				alignment = 16;
			}
			else
			{
				throw std::runtime_error(
					"Unknown material parameter type: " + type);
			}

			offset = ((offset + alignment - 1) / alignment) * alignment;

			entry.offset = offset;

			offset += entry.size;

			settings.parameterLayout.push_back(entry);
		}

		return settings;
	}
	catch (const std::exception& exception)
	{
		throw std::runtime_error(
			"Failed to read material settings from '" +
			filename + "': " + exception.what());
	}
}

std::vector<char> Utility::ReadShaderBinaryFile( std::string const & filename )
{
    std::ifstream file(filename, std::ios::ate | std::ios::binary);

    if (!file.is_open()) 
    {
        throw std::runtime_error("failed to open shader binary file!");
    }

	const auto fileSize = file.tellg();
	if (fileSize < 0)
	{
		throw std::runtime_error("failed to determine shader binary file size!");
	}

	std::vector<char> buffer(static_cast<size_t>(fileSize));

	file.seekg(0);
	file.read(buffer.data(), static_cast<std::streamsize>(fileSize));

    file.close();

    return buffer;
}

std::vector<std::string> Utility::GetListOfFilesInDirectory( std::string directory )
{
    std::vector<std::string> shaderFileNames;

	try
	{
		//check if parameter string is directory
		if( std::filesystem::exists( std::filesystem::path( directory ) ) && std::filesystem::is_directory(std::filesystem::path( directory ) ) )
		{
			std::filesystem::path pathToDirectory = std::filesystem::path( directory );

			if(std::filesystem::is_directory( pathToDirectory ) )
			{
				for(const std::filesystem::directory_entry& x : std::filesystem::directory_iterator( pathToDirectory ) )
				{
					size_t dot = x.path().string().find_last_of( "." );

					if( std::string{ "spv" } == x.path().string().substr( dot + 1 ) )
					{
						std::cout << "Shader binary file: " << x.path().string() << "\n";
						shaderFileNames.push_back( x.path().string() );
					}
				}
			}
		}
	}
	catch( const std::filesystem::filesystem_error& ex )
	{
		std::cout << ex.what() << '\n';
	}

	return shaderFileNames;
}

std::filesystem::path Utility::GetApplicationPath()
{
	return sApplicationPath;
}

std::filesystem::path Utility::GetBuildPath()
{
	return sBuildPath;
}

std::filesystem::path Utility::GetShadersBinaryPath()
{
	return sShadersBinaryPath;
}


std::filesystem::path Utility::FindPath(std::string fileOrFolderName, std::string searchingFrom)
{
	std::filesystem::path result;
	for(const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(searchingFrom) )
	{
		if( entry.path().filename().string() == fileOrFolderName )
		{
			result = entry.path();
			break;
		}
	}
	return result;
}

std::vector<std::string> Utility::GetListOfFileNamesInDirectory(const char* directory, std::string extToSearch)
{
	std::vector<std::string> imageFileNames;

	try
	{
		//check if parameter string is directory
		if(std::filesystem::exists(std::filesystem::path(directory)) && std::filesystem::is_directory(std::filesystem::path(directory)) )
		{
			std::filesystem::path pathToDirectory = std::filesystem::path(directory);

			if(std::filesystem::is_directory(pathToDirectory) )
			{
				for(const std::filesystem::directory_entry& x : std::filesystem::directory_iterator(pathToDirectory) )
				{
					size_t dot = x.path().string().find_last_of(".");

					if( extToSearch == x.path().string().substr(dot + 1) )
					{
						imageFileNames.push_back(x.path().string());
					}
				}
			}
		}
	}
	catch( const std::filesystem::filesystem_error& ex )
	{
		std::cout << ex.what() << '\n';
	}

	return imageFileNames;
}

std::filesystem::path Utility::ResolveProjectRoot()
{
	auto exeDir = std::filesystem::canonical(std::filesystem::path(std::filesystem::current_path())); // default
	if (exeDir.filename() == "Debug" || exeDir.filename() == "Release")
		exeDir = exeDir.parent_path(); // step out of Debug/Release
	if (exeDir.filename() == "Binaries")
		exeDir = exeDir.parent_path(); // step out of Binaries
	return exeDir;
}

std::filesystem::path Utility::GetContentFolderPath()
{
	return ResolveProjectRoot() / sContentRelativePathFolder;
}

std::filesystem::path Utility::GetTextureFolderPath()
{
	return ResolveProjectRoot() / sTextureRelativePathFolder;
}

std::filesystem::path Utility::GetModelsFolderPath()
{
	return ResolveProjectRoot() / sModelsRelativePathFolder;
}

std::filesystem::path Utility::GetFontsFolderPath()
{
	return ResolveProjectRoot() / sFontsRelativePathFolder;
}

std::filesystem::path Utility::GetMaterialsFolderPath()
{
	return ResolveProjectRoot() / sMaterialsRelativePathFolder;
}

std::filesystem::path Utility::GetShadersFolderPath()
{
	return ResolveProjectRoot() / sShadersRelativePathFolder;
}

std::filesystem::path Utility::GetConfigFilePath()
{
	return ResolveProjectRoot() / sAppConfigFilePath;
}

std::filesystem::path Utility::GetLogsFolderPath()
{
	return ResolveProjectRoot() / sLogFolderPath;
}

bool Utility::IsPackageProvided()
{
	const auto root = ResolveProjectRoot();
	return std::filesystem::exists(root / sContentPackageFilePath) &&
		std::filesystem::exists(root / sContentPackEntriesFilePath);
}

const PackEntries& Utility::GetPackEntries()
{
	if (sPackEntriesLoaded)
		return sPackEntries;

	sPackEntries.clear();

	// Path to Pack.json
	const std::filesystem::path jsonPath = ResolveProjectRoot() / sContentPackEntriesFilePath;

	if (!std::filesystem::exists(jsonPath))
	{
		sPackEntriesLoaded = true;
		return sPackEntries; // empty
	}

	// Load JSON
	std::ifstream f(jsonPath.string());
	if (!f.is_open())
	{
		std::cerr << "[ERROR] Failed to open Pack.json\n";
		sPackEntriesLoaded = true;
		return sPackEntries;
	}

	nlohmann::json j;
	f >> j;

	// Parse entries
	for (auto it = j.begin(); it != j.end(); ++it)
	{
		PackEntry entry;
		entry.offset = it.value().value("offset", std::size_t{ 0 });
		entry.size = it.value().value("size", std::size_t{ 0 });
		sPackEntries[it.key()] = entry;
	}

	sPackEntriesLoaded = true;
	return sPackEntries;
}

std::vector<uint8_t> Utility::ReadPackedFile(const std::string& entryPath)
{
	std::vector<std::uint8_t> data;

	if (!IsPackageProvided())
		return data;

	const path binPath = ResolveProjectRoot() / sContentPackageFilePath;
	const path jsonPath = ResolveProjectRoot() / sContentPackEntriesFilePath;

	if (!std::filesystem::exists(binPath) ||
		!std::filesystem::exists(jsonPath))
	{
		std::cerr << "[Utility::ReadPackedFile] Missing Pack.bin or Pack.json\n";
		return data;
	}

	GetPackEntries();
	// Check if this entry exists in Pack.json
	auto it = sPackEntries.find(entryPath);
	if (it == sPackEntries.end())
	{
		std::cerr << "[Utility::ReadPackedFile] No such packed entry: "
			<< entryPath << std::endl;
		return data; // empty
	}

	const PackEntry& entry = it->second;

	std::ifstream bin(binPath.string(), std::ios::binary);
	if (!bin)
	{
		std::cerr << "[Utility::ReadPackedFile] Failed to open Pack.bin: "
			<< binPath.string() << std::endl;
		return data;
	}

	// Read the memory region [offset, offset + size)

	data.resize(entry.size);

	if (entry.offset > static_cast<std::size_t>(std::numeric_limits<std::streamoff>::max()))
	{
		std::cerr << "[Utility::ReadPackedFile] Entry offset exceeds supported file range: "
			<< entryPath << std::endl;
		return {};
	}

	bin.seekg(static_cast<std::streamoff>(entry.offset), std::ios::beg);

	if (!bin.good())
	{
		std::cerr << "[Utility::ReadPackedFile] Seek error for entry: "
			<< entryPath << std::endl;
		return {};
	}

	if (entry.size >
		static_cast<std::size_t>(std::numeric_limits<std::streamsize>::max()))
	{
		std::cerr << "[Utility::ReadPackedFile] Entry size exceeds supported read range: "
			<< entryPath << std::endl;
		return {};
	}

	bin.read(
		reinterpret_cast<char*>(data.data()),
		static_cast<std::streamsize>(entry.size));

	if (!bin.good())
	{
		std::cerr << "[Utility::ReadPackedFile] Read error for entry: "
			<< entryPath << std::endl;
		return {};
	}

	return data;
}

}