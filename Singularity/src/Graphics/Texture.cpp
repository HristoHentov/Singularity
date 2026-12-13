#include "Texture.h"
#include "stb_image.h"
#include <cassert>
#include <iostream>

namespace Singularity
{
	Texture::Texture(const std::string& fileName)
	{
		int width = 0, height = 0, components = 0;
		stbi_set_flip_vertically_on_load(1);
		unsigned char* pixels = stbi_load(fileName.c_str(), &width, &height, &components, 4);
		if (!pixels)
			std::cerr << "Texture at \"" << fileName << "\" failed to load, using plain white." << std::endl;
		Upload(pixels, width, height);
	}

	Texture::Texture(const std::vector<unsigned char>& encodedImage)
	{
		int width = 0, height = 0, components = 0;
		stbi_set_flip_vertically_on_load(1);
		unsigned char* pixels = stbi_load_from_memory(encodedImage.data(), (int)encodedImage.size(), &width, &height, &components, 4);
		if (!pixels)
			std::cerr << "Embedded texture failed to load, using plain white." << std::endl;
		Upload(pixels, width, height);
	}

	void Texture::Upload(unsigned char* pixels, int width, int height)
	{
		static unsigned char white[4] = { 255, 255, 255, 255 };
		_loaded = pixels != nullptr;

		glGenTextures(1, &_textureID);
		glBindTexture(GL_TEXTURE_2D, _textureID);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		if (_loaded)
		{
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
			stbi_image_free(pixels);
		}
		else
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white);
		glGenerateMipmap(GL_TEXTURE_2D);
	}

	void Texture::Bind(unsigned int unit) const
	{
		assert(unit < 32);
		glActiveTexture(GL_TEXTURE0 + unit);
		glBindTexture(GL_TEXTURE_2D, _textureID);
	}

	Texture::~Texture()
	{
		glDeleteTextures(1, &_textureID);
	}
}
