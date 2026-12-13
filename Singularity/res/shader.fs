#version 330 core

const int MODE_WIREFRAME = 0;
const int MODE_FLAT = 1;
const int MODE_SMOOTH = 2;
const int MODE_TEXTURED = 3;

in vec3 worldPosition;
in vec3 worldNormal;
in vec2 uv;

out vec4 fragColor;

uniform int mode;
uniform bool unlit;
uniform vec3 solidColor;

uniform sampler2D diffuse;
uniform vec3 baseColor;
uniform vec3 cameraPosition;

uniform vec3 lightDirection;
uniform vec3 lightColor;
uniform float lightIntensity;
uniform float ambient;
uniform float specularStrength;
uniform float shininess;

void main()
{
	if (unlit)
	{
		fragColor = vec4(solidColor, 1.0);
		return;
	}

	vec3 n = mode == MODE_FLAT
		? normalize(cross(dFdx(worldPosition), dFdy(worldPosition)))
		: normalize(worldNormal);

	vec3 toCamera = normalize(cameraPosition - worldPosition);
	if (mode == MODE_FLAT && dot(n, toCamera) < 0.0)
		n = -n;

	vec3 toLight = normalize(-lightDirection);
	vec3 halfway = normalize(toLight + toCamera);

	float diffuseTerm = max(dot(n, toLight), 0.0);
	float specularTerm = diffuseTerm > 0.0 ? pow(max(dot(n, halfway), 0.0), shininess) : 0.0;

	vec4 albedo = mode == MODE_TEXTURED ? texture(diffuse, uv) : vec4(baseColor, 1.0);
	vec3 light = lightColor * lightIntensity;
	vec3 color = albedo.rgb * (ambient + diffuseTerm * light) + specularStrength * specularTerm * light;

	fragColor = vec4(color, albedo.a);
}
