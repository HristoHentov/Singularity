#include "ModelLoader.h"
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace Singularity
{
	enum class PlyFormat { Ascii, BinaryLittleEndian, BinaryBigEndian };

	struct PlyProperty
	{
		std::string name;
		std::string type;
		bool isList = false;
		std::string countType;
	};

	struct PlyElement
	{
		std::string name;
		size_t count = 0;
		std::vector<PlyProperty> properties;
	};

	static size_t TypeSize(const std::string& type)
	{
		if (type == "char" || type == "uchar" || type == "int8" || type == "uint8") return 1;
		if (type == "short" || type == "ushort" || type == "int16" || type == "uint16") return 2;
		if (type == "int" || type == "uint" || type == "int32" || type == "uint32" || type == "float" || type == "float32") return 4;
		if (type == "double" || type == "float64") return 8;
		throw std::runtime_error("Unknown PLY property type \"" + type + "\"");
	}

	class PlyReader
	{
	public:
		PlyReader(std::istream& stream, PlyFormat format) : _stream(stream), _format(format) {}

		double Read(const std::string& type)
		{
			if (_format == PlyFormat::Ascii)
			{
				double value = 0.0;
				_stream >> value;
				return value;
			}

			unsigned char bytes[8];
			size_t size = TypeSize(type);
			_stream.read(reinterpret_cast<char*>(bytes), size);
			if (!_stream)
				throw std::runtime_error("Unexpected end of PLY data");
			if (_format == PlyFormat::BinaryBigEndian)
				for (size_t i = 0; i < size / 2; ++i)
					std::swap(bytes[i], bytes[size - 1 - i]);

			if (type == "char" || type == "int8") { int8_t v; std::memcpy(&v, bytes, 1); return v; }
			if (type == "uchar" || type == "uint8") { return bytes[0]; }
			if (type == "short" || type == "int16") { int16_t v; std::memcpy(&v, bytes, 2); return v; }
			if (type == "ushort" || type == "uint16") { uint16_t v; std::memcpy(&v, bytes, 2); return v; }
			if (type == "int" || type == "int32") { int32_t v; std::memcpy(&v, bytes, 4); return v; }
			if (type == "uint" || type == "uint32") { uint32_t v; std::memcpy(&v, bytes, 4); return v; }
			if (type == "float" || type == "float32") { float v; std::memcpy(&v, bytes, 4); return v; }
			double v; std::memcpy(&v, bytes, 8); return v;
		}

	private:
		std::istream& _stream;
		PlyFormat _format;
	};

	static int FindProperty(const PlyElement& element, std::initializer_list<const char*> names)
	{
		for (size_t i = 0; i < element.properties.size(); ++i)
			for (const char* name : names)
				if (element.properties[i].name == name)
					return (int)i;
		return -1;
	}

	MeshData LoadPLY(const std::string& path)
	{
		std::ifstream file(path, std::ios::binary);
		if (!file.is_open())
			throw std::runtime_error("Unable to open \"" + path + "\"");

		std::string line;
		std::getline(file, line);
		if (line.compare(0, 3, "ply") != 0)
			throw std::runtime_error("\"" + path + "\" is not a PLY file");

		PlyFormat format = PlyFormat::Ascii;
		std::vector<PlyElement> elements;
		while (std::getline(file, line))
		{
			if (!line.empty() && line.back() == '\r')
				line.pop_back();
			std::istringstream header(line);
			std::string keyword;
			header >> keyword;

			if (keyword == "format")
			{
				std::string name;
				header >> name;
				if (name == "binary_little_endian") format = PlyFormat::BinaryLittleEndian;
				else if (name == "binary_big_endian") format = PlyFormat::BinaryBigEndian;
			}
			else if (keyword == "element")
			{
				PlyElement element;
				header >> element.name >> element.count;
				elements.push_back(element);
			}
			else if (keyword == "property" && !elements.empty())
			{
				PlyProperty property;
				header >> property.type;
				if (property.type == "list")
				{
					property.isList = true;
					header >> property.countType >> property.type;
				}
				header >> property.name;
				elements.back().properties.push_back(property);
			}
			else if (keyword == "end_header")
				break;
		}

		MeshData data;
		bool hasNormals = false;
		bool hasTexCoords = false;
		PlyReader reader(file, format);

		for (const PlyElement& element : elements)
		{
			int x = FindProperty(element, { "x" }), y = FindProperty(element, { "y" }), z = FindProperty(element, { "z" });
			int nx = FindProperty(element, { "nx" }), ny = FindProperty(element, { "ny" }), nz = FindProperty(element, { "nz" });
			int u = FindProperty(element, { "u", "s", "texture_u", "texture_s" });
			int v = FindProperty(element, { "v", "t", "texture_v", "texture_t" });
			int faceList = FindProperty(element, { "vertex_indices", "vertex_index" });
			bool isVertex = element.name == "vertex";
			bool isFace = element.name == "face";
			if (isVertex && (x < 0 || y < 0 || z < 0))
				throw std::runtime_error("PLY vertices in \"" + path + "\" have no x, y, z");
			if (isVertex)
			{
				hasNormals = nx >= 0 && ny >= 0 && nz >= 0;
				hasTexCoords = u >= 0 && v >= 0;
			}

			std::vector<double> values(element.properties.size());
			for (size_t row = 0; row < element.count; ++row)
			{
				std::vector<unsigned int> face;
				for (size_t p = 0; p < element.properties.size(); ++p)
				{
					const PlyProperty& property = element.properties[p];
					if (property.isList)
					{
						size_t count = (size_t)reader.Read(property.countType);
						for (size_t i = 0; i < count; ++i)
						{
							double index = reader.Read(property.type);
							if (isFace && (int)p == faceList)
								face.push_back((unsigned int)index);
						}
					}
					else
						values[p] = reader.Read(property.type);
				}

				if (isVertex)
				{
					data.positions.push_back(vec3((float)values[x], (float)values[y], (float)values[z]));
					if (hasNormals)
						data.normals.push_back(vec3((float)values[nx], (float)values[ny], (float)values[nz]));
					if (hasTexCoords)
						data.texCoords.push_back(vec2((float)values[u], (float)values[v]));
				}
				else if (isFace)
				{
					for (size_t i = 1; i + 1 < face.size(); ++i)
					{
						if (face[0] >= data.positions.size() || face[i] >= data.positions.size() || face[i + 1] >= data.positions.size())
							continue;
						data.indices.push_back(face[0]);
						data.indices.push_back(face[i]);
						data.indices.push_back(face[i + 1]);
					}
				}
			}
		}

		if (!hasNormals)
			data.normals.clear();
		if (!hasTexCoords)
			data.texCoords.clear();
		return data;
	}
}
