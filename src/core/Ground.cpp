// Owner: Member 1
//
// STUB. Member 1 fills this in with the lab's VAO/VBO setup.

#include "core/Ground.h"
#include "core/Shader.h"

#include <glad/glad.h>

void Ground::init(const char* texturePath, float groundSize, float textureRepeat)
{
    (void)texturePath; (void)textureRepeat;
    size = groundSize;

    // TODO Member 1: build a quad (position, normal, texcoord per vertex) with
    // glGenVertexArrays / glGenBuffers / glVertexAttribPointer as in
    // reference/lab5/6_multiple_lights.cpp, and load the texture with
    // TextureFromFile from core/Model.h.
}

void Ground::render(Shader& shader)
{
    (void)shader;
    // TODO Member 1: set the model matrix, bind the texture to unit 0, draw.
}

void Ground::destroy()
{
    if (vbo) glDeleteBuffers(1, &vbo);
    if (vao) glDeleteVertexArrays(1, &vao);
    vao = vbo = 0;
}
