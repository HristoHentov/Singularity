#version 120

attribute vec3 position;
attribute vec2 texCoord;
attribute vec3 normal;

varying vec2 texCoord0;
varying vec3 normal0;

uniform mat4 transform; // model-view-projection
uniform mat4 model;     // model (world) matrix

void main()
{
	gl_Position = transform * vec4(position, 1.0);
	texCoord0 = texCoord;
	// World-space normal. Correct for rotation and uniform scale; a proper
	// normal matrix comes with the lighting work.
	normal0 = (model * vec4(normal, 0.0)).xyz;
}
