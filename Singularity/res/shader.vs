#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec2 texCoord;
layout(location = 2) in vec3 normal;

out vec3 worldPosition;
out vec3 worldNormal;
out vec2 uv;

uniform mat4 transform;
uniform mat4 model;
uniform mat4 normalMatrix;

void main()
{
	vec4 world = model * vec4(position, 1.0);
	worldPosition = world.xyz;
	worldNormal = mat3(normalMatrix) * normal;
	uv = texCoord;
	gl_Position = transform * vec4(position, 1.0);
}
