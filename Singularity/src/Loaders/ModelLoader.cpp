#include "ModelLoader.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace Singularity
{
	static std::string Extension(const std::string& path)
	{
		size_t dot = path.find_last_of('.');
		if (dot == std::string::npos)
			return std::string();
		std::string ext = path.substr(dot + 1);
		std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return (char)std::tolower(c); });
		return ext;
	}

	const std::vector<std::string>& SupportedModelExtensions()
	{
		static const std::vector<std::string> extensions = { "obj", "stl", "ply", "gltf", "glb" };
		return extensions;
	}

	bool IsSupportedModel(const std::string& path)
	{
		const auto& extensions = SupportedModelExtensions();
		return std::find(extensions.begin(), extensions.end(), Extension(path)) != extensions.end();
	}

	MeshData LoadModel(const std::string& path)
	{
		std::string ext = Extension(path);
		MeshData data;
		if (ext == "obj")
			data = LoadOBJ(path);
		else if (ext == "stl")
			data = LoadSTL(path);
		else if (ext == "ply")
			data = LoadPLY(path);
		else if (ext == "gltf" || ext == "glb")
			data = LoadGLTF(path);
		else
			throw std::runtime_error("Unsupported model format \"." + ext + "\" (" + path + ")");

		if (data.positions.empty() || data.indices.empty())
			throw std::runtime_error("Could not load a mesh from \"" + path + "\"");

		data.FillMissingAttributes();
		return data;
	}
}
