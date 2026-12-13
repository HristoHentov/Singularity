#include "Mesh.h"
#include <vector>
#include "../obj_loader.h"
#include <iostream>
#include <stdexcept>
#include <algorithm>

namespace Singularity
{
	Mesh::Mesh(Vertex* vertices, unsigned int vertexCount, unsigned int * indicies, unsigned int indexCount)
	{
		// the whole point of this is to load all the mesh data so you can draw it and process it throught different shaders
//		IndexedModel model;
//		
//		for (unsigned int i = 0; i < vertexCount; i++)
//		{
//			model.positions.push_back(*vertices[i].GetPosition());
//			model.texCoords.push_back(*vertices[i].GetTexCoord());
//		}
//
//		for (unsigned int i = 0; i < indexCount; i++)
//		{
//			model.indices.push_back(*indicies[i]);
//		}
//
//		InitMesh(model);
	}

	Mesh::Mesh(const std::string& modelPath)
	{
		OBJModel obj(modelPath);
		if (obj.vertices.empty() || obj.OBJIndices.empty())
			throw std::runtime_error("Could not load a mesh from \"" + modelPath + "\"");

		IndexedModel model = obj.ToIndexedModel();
		std::cout << "Loaded " << modelPath << std::endl;
		InitMesh(model);
	}

	Mesh::~Mesh()
	{
		glDeleteBuffers(NUM_BUFFERS, _vertexArrayBuffers);
		glDeleteVertexArrays(1, &_vertexArrayObject);
	}

	void Mesh::Draw() const
	{
		glBindVertexArray(_vertexArrayObject);

		glDrawElements(GL_TRIANGLES, _drawCount, GL_UNSIGNED_INT, 0);
//		glDrawArrays(GL_TRIANGLES, 0, _drawCount);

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

	void Mesh::InitMesh(const IndexedModel& model)
	{
		_boundsMin = model.positions.empty() ? vec3() : model.positions[0];
		_boundsMax = _boundsMin;
		for (const vec3& p : model.positions)
		{
			_boundsMin = vec3(std::min(_boundsMin.x, p.x), std::min(_boundsMin.y, p.y), std::min(_boundsMin.z, p.z));
			_boundsMax = vec3(std::max(_boundsMax.x, p.x), std::max(_boundsMax.y, p.y), std::max(_boundsMax.z, p.z));
		}

		_drawCount = model.indices.size();
		_vertexCount = model.positions.size();

		glGenVertexArrays(1, &_vertexArrayObject);
		glBindVertexArray(_vertexArrayObject);

		glGenBuffers(NUM_BUFFERS, _vertexArrayBuffers);

		glBindBuffer(GL_ARRAY_BUFFER, _vertexArrayBuffers[POSITION_VB]);
		glBufferData(GL_ARRAY_BUFFER, model.positions.size() * sizeof(model.positions[0]), &model.positions[0], GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);


		glBindBuffer(GL_ARRAY_BUFFER, _vertexArrayBuffers[TEXCOORD_VB]);
		glBufferData(GL_ARRAY_BUFFER, model.texCoords.size() * sizeof(model.texCoords[0]), &model.texCoords[0], GL_STATIC_DRAW);

		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);

		/// -------------------------------------
		glBindBuffer(GL_ARRAY_BUFFER, _vertexArrayBuffers[NORMAL_VB]);
		glBufferData(GL_ARRAY_BUFFER, model.normals.size() * sizeof(model.normals[0]), &model.normals[0], GL_STATIC_DRAW);

		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, 0);

		///------------------------------------------

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _vertexArrayBuffers[INDEX_VB]);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, model.indices.size() * sizeof(model.indices[0]), &model.indices[0], GL_STATIC_DRAW);

		glBindVertexArray(0);

		std::cout << "Vertices: " << model.positions.size() << ", triangles: " << _drawCount / 3 << std::endl;
	}
}
