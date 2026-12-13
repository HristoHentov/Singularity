#pragma once
#include <string>
#include <vector>
#include "../Maths/Math.h"

namespace Singularity
{
	using namespace Maths;

	struct MeshData
	{
		std::vector<vec3> positions;
		std::vector<vec2> texCoords;
		std::vector<vec3> normals;
		std::vector<unsigned int> indices;

		bool hasTexCoords = false;
		std::string texturePath;
		std::vector<unsigned char> textureBytes;

		void ComputeSmoothNormals();
		void FillMissingAttributes();
	};
}
