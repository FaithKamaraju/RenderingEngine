#SHADER VERTEX
#version 460 core
layout (location = 0) in vec3 aPos;

uniform mat4 lightSpaceMatrix;
uniform mat4 model;

void main()
{
	gl_Position = lightSpaceMatrix * model * vec4(aPos, 1.0f);
};

#SHADER FRAGMENT
#version 460 core

out vec4 FragColor;

uniform vec3 lightColor;


void main()
{

};