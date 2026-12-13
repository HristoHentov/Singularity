#pragma once
#include "../Maths/Math.h"

namespace Singularity
{
	using namespace Maths;

	enum class ShadingMode { Wireframe = 0, Flat = 1, Smooth = 2, Textured = 3 };

	struct DirectionalLight
	{
		float azimuth = 45.0f;
		float elevation = 35.0f;
		vec3 color = vec3(1.0f, 1.0f, 1.0f);
		float intensity = 1.0f;
		float ambient = 0.15f;

		vec3 Direction() const;
	};

	struct Material
	{
		vec3 baseColor = vec3(0.75f, 0.75f, 0.78f);
		float specularStrength = 0.35f;
		float shininess = 32.0f;
	};

	struct RenderSettings
	{
		ShadingMode mode = ShadingMode::Textured;
		bool wireframeOverlay = false;
		vec3 wireframeColor = vec3(0.9f, 0.9f, 0.9f);
		vec3 overlayColor = vec3(0.05f, 0.05f, 0.05f);
		vec3 backgroundColor = vec3(0.08f, 0.08f, 0.12f);
		DirectionalLight light;
		Material material;
	};
}
