#define CGLTF_IMPLEMENTATION
#include <cgltf.h>
#include "ModelLoader.h"
#include <cstring>
#include <memory>
#include <stdexcept>

namespace Singularity
{
	static mat4 ToMat4(const float columnMajor[16])
	{
		mat4 result;
		for (int row = 0; row < 4; ++row)
			for (int col = 0; col < 4; ++col)
				result.elements[col + row * 4] = columnMajor[row + col * 4];
		return result;
	}

	static vec3 TransformPoint(const mat4& m, const vec3& p, float w)
	{
		vec4 r = m * vec4(p.x, p.y, p.z, w);
		return vec3(r.x, r.y, r.z);
	}

	static void AppendPrimitive(MeshData& data, const cgltf_primitive& primitive, const mat4& world, bool& anyTexCoords)
	{
		if (primitive.type != cgltf_primitive_type_triangles)
			return;

		const cgltf_accessor* positions = nullptr;
		const cgltf_accessor* normals = nullptr;
		const cgltf_accessor* texCoords = nullptr;
		for (cgltf_size i = 0; i < primitive.attributes_count; ++i)
		{
			const cgltf_attribute& attribute = primitive.attributes[i];
			if (attribute.type == cgltf_attribute_type_position)
				positions = attribute.data;
			else if (attribute.type == cgltf_attribute_type_normal)
				normals = attribute.data;
			else if (attribute.type == cgltf_attribute_type_texcoord && attribute.index == 0)
				texCoords = attribute.data;
		}
		if (!positions)
			return;
		anyTexCoords = anyTexCoords || texCoords != nullptr;

		mat4 normalMatrix = world.Inverse().Transpose();
		unsigned int base = (unsigned int)data.positions.size();
		for (cgltf_size i = 0; i < positions->count; ++i)
		{
			float p[3] = { 0, 0, 0 }, n[3] = { 0, 1, 0 }, t[2] = { 0, 0 };
			cgltf_accessor_read_float(positions, i, p, 3);
			if (normals)
				cgltf_accessor_read_float(normals, i, n, 3);
			if (texCoords)
				cgltf_accessor_read_float(texCoords, i, t, 2);

			data.positions.push_back(TransformPoint(world, vec3(p[0], p[1], p[2]), 1.0f));
			vec3 normal = TransformPoint(normalMatrix, vec3(n[0], n[1], n[2]), 0.0f);
			data.normals.push_back(normal.Magnitude() > 0.0f ? normal.Normalize() : vec3(0, 1, 0));
			data.texCoords.push_back(vec2(t[0], 1.0f - t[1]));
		}

		if (primitive.indices)
		{
			for (cgltf_size i = 0; i < primitive.indices->count; ++i)
				data.indices.push_back(base + (unsigned int)cgltf_accessor_read_index(primitive.indices, i));
		}
		else
		{
			for (cgltf_size i = 0; i < positions->count; ++i)
				data.indices.push_back(base + (unsigned int)i);
		}
	}

	static void AppendNode(MeshData& data, const cgltf_node& node, bool& anyTexCoords)
	{
		if (node.mesh)
		{
			float world[16];
			cgltf_node_transform_world(&node, world);
			mat4 worldMatrix = ToMat4(world);
			for (cgltf_size i = 0; i < node.mesh->primitives_count; ++i)
				AppendPrimitive(data, node.mesh->primitives[i], worldMatrix, anyTexCoords);
		}
		for (cgltf_size i = 0; i < node.children_count; ++i)
			AppendNode(data, *node.children[i], anyTexCoords);
	}

	static const cgltf_image* FindBaseColorImage(const cgltf_data& gltf)
	{
		for (cgltf_size m = 0; m < gltf.meshes_count; ++m)
			for (cgltf_size p = 0; p < gltf.meshes[m].primitives_count; ++p)
			{
				const cgltf_material* material = gltf.meshes[m].primitives[p].material;
				if (material && material->has_pbr_metallic_roughness)
				{
					const cgltf_texture* texture = material->pbr_metallic_roughness.base_color_texture.texture;
					if (texture && texture->image)
						return texture->image;
				}
			}
		return nullptr;
	}

	static void ExtractTexture(MeshData& data, const cgltf_image& image, const cgltf_options& options, const std::string& path)
	{
		if (image.buffer_view && image.buffer_view->buffer->data)
		{
			const unsigned char* start = static_cast<const unsigned char*>(image.buffer_view->buffer->data) + image.buffer_view->offset;
			data.textureBytes.assign(start, start + image.buffer_view->size);
			return;
		}
		if (!image.uri)
			return;

		std::string uri = image.uri;
		if (uri.compare(0, 5, "data:") == 0)
		{
			size_t comma = uri.find(',');
			if (comma == std::string::npos || uri.find(";base64") == std::string::npos)
				return;
			std::string encoded = uri.substr(comma + 1);
			cgltf_size padding = 0;
			while (padding < 2 && padding < encoded.size() && encoded[encoded.size() - 1 - padding] == '=')
				++padding;
			cgltf_size size = encoded.size() / 4 * 3 - padding;
			void* decoded = nullptr;
			if (cgltf_load_buffer_base64(&options, size, encoded.c_str(), &decoded) == cgltf_result_success)
			{
				const unsigned char* bytes = static_cast<const unsigned char*>(decoded);
				data.textureBytes.assign(bytes, bytes + size);
				free(decoded);
			}
			return;
		}

		std::vector<char> decodedUri(uri.begin(), uri.end());
		decodedUri.push_back('\0');
		cgltf_decode_uri(decodedUri.data());
		size_t slash = path.find_last_of("/\\");
		std::string directory = slash == std::string::npos ? std::string() : path.substr(0, slash + 1);
		data.texturePath = directory + decodedUri.data();
	}

	MeshData LoadGLTF(const std::string& path)
	{
		cgltf_options options;
		std::memset(&options, 0, sizeof(options));
		cgltf_data* raw = nullptr;
		if (cgltf_parse_file(&options, path.c_str(), &raw) != cgltf_result_success)
			throw std::runtime_error("Unable to parse glTF \"" + path + "\"");
		std::unique_ptr<cgltf_data, decltype(&cgltf_free)> gltf(raw, &cgltf_free);

		if (cgltf_load_buffers(&options, gltf.get(), path.c_str()) != cgltf_result_success)
			throw std::runtime_error("Unable to load the buffers of \"" + path + "\"");

		MeshData data;
		bool anyTexCoords = false;
		const cgltf_scene* scene = gltf->scene ? gltf->scene : (gltf->scenes_count > 0 ? &gltf->scenes[0] : nullptr);
		if (scene)
		{
			for (cgltf_size i = 0; i < scene->nodes_count; ++i)
				AppendNode(data, *scene->nodes[i], anyTexCoords);
		}
		else
		{
			for (cgltf_size i = 0; i < gltf->nodes_count; ++i)
				if (!gltf->nodes[i].parent)
					AppendNode(data, gltf->nodes[i], anyTexCoords);
		}

		if (!anyTexCoords)
			data.texCoords.clear();

		if (const cgltf_image* image = FindBaseColorImage(*gltf))
			ExtractTexture(data, *image, options, path);

		return data;
	}
}
