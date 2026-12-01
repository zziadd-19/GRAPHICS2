#version 330 core
// Owner: Member 3
// From reference/lab5/6_multiple_lights.cpp (vertex stage) and
// reference/lab4/model.vert. 330 core: the brief asks for OpenGL 3.3 or later.

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    FragPos   = vec3(model * vec4(aPos, 1.0));
    // Normal matrix: a non-uniform scale would otherwise tilt the normals off
    // the surface and break the lighting.
    Normal    = mat3(transpose(inverse(model))) * aNormal;
    TexCoords = aTexCoords;

    gl_Position = projection * view * vec4(FragPos, 1.0);
}
