#version 330 core

layout (location = 0) in vec3 vp;
layout (location = 1) in vec3 vn;
layout (location = 4) in mat4 instanceMatrix;   // per instance (divisor 1), locations 4-7

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform vec3 fragmentColor;

out vec3 worldPos;
out vec3 worldNorm;
out vec3 vertexColor;

void main()
{
    //bcs of modelMatrix we can change all at once
    mat4 M = instanceMatrix *  modelMatrix; // must be in this order - every thing rotates around itseft
    worldPos = vec3(M * vec4(vp, 1.0));

    mat3 normalMatrix = transpose(inverse(mat3(M)));
    worldNorm = normalize(normalMatrix * vn);

    vertexColor = fragmentColor;
    gl_Position = projectionMatrix * viewMatrix * vec4(worldPos, 1.0);
}
