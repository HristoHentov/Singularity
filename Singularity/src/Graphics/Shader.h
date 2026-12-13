#pragma once

#include <string>
#include <unordered_map>
#include <GL/glew.h>
#include "../Maths/Math.h"

namespace Singularity
{
	using namespace Maths;

	class Shader
	{
	public:
		explicit Shader(const std::string& fileName);
		~Shader();

		void Bind();

		void SetInt(const std::string& name, int value);
		void SetFloat(const std::string& name, float value);
		void SetVec3(const std::string& name, const vec3& value);
		void SetMat4(const std::string& name, const mat4& value);

		Shader(const Shader&) = delete;
		Shader& operator=(const Shader&) = delete;

	private:
		GLint Location(const std::string& name);

		static const unsigned int NUM_SHADERS = 2;

		GLuint _program;
		GLuint _shaders[NUM_SHADERS];
		std::unordered_map<std::string, GLint> _locations;
	};
}
