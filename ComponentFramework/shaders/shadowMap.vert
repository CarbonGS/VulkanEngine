#version 450
#extension GL_ARB_separate_shader_objects : enable
#define MAX_LIGHTS 4

layout (location = 0) in vec4 vVertex;

layout(push_constant) uniform Push {
	mat4 modelMatrix;
	mat3x4 normalMatrix;
	vec4 pad;
	uint highlighted;
} push;

layout(binding = 1) uniform LightsUBO {
 vec4 pos[MAX_LIGHTS];
 vec4 diffuse[MAX_LIGHTS];
 vec4 specular[MAX_LIGHTS];
 vec4 ambient;
 mat4 lightSpaceMatrix;
 uint numLights;
} lights;

void main() {
	gl_Position = lights.lightSpaceMatrix * push.modelMatrix * vVertex;
}
