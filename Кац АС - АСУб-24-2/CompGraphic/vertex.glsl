#version 460 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

out vec3 FragPos;
out vec3 Normal;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;
uniform mat4 transform;
uniform mat3 normalMatrix;

void main()
{
	mat4 fullModel = model * transform;
	FragPos = vec3(fullModel * vec4(aPos, 1.0));
	Normal = normalMatrix * aNormal;
	gl_Position = projection * view * vec4(FragPos, 1.0);
}