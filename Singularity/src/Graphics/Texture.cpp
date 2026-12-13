#include "Texture.h"
#include "stb_image.h"
#include <cassert>
#include <iostream>

namespace Singularity
{

	Texture::Texture(const std::string& fileName)
	{
		int width, height, numComponents;
		stbi_set_flip_vertically_on_load(1);
		unsigned char * imageData = stbi_load(fileName.c_str(), &width, &height, &numComponents, 4);
		
		static unsigned char white[4] = { 255, 255, 255, 255 };
		bool loaded = imageData != NULL;
		_loaded = loaded;
		if (!loaded)
		{
			std::cerr << "Texture at \"" << fileName << "\" failed to load, using plain white." << std::endl;
			width = height = 1;
		}

		glGenTextures(1, &_textureID);
		glBindTexture(GL_TEXTURE_2D, _textureID);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, loaded ? imageData : white);
		if (loaded)
			stbi_image_free(imageData);
	}

	void Texture::Bind(unsigned unit) const 
	{
		assert(unit >= 0 && unit < 32);

		glActiveTexture(GL_TEXTURE0 + unit);
		glBindTexture(GL_TEXTURE_2D, _textureID);
	}

	Texture::~Texture()
	{
		glDeleteTextures(1, &_textureID);
	}
}
