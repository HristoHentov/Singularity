#pragma once
#include "../Maths/Math.h"
#include "../obj_loader.h"
#include <GL/glew.h>

namespace Singularity
{
	using namespace Maths;
	class Vertex
	{
	public:
		Vertex(const vec3& position, const vec2& texCoord, const vec3& normal = vec3(0,0,0))
		{
			this -> _position = position;
			this -> _textureCoordinate = texCoord;
			this-> _normal = normal;
		}

		inline vec3 * GetPosition() { return &_position; }
		inline vec2 * GetTexCoord() { return &_textureCoordinate; }
	private:
		vec3 _position;
		vec3 _normal;
		vec2 _textureCoordinate;
	};

	class Mesh
	{
	public:
		Mesh(const std::string& modelPath);
		Mesh(Vertex* vertices, unsigned int vertexCount, unsigned int * indicies, unsigned int indexCount);
		virtual ~Mesh();
		void Draw() const;

		const vec3& GetBoundsMin() const { return _boundsMin; }
		const vec3& GetBoundsMax() const { return _boundsMax; }
		vec3 GetCenter() const;
		unsigned int GetVertexCount() const { return _vertexCount; }
		unsigned int GetTriangleCount() const { return _drawCount / 3; }
		float GetRadius() const;

	private:

		Mesh(const Mesh& other);
		void operator = (const Mesh& other);
		void InitMesh(const IndexedModel& model);

		enum
		{
			POSITION_VB,
			TEXCOORD_VB,
			NORMAL_VB,
			INDEX_VB,
			NUM_BUFFERS
		};

		GLuint _vertexArrayObject;
		GLuint _vertexArrayBuffers[NUM_BUFFERS];

		vec3 _boundsMin;
		vec3 _boundsMax;
		unsigned int _vertexCount = 0;
		unsigned int _drawCount;
	};

}
