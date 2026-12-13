#version 120

varying vec2 texCoord0;
varying vec3 normal0;

uniform sampler2D diffuse;
uniform vec3 lightDirection; // world-space direction the light travels in

void main()
{
	vec3 n = normalize(normal0);
	float diffuseTerm = max(dot(n, -lightDirection), 0.0);
	float ambient = 0.2;
	vec4 albedo = texture2D(diffuse, texCoord0);
	gl_FragColor = vec4(albedo.rgb * (ambient + diffuseTerm), albedo.a);
}
