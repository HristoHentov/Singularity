#include "Renderer.h"

namespace Singularity
{
	Renderer::Renderer(const std::string& shaderPath)
		: _shader(std::make_unique<Shader>(shaderPath))
	{
	}

	void Renderer::Draw(const Mesh& mesh, const Texture& texture, const Transform& transform, const Camera& camera, const RenderSettings& settings)
	{
		mat4 model = transform.GetModel();

		_shader->Bind();
		_shader->SetMat4("transform", camera.GetViewProjection() * model);
		_shader->SetMat4("model", model);
		_shader->SetMat4("normalMatrix", model.Inverse().Transpose());
		_shader->SetVec3("cameraPosition", camera.GetPosition());
		_shader->SetInt("mode", static_cast<int>(settings.mode));

		_shader->SetVec3("lightDirection", settings.light.Direction());
		_shader->SetVec3("lightColor", settings.light.color);
		_shader->SetFloat("lightIntensity", settings.light.intensity);
		_shader->SetFloat("ambient", settings.light.ambient);

		_shader->SetVec3("baseColor", settings.material.baseColor);
		_shader->SetFloat("specularStrength", settings.material.specularStrength);
		_shader->SetFloat("shininess", settings.material.shininess);

		texture.Bind(0);
		_shader->SetInt("diffuse", 0);

		if (settings.mode == ShadingMode::Wireframe)
		{
			glDisable(GL_CULL_FACE);
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			DrawPass(mesh, true, settings.wireframeColor);
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
			glEnable(GL_CULL_FACE);
			return;
		}

		if (settings.wireframeOverlay)
		{
			glEnable(GL_POLYGON_OFFSET_FILL);
			glPolygonOffset(1.0f, 1.0f);
		}
		DrawPass(mesh, false, vec3());
		if (settings.wireframeOverlay)
		{
			glDisable(GL_POLYGON_OFFSET_FILL);
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			DrawPass(mesh, true, settings.overlayColor);
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		}
	}

	void Renderer::DrawPass(const Mesh& mesh, bool unlit, const vec3& color)
	{
		_shader->SetInt("unlit", unlit ? 1 : 0);
		_shader->SetVec3("solidColor", color);
		mesh.Draw();
	}
}
