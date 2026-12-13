#pragma once
#include <memory>
#include <string>
#include "../Graphics/Window.h"
#include "../Graphics/Shader.h"
#include "../Graphics/Texture.h"
#include "../Graphics/Mesh.h"
#include "../Camera.h"
#include "../Transform.h"

namespace Singularity
{
	struct ViewerOptions
	{
		std::string windowTitle = "Singularity";
		int width = 1280;
		int height = 720;
		std::string modelPath;
		std::string texturePath;
		std::string resourceDir; // folder holding the bundled shaders, models and textures
	};

	class Singularity
	{
	public:
		explicit Singularity(const ViewerOptions& options);
		void Run();

	private:
		void Update(float deltaSeconds);

		std::unique_ptr<Window> _window;
		std::unique_ptr<Shader> _shader;
		std::unique_ptr<Texture> _texture;
		std::unique_ptr<Camera> _camera;
		std::unique_ptr<Mesh> _mesh;

		Transform _transform;
		float _spinDegrees;
	};
}
