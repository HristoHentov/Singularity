#include "MeshData.h"

namespace Singularity
{
	void MeshData::ComputeSmoothNormals()
	{
		normals.assign(positions.size(), vec3(0, 0, 0));
		for (size_t i = 0; i + 2 < indices.size(); i += 3)
		{
			unsigned int a = indices[i], b = indices[i + 1], c = indices[i + 2];
			vec3 faceNormal = (positions[b] - positions[a]).Cross(positions[c] - positions[a]);
			normals[a] += faceNormal;
			normals[b] += faceNormal;
			normals[c] += faceNormal;
		}
		for (vec3& n : normals)
			n = n.Magnitude() > 0.0f ? n.Normalize() : vec3(0, 1, 0);
	}

	void MeshData::FillMissingAttributes()
	{
		if (normals.size() != positions.size())
			ComputeSmoothNormals();
		hasTexCoords = texCoords.size() == positions.size();
		if (!hasTexCoords)
			texCoords.assign(positions.size(), vec2(0, 0));
	}
}
