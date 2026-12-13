#pragma once
#include <memory>
#include <string>
#include "Mesh.h"
#include "RenderSettings.h"
#include "Shader.h"
#include "Texture.h"
#include "../Camera.h"
#include "../Transform.h"

namespace Singularity
{
	class Renderer
	{
	public:
		explicit Renderer(const std::string& shaderPath);

		void Draw(const Mesh& mesh, const Texture& texture, const Transform& transform, const Camera& camera, const RenderSettings& settings);

	private:
		void DrawPass(const Mesh& mesh, bool unlit, const vec3& color);

		std::unique_ptr<Shader> _shader;
	};
}
