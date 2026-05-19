#version 460 core
uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;
uniform mat4 transform;
layout (location=0) in vec3 vp;
void main()
{
	gl_Position = projection * view * model * transform * vec4(vp.x, vp.y, vp.z, 1.0);
}