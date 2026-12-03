// Owner: Member 1
//
// Textured ground quad, built the same way reference/lab5/6_multiple_lights.cpp
// builds its cube: an array of floats with position, normal and texcoord per
// vertex, uploaded to a VBO inside a VAO with three glVertexAttribPointer calls.

#include "core/Ground.h"
#include "core/Shader.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include "stb_image.h"

#include <iostream>

void Ground::init(const char* texturePath, float groundSize, float textureRepeat)
{
    size = groundSize;
    float half = size / 2.0f;
    float r = textureRepeat;

    // Two triangles forming a quad on the XZ plane at Y = 0, normal pointing up.
    // Layout per vertex: 3 position, 3 normal, 2 texcoord (same as the lab cube).
    float vertices[] = {
        // positions            // normals         // texcoords
        -half, 0.0f,  half,    0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
         half, 0.0f,  half,    0.0f, 1.0f, 0.0f,   r,    0.0f,
         half, 0.0f, -half,    0.0f, 1.0f, 0.0f,   r,    r,

        -half, 0.0f,  half,    0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
         half, 0.0f, -half,    0.0f, 1.0f, 0.0f,   r,    r,
        -half, 0.0f, -half,    0.0f, 1.0f, 0.0f,   0.0f, r
    };

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    int stride = 8 * sizeof(float);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));

    glBindVertexArray(0);

    // Load the floor texture the same way TextureFromFile in Model.h does it.
    int width, height, nrChannels;
    unsigned char* data = stbi_load(texturePath, &width, &height, &nrChannels, 0);
    if (data) {
        GLenum format = GL_RGB;
        if (nrChannels == 1)      format = GL_RED;
        else if (nrChannels == 3) format = GL_RGB;
        else if (nrChannels == 4) format = GL_RGBA;

        glGenTextures(1, &textureId);
        glBindTexture(GL_TEXTURE_2D, textureId);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    } else {
        std::cerr << "Ground: failed to load texture: " << texturePath << std::endl;
        stbi_image_free(data);
    }
}

void Ground::render(Shader& shader)
{
    if (!vao) return;

    glm::mat4 model = glm::mat4(1.0f);
    shader.setMat4("model", model);
    shader.setVec3("objectTint", glm::vec3(1.0f));
    shader.setFloat("material.shininess", 16.0f);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureId);
    shader.setInt("material.diffuse", 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, textureId);
    shader.setInt("material.specular", 1);

    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

void Ground::destroy()
{
    if (vbo) glDeleteBuffers(1, &vbo);
    if (vao) glDeleteVertexArrays(1, &vao);
    if (textureId) glDeleteTextures(1, &textureId);
    vao = vbo = textureId = 0;
}
