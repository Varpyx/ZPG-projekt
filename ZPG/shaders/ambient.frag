#version 330 core

out vec4 fragColor;

uniform vec4 ambient;
uniform vec3 fragmentColor;
uniform vec3 ra; // material ambient reflection

void main(void)
{
	fragColor = vec4(ra * ambient.rgb * fragmentColor, ambient.a); 
}