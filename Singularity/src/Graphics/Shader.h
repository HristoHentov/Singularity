#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <GL/glew.h>
#include "../Transform.h"
#include "../Camera.h"

namespace Singularity
{
	class Shader
	{
	public:
		explicit Shader(const std::string& fileName);

		void Bind();
		void Update(const Transform& transform, const Camera& camera); // Updates all the uniforms.

		virtual ~Shader();

	private:
		static const unsigned int NUM_SHADERS = 2; // the number of shaders to use.

		enum
		{
			TRANSFORM_U,
			MODEL_U,
			LIGHT_DIR_U,
			DIFFUSE_U,
			NUM_UNIFORMS
		};

		GLuint _program;
		GLuint _shaders[NUM_SHADERS];
		GLint _uniforms[NUM_UNIFORMS];

		
	};

}
