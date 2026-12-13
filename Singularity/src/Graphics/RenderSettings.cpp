#include "RenderSettings.h"
#include <cmath>

namespace Singularity
{
	vec3 DirectionalLight::Direction() const
	{
		const float degToRad = 3.14159265358979323846f / 180.0f;
		float az = azimuth * degToRad;
		float el = elevation * degToRad;
		vec3 toLight(std::cos(el) * std::sin(az), std::sin(el), std::cos(el) * std::cos(az));
		return vec3(-toLight.x, -toLight.y, -toLight.z);
	}
}
