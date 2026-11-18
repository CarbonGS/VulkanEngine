#version 450
#extension GL_ARB_separate_shader_objects : enable
#define MAX_LIGHTS 4
layout (location = 0) in vec3 vertNormal;
layout (location = 1) in vec3 eyeDir;
layout (location = 2) in vec2 fragTexCoords;
layout (location = 3) in vec3 lightDir[MAX_LIGHTS];
layout (location = 7) flat in uint highlighted;
layout (location = 8) in vec4 lightSpacePos;


layout(binding = 1) uniform LightsUBO {
 vec4 pos[MAX_LIGHTS];
 vec4 diffuse[MAX_LIGHTS];
 vec4 specular[MAX_LIGHTS];
 vec4 ambient;
 mat4 lightSpaceMatrix;
 uint numLights;
} lights;

layout (location = 0) out vec4 fragColor;

layout(binding = 2) uniform sampler2D texSampler;
layout(binding = 3) uniform sampler2D shadowMap;

/// Only light 0 has a shadow map - returns 1.0 if the fragment is in shadow
float calcShadow(vec4 lightSpacePos_) {
	vec3 projCoords = lightSpacePos_.xyz / lightSpacePos_.w;
	vec2 shadowUV = projCoords.xy * 0.5 + 0.5;

	if (shadowUV.x < 0.0 || shadowUV.x > 1.0 || shadowUV.y < 0.0 || shadowUV.y > 1.0 || projCoords.z > 1.0) {
		return 0.0;
	}

	float closestDepth = texture(shadowMap, shadowUV).r;
	float currentDepth = projCoords.z;
	float bias = 0.005;
	return (currentDepth - bias > closestDepth) ? 1.0 : 0.0;
}

void main() {
	vec3 reflection[MAX_LIGHTS];
	float spec[MAX_LIGHTS];
	float diff[MAX_LIGHTS];
	vec4 ka = lights.ambient;

	if (highlighted != 0)
	{
		ka *= 10;
	}

	vec4 kt = texture(texSampler,fragTexCoords); 
	vec4 phongResult = vec4(0.0,0.0,0.0,0.0);


	for(uint i =0; i < lights.numLights; i++){
		vec4 ks = lights.specular[i];
		vec4 kd = lights.diffuse[i];
		diff[i] = max(dot(vertNormal, lightDir[i]), 0.0);
		reflection[i] = normalize(reflect(-lightDir[i], vertNormal));
		spec[i] = max(dot(eyeDir, reflection[i]), 0.0);
		spec[i] = pow(spec[i],14.0);

		float shadowFactor = (i == 0) ? (1.0 - calcShadow(lightSpacePos)) : 1.0;

		phongResult +=  (ka*kt) + shadowFactor * ((diff[i] * kd * kt) + (spec[i] * ks * kt));
	}
	fragColor =  phongResult;
} 

