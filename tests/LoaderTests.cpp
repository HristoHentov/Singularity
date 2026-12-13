#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>
#include "Loaders/ModelLoader.h"

using namespace Singularity;

static int failures = 0;
static bool Near(float a, float b, float eps = 1e-4f) { return std::fabs(a - b) <= eps; }
static void Check(bool ok, const char* what, int line)
{
	if (!ok) { std::printf("FAIL line %d: %s\n", line, what); ++failures; }
}
#define CHECK(expr) Check((expr), #expr, __LINE__)

static std::string Write(const std::string& name, const std::string& contents)
{
	std::string path = std::string(TEST_TMP_DIR) + "/" + name;
	std::ofstream file(path, std::ios::binary);
	file.write(contents.data(), (std::streamsize)contents.size());
	return path;
}

static void AppendFloat(std::string& out, float value)
{
	uint32_t bits;
	std::memcpy(&bits, &value, 4);
	for (int i = 0; i < 4; ++i)
		out.push_back((char)((bits >> (8 * i)) & 0xFF));
}

static void TestObj()
{
	std::string path = Write("quad.obj",
		"# quad\n"
		"v 0 0 0\nv 1 0 0\nv 1 1 0\nv 0 1 0\n"
		"vt 0 0\nvt 1 0\nvt 1 1\nvt 0 1\n"
		"vn 0 0 1\n"
		"f 1/1/1 2/2/1 3/3/1 4/4/1\n");
	MeshData data = LoadModel(path);
	CHECK(data.positions.size() == 4);
	CHECK(data.indices.size() == 6);
	CHECK(data.normals.size() == 4 && Near(data.normals[0].z, 1));
	CHECK(Near(data.texCoords[2].x, 1) && Near(data.texCoords[2].y, 1));

	std::string negative = Write("negative.obj",
		"v 0 0 0\nv 1 0 0\nv 0 1 0\n"
		"f -3 -2 -1\n");
	MeshData tri = LoadModel(negative);
	CHECK(tri.positions.size() == 3 && tri.indices.size() == 3);
	CHECK(tri.normals.size() == 3 && Near(tri.normals[0].z, 1));
	CHECK(!tri.hasTexCoords && tri.texCoords.size() == 3);
	CHECK(data.hasTexCoords);

	std::string cube = std::string(RESOURCE_DIR) + "/models/cube.obj";
	MeshData cubeData = LoadModel(cube);
	CHECK(cubeData.positions.size() == 24);
	CHECK(cubeData.indices.size() == 36);
}

static void TestStl()
{
	std::string ascii = Write("tri_ascii.stl",
		"solid t\n facet normal 0 0 1\n  outer loop\n   vertex 0 0 0\n   vertex 1 0 0\n   vertex 0 1 0\n  endloop\n endfacet\nendsolid t\n");
	MeshData a = LoadModel(ascii);
	CHECK(a.positions.size() == 3 && a.indices.size() == 3);
	CHECK(Near(a.normals[0].z, 1));

	std::string binary(80, 's');
	binary += std::string("\x02\x00\x00\x00", 4);
	float tris[2][12] = {
		{ 0, 0, 1,  0, 0, 0,  1, 0, 0,  0, 1, 0 },
		{ 0, 0, 1,  1, 0, 0,  1, 1, 0,  0, 1, 0 },
	};
	for (auto& tri : tris)
	{
		for (float f : tri)
			AppendFloat(binary, f);
		binary += std::string("\x00\x00", 2);
	}
	MeshData b = LoadModel(Write("quad_binary.stl", binary));
	CHECK(b.positions.size() == 6 && b.indices.size() == 6);
	CHECK(Near(b.positions[4].x, 1) && Near(b.positions[4].y, 1));
}

static void TestPly()
{
	std::string ascii = Write("quad_ascii.ply",
		"ply\nformat ascii 1.0\ncomment test\n"
		"element vertex 4\nproperty float x\nproperty float y\nproperty float z\nproperty float u\nproperty float v\n"
		"element face 1\nproperty list uchar int vertex_indices\nend_header\n"
		"0 0 0 0 0\n1 0 0 1 0\n1 1 0 1 1\n0 1 0 0 1\n4 0 1 2 3\n");
	MeshData a = LoadModel(ascii);
	CHECK(a.positions.size() == 4 && a.indices.size() == 6);
	CHECK(Near(a.texCoords[2].x, 1) && Near(a.texCoords[2].y, 1));
	CHECK(a.normals.size() == 4 && Near(a.normals[0].z, 1));

	std::string binary =
		"ply\nformat binary_little_endian 1.0\n"
		"element vertex 3\nproperty float x\nproperty float y\nproperty float z\n"
		"element face 1\nproperty list uchar uint vertex_indices\nend_header\n";
	float verts[9] = { 0, 0, 0, 2, 0, 0, 0, 2, 0 };
	for (float f : verts)
		AppendFloat(binary, f);
	binary.push_back(3);
	for (uint32_t i = 0; i < 3; ++i)
		binary += std::string(reinterpret_cast<const char*>(&i), 4);
	MeshData b = LoadModel(Write("tri_binary.ply", binary));
	CHECK(b.positions.size() == 3 && b.indices.size() == 3);
	CHECK(Near(b.positions[1].x, 2));
}

static void TestGltf()
{
	std::string buffer;
	float positions[9] = { 0, 0, 0, 1, 0, 0, 0, 1, 0 };
	for (float f : positions)
		AppendFloat(buffer, f);
	uint16_t indices[3] = { 0, 1, 2 };
	buffer += std::string(reinterpret_cast<const char*>(indices), 6);
	buffer += std::string(2, '\0');

	static const char* alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	std::string encoded;
	for (size_t i = 0; i < buffer.size(); i += 3)
	{
		uint32_t n = (uint8_t)buffer[i] << 16;
		if (i + 1 < buffer.size()) n |= (uint8_t)buffer[i + 1] << 8;
		if (i + 2 < buffer.size()) n |= (uint8_t)buffer[i + 2];
		encoded += alphabet[(n >> 18) & 63];
		encoded += alphabet[(n >> 12) & 63];
		encoded += i + 1 < buffer.size() ? alphabet[(n >> 6) & 63] : '=';
		encoded += i + 2 < buffer.size() ? alphabet[n & 63] : '=';
	}

	std::string json =
		"{\"asset\":{\"version\":\"2.0\"},\"scene\":0,\"scenes\":[{\"nodes\":[0]}],"
		"\"nodes\":[{\"mesh\":0,\"translation\":[5,0,0]}],"
		"\"meshes\":[{\"primitives\":[{\"attributes\":{\"POSITION\":0},\"indices\":1}]}],"
		"\"buffers\":[{\"byteLength\":" + std::to_string(buffer.size()) + ",\"uri\":\"data:application/octet-stream;base64," + encoded + "\"}],"
		"\"bufferViews\":[{\"buffer\":0,\"byteOffset\":0,\"byteLength\":36},{\"buffer\":0,\"byteOffset\":36,\"byteLength\":6}],"
		"\"accessors\":[{\"bufferView\":0,\"componentType\":5126,\"count\":3,\"type\":\"VEC3\",\"min\":[0,0,0],\"max\":[1,1,0]},"
		"{\"bufferView\":1,\"componentType\":5123,\"count\":3,\"type\":\"SCALAR\"}]}";

	MeshData data = LoadModel(Write("tri.gltf", json));
	CHECK(data.positions.size() == 3 && data.indices.size() == 3);
	CHECK(Near(data.positions[0].x, 5) && Near(data.positions[1].x, 6));
	CHECK(data.normals.size() == 3);
}

static void TestErrors()
{
	bool threw = false;
	try { LoadModel(Write("model.xyz", "nope")); } catch (const std::runtime_error&) { threw = true; }
	CHECK(threw);

	threw = false;
	try { LoadModel(std::string(TEST_TMP_DIR) + "/missing.obj"); } catch (const std::runtime_error&) { threw = true; }
	CHECK(threw);

	CHECK(IsSupportedModel("a/b/Model.GLB"));
	CHECK(!IsSupportedModel("texture.png"));
}

int main()
{
	TestObj();
	TestStl();
	TestPly();
	TestGltf();
	TestErrors();

	if (failures == 0)
		std::printf("All loader tests passed.\n");
	return failures == 0 ? 0 : 1;
}
