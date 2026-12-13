#include "Shader.h"
#include <fstream>
#include <iostream>
#include <sstream>

namespace Singularity
{
	static void CheckShaderError(GLuint shader, GLuint flag, bool isProgram, const std::string& errorMessage);
	static std::string LoadShader(const std::string& path);
	static GLuint CreateShader(const std::string& text, GLenum shaderType);

	Shader::Shader(const std::string& fileName)
	{
		_program = glCreateProgram();
		_shaders[0] = CreateShader(LoadShader(fileName + ".vs"), GL_VERTEX_SHADER);
		_shaders[1] = CreateShader(LoadShader(fileName + ".fs"), GL_FRAGMENT_SHADER);

		for (unsigned int i = 0; i < NUM_SHADERS; ++i)
			glAttachShader(_program, _shaders[i]);

		glBindAttribLocation(_program, 0, "position");
		glBindAttribLocation(_program, 1, "texCoord");
		glBindAttribLocation(_program, 2, "normal");

		glLinkProgram(_program);
		CheckShaderError(_program, GL_LINK_STATUS, true, "ERROR! Shader linking failed.");
	}

	Shader::~Shader()
	{
		for (unsigned int i = 0; i < NUM_SHADERS; ++i)
		{
			glDetachShader(_program, _shaders[i]);
			glDeleteShader(_shaders[i]);
		}
		glDeleteProgram(_program);
	}

	void Shader::Bind()
	{
		glUseProgram(_program);
	}

	GLint Shader::Location(const std::string& name)
	{
		auto it = _locations.find(name);
		if (it != _locations.end())
			return it->second;
		GLint location = glGetUniformLocation(_program, name.c_str());
		_locations.emplace(name, location);
		return location;
	}

	void Shader::SetInt(const std::string& name, int value)
	{
		glUniform1i(Location(name), value);
	}

	void Shader::SetFloat(const std::string& name, float value)
	{
		glUniform1f(Location(name), value);
	}

	void Shader::SetVec3(const std::string& name, const vec3& value)
	{
		glUniform3f(Location(name), value.x, value.y, value.z);
	}

	void Shader::SetMat4(const std::string& name, const mat4& value)
	{
		glUniformMatrix4fv(Location(name), 1, GL_TRUE, value.elements);
	}

	static std::string LoadShader(const std::string& path)
	{
		std::ifstream file(path);
		if (!file.is_open())
		{
			std::cerr << "Unable to load shader: " << path << std::endl;
			return std::string();
		}
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}

	static void CheckShaderError(GLuint shader, GLuint flag, bool isProgram, const std::string& errorMessage)
	{
		GLint success = 0;
		GLchar error[1024] = { 0 };

		if (isProgram)
			glGetProgramiv(shader, flag, &success);
		else
			glGetShaderiv(shader, flag, &success);

		if (success == GL_FALSE)
		{
			if (isProgram)
				glGetProgramInfoLog(shader, sizeof(error), NULL, error);
			else
				glGetShaderInfoLog(shader, sizeof(error), NULL, error);

			std::cerr << errorMessage << ": " << error << std::endl;
		}
	}

	static GLuint CreateShader(const std::string& text, GLenum shaderType)
	{
		GLuint shader = glCreateShader(shaderType);
		if (shader == 0)
			std::cerr << "ERROR: Shader creation failed!" << std::endl;

		const GLchar* source = text.c_str();
		GLint length = (GLint)text.length();
		glShaderSource(shader, 1, &source, &length);
		glCompileShader(shader);

		CheckShaderError(shader, GL_COMPILE_STATUS, false, "ERROR! Shader compilation failed.");
		return shader;
	}
}
