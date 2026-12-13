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
		bool IsLoaded() const { return _loaded; }

		
		virtual ~Texture();

	private:
		Texture(const Texture& other){}
		void operator = (const Texture& other){}

		GLuint _textureID;
		bool _loaded = false;
	};

}
