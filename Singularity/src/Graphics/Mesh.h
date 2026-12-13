#pragma once
#include <string>
#include <GL/glew.h>
#include "../Loaders/MeshData.h"
#include "../Maths/Math.h"

namespace Singularity
{
	using namespace Maths;

	class Mesh
	{
	public:
		explicit Mesh(const MeshData& data);
		~Mesh();

		void Draw() const;

		const vec3& GetBoundsMin() const { return _boundsMin; }
		const vec3& GetBoundsMax() const { return _boundsMax; }
		vec3 GetCenter() const;
		float GetRadius() const;
		unsigned int GetVertexCount() const { return _vertexCount; }
		unsigned int GetTriangleCount() const { return _indexCount / 3; }

		Mesh(const Mesh&) = delete;
		Mesh& operator=(const Mesh&) = delete;

	private:
		enum
		{
			POSITION_VB,
			TEXCOORD_VB,
			NORMAL_VB,
			INDEX_VB,
			NUM_BUFFERS
		};

		GLuint _vertexArrayObject = 0;
		GLuint _buffers[NUM_BUFFERS] = {};

		vec3 _boundsMin;
		vec3 _boundsMax;
		unsigned int _vertexCount = 0;
		unsigned int _indexCount = 0;
	};
}
