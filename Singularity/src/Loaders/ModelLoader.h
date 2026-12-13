#pragma once
#include <string>
#include <vector>
#include "MeshData.h"

namespace Singularity
{
	MeshData LoadModel(const std::string& path);
	bool IsSupportedModel(const std::string& path);
	const std::vector<std::string>& SupportedModelExtensions();

	MeshData LoadOBJ(const std::string& path);
	MeshData LoadSTL(const std::string& path);
	MeshData LoadPLY(const std::string& path);
	MeshData LoadGLTF(const std::string& path);
}
