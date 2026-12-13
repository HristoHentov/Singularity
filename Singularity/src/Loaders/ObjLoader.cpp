#include "ModelLoader.h"
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

namespace Singularity
{
	struct ObjCorner
	{
		int position;
		int texCoord;
		int normal;

		bool operator==(const ObjCorner& other) const
		{
			return position == other.position && texCoord == other.texCoord && normal == other.normal;
		}
	};

	struct ObjCornerHash
	{
		size_t operator()(const ObjCorner& c) const
		{
			size_t h = std::hash<int>()(c.position);
			h = h * 31 + std::hash<int>()(c.texCoord);
			return h * 31 + std::hash<int>()(c.normal);
		}
	};

	static int ResolveIndex(const std::string& token, size_t count)
	{
		if (token.empty())
			return -1;
		int index = std::atoi(token.c_str());
		if (index > 0)
			return index - 1;
		if (index < 0)
			return (int)count + index;
		return -1;
	}

	static ObjCorner ParseCorner(const std::string& token, size_t positions, size_t texCoords, size_t normals)
	{
		std::string parts[3];
		size_t part = 0;
		for (char c : token)
		{
			if (c == '/')
			{
				if (++part > 2)
					break;
			}
			else
				parts[part] += c;
		}
		return { ResolveIndex(parts[0], positions), ResolveIndex(parts[1], texCoords), ResolveIndex(parts[2], normals) };
	}

	MeshData LoadOBJ(const std::string& path)
	{
		std::ifstream file(path);
		if (!file.is_open())
			throw std::runtime_error("Unable to open \"" + path + "\"");

		std::vector<vec3> positions;
		std::vector<vec2> texCoords;
		std::vector<vec3> normals;
		std::unordered_map<ObjCorner, unsigned int, ObjCornerHash> cornerIndex;
		bool anyMissingNormal = false;
		bool anyTexCoord = false;

		MeshData data;
		std::string line;
		while (std::getline(file, line))
		{
			std::istringstream stream(line);
			std::string keyword;
			stream >> keyword;

			if (keyword == "v")
			{
				vec3 p;
				stream >> p.x >> p.y >> p.z;
				positions.push_back(p);
			}
			else if (keyword == "vt")
			{
				vec2 t;
				stream >> t.x >> t.y;
				texCoords.push_back(t);
			}
			else if (keyword == "vn")
			{
				vec3 n;
				stream >> n.x >> n.y >> n.z;
				normals.push_back(n);
			}
			else if (keyword == "f")
			{
				std::vector<unsigned int> face;
				std::string token;
				while (stream >> token)
				{
					ObjCorner corner = ParseCorner(token, positions.size(), texCoords.size(), normals.size());
					if (corner.position < 0 || corner.position >= (int)positions.size())
						continue;
					if (corner.texCoord >= (int)texCoords.size())
						corner.texCoord = -1;
					if (corner.normal >= (int)normals.size())
						corner.normal = -1;
					if (corner.normal < 0)
						anyMissingNormal = true;
					if (corner.texCoord >= 0)
						anyTexCoord = true;

					auto found = cornerIndex.find(corner);
					if (found == cornerIndex.end())
					{
						unsigned int index = (unsigned int)data.positions.size();
						data.positions.push_back(positions[corner.position]);
						data.texCoords.push_back(corner.texCoord >= 0 ? texCoords[corner.texCoord] : vec2(0, 0));
						data.normals.push_back(corner.normal >= 0 ? normals[corner.normal] : vec3(0, 0, 0));
						found = cornerIndex.emplace(corner, index).first;
					}
					face.push_back(found->second);
				}

				for (size_t i = 1; i + 1 < face.size(); ++i)
				{
					data.indices.push_back(face[0]);
					data.indices.push_back(face[i]);
					data.indices.push_back(face[i + 1]);
				}
			}
		}

		if (anyMissingNormal)
			data.normals.clear();
		if (!anyTexCoord)
			data.texCoords.clear();
		return data;
	}
}
