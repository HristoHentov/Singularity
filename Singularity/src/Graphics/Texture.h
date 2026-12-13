#pragma once
#include <string>
#include <GL/glew.h>

namespace Singularity
{
	class Texture
	{
	public:
		Texture(const std::string& fileName);
		void Bind(unsigned int unit) const;

		
		virtual ~Texture();

	private:
		Texture(const Texture& other){}
		void operator = (const Texture& other){}

		GLuint _textureID;
	};

}
