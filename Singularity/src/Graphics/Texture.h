#pragma once
#include <string>
#include <vector>
#include <GL/glew.h>

namespace Singularity
{
	class Texture
	{
	public:
		explicit Texture(const std::string& fileName);
		explicit Texture(const std::vector<unsigned char>& encodedImage);
		~Texture();

		void Bind(unsigned int unit) const;
		bool IsLoaded() const { return _loaded; }

		Texture(const Texture&) = delete;
		Texture& operator=(const Texture&) = delete;

	private:
		void Upload(unsigned char* pixels, int width, int height);

		GLuint _textureID = 0;
		bool _loaded = false;
	};
}
