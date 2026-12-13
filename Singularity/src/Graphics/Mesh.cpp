#include "Mesh.h"
#include <algorithm>

namespace Singularity
{
	template <typename T>
	static void UploadAttribute(GLuint buffer, GLuint location, GLint components, const std::vector<T>& values)
	{
		glBindBuffer(GL_ARRAY_BUFFER, buffer);
		glBufferData(GL_ARRAY_BUFFER, values.size() * sizeof(T), values.data(), GL_STATIC_DRAW);
		glEnableVertexAttribArray(location);
		glVertexAttribPointer(location, components, GL_FLOAT, GL_FALSE, 0, 0);
	}

	Mesh::Mesh(const MeshData& data)
		: _vertexCount((unsigned int)data.positions.size()), _indexCount((unsigned int)data.indices.size())
	{
		_boundsMin = data.positions.empty() ? vec3() : data.positions[0];
		_boundsMax = _boundsMin;
		for (const vec3& p : data.positions)
		{
			_boundsMin = vec3(std::min(_boundsMin.x, p.x), std::min(_boundsMin.y, p.y), std::min(_boundsMin.z, p.z));
			_boundsMax = vec3(std::max(_boundsMax.x, p.x), std::max(_boundsMax.y, p.y), std::max(_boundsMax.z, p.z));
		}

		glGenVertexArrays(1, &_vertexArrayObject);
		glBindVertexArray(_vertexArrayObject);
		glGenBuffers(NUM_BUFFERS, _buffers);

		UploadAttribute(_buffers[POSITION_VB], 0, 3, data.positions);
		UploadAttribute(_buffers[TEXCOORD_VB], 1, 2, data.texCoords);
		UploadAttribute(_buffers[NORMAL_VB], 2, 3, data.normals);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _buffers[INDEX_VB]);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, data.indices.size() * sizeof(unsigned int), data.indices.data(), GL_STATIC_DRAW);

		glBindVertexArray(0);
	}

	Mesh::~Mesh()
	{
		glDeleteBuffers(NUM_BUFFERS, _buffers);
		glDeleteVertexArrays(1, &_vertexArrayObject);
	}

	void Mesh::Draw() const
	{
		glBindVertexArray(_vertexArrayObject);
		glDrawElements(GL_TRIANGLES, _indexCount, GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);
	}

	vec3 Mesh::GetCenter() const
	{
		return vec3(0.5f * (_boundsMin.x + _boundsMax.x), 0.5f * (_boundsMin.y + _boundsMax.y), 0.5f * (_boundsMin.z + _boundsMax.z));
	}

	float Mesh::GetRadius() const
	{
		return 0.5f * (_boundsMax - _boundsMin).Magnitude();
	}
}
