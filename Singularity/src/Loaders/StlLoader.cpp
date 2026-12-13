#include "ModelLoader.h"
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iterator>
#include <sstream>
#include <stdexcept>

namespace Singularity
{
	static void AddTriangle(MeshData& data, const vec3& a, const vec3& b, const vec3& c)
	{
		vec3 normal = (b - a).Cross(c - a);
		normal = normal.Magnitude() > 0.0f ? normal.Normalize() : vec3(0, 1, 0);
		for (const vec3& p : { a, b, c })
		{
			data.indices.push_back((unsigned int)data.positions.size());
			data.positions.push_back(p);
			data.normals.push_back(normal);
		}
	}

	static float ReadFloatLE(const unsigned char* bytes)
	{
		uint32_t bits = (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) | ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
		float value;
		std::memcpy(&value, &bits, sizeof(value));
		return value;
	}

	static bool LoadBinarySTL(const std::vector<unsigned char>& bytes, MeshData& data)
	{
		if (bytes.size() < 84)
			return false;
		uint32_t count = (uint32_t)bytes[80] | ((uint32_t)bytes[81] << 8) | ((uint32_t)bytes[82] << 16) | ((uint32_t)bytes[83] << 24);
		if (bytes.size() != 84 + (size_t)count * 50)
			return false;

		for (uint32_t i = 0; i < count; ++i)
		{
			const unsigned char* tri = bytes.data() + 84 + (size_t)i * 50 + 12;
			vec3 v[3];
			for (int k = 0; k < 3; ++k)
				v[k] = vec3(ReadFloatLE(tri + k * 12), ReadFloatLE(tri + k * 12 + 4), ReadFloatLE(tri + k * 12 + 8));
			AddTriangle(data, v[0], v[1], v[2]);
		}
		return true;
	}

	static void LoadAsciiSTL(const std::vector<unsigned char>& bytes, MeshData& data)
	{
		std::istringstream stream(std::string(bytes.begin(), bytes.end()));
		std::string word;
		vec3 corners[3];
		int corner = 0;
		while (stream >> word)
		{
			if (word == "vertex")
			{
				vec3 p;
				stream >> p.x >> p.y >> p.z;
				if (corner < 3)
					corners[corner++] = p;
			}
			else if (word == "endfacet")
			{
				if (corner == 3)
					AddTriangle(data, corners[0], corners[1], corners[2]);
				corner = 0;
			}
		}
	}

	MeshData LoadSTL(const std::string& path)
	{
		std::ifstream file(path, std::ios::binary);
		if (!file.is_open())
			throw std::runtime_error("Unable to open \"" + path + "\"");
		std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

		MeshData data;
		if (!LoadBinarySTL(bytes, data))
			LoadAsciiSTL(bytes, data);
		return data;
	}
}
