#ifndef SHAPES_H
#define SHAPES_H

// Geometry and texture helpers both rooms build their walls and props from.
// VAO / VBO layout as reference/lab5/6_multiple_lights.cpp; textures uploaded
// as its loadTexture does, but from pixels filled in code.

#include "core/Shader.h"

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace Shapes {

// Two triangles, counter-clockwise when seen from the side the normal points to.
inline void addQuad(std::vector<float>& v, glm::vec3 bottomLeft, glm::vec3 right,
                    glm::vec3 up, float uRepeat, float vRepeat)
{
    glm::vec3 n = glm::normalize(glm::cross(right, up));
    const float corners[6][2] = { {0,0}, {1,0}, {1,1}, {0,0}, {1,1}, {0,1} };
    for (const auto& c : corners) {
        glm::vec3 p = bottomLeft + right * c[0] + up * c[1];
        v.insert(v.end(), { p.x, p.y, p.z, n.x, n.y, n.z, c[0] * uRepeat, c[1] * vRepeat });
    }
}

inline unsigned int makeVao(const std::vector<float>& v)
{
    unsigned int vao, vbo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(float), v.data(), GL_STATIC_DRAW);

    int stride = 8 * sizeof(float);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
    glBindVertexArray(0);
    return vao;
}

// Unit cube centred on the origin (36 vertices).
inline unsigned int makeCube()
{
    const float s = 0.5f;
    std::vector<float> cube;
    addQuad(cube, { -s, -s,  s }, {  1, 0,  0 }, { 0, 1,  0 }, 1, 1);
    addQuad(cube, {  s, -s, -s }, { -1, 0,  0 }, { 0, 1,  0 }, 1, 1);
    addQuad(cube, { -s, -s, -s }, {  0, 0,  1 }, { 0, 1,  0 }, 1, 1);
    addQuad(cube, {  s, -s,  s }, {  0, 0, -1 }, { 0, 1,  0 }, 1, 1);
    addQuad(cube, { -s,  s,  s }, {  1, 0,  0 }, { 0, 0, -1 }, 1, 1);
    addQuad(cube, { -s, -s, -s }, {  1, 0,  0 }, { 0, 0,  1 }, 1, 1);
    return makeVao(cube);
}

inline unsigned int makeTexture(int w, int h, const std::vector<unsigned char>& rgba)
{
    unsigned int id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return id;
}

inline unsigned int solidTexture(unsigned char r, unsigned char g, unsigned char b)
{
    return makeTexture(1, 1, { r, g, b, 255 });
}

// One of 8 frames of fire: tongues whose height changes with the frame,
// white-yellow at the root through orange to red. Alpha 0 around them.
inline unsigned int flameTexture(int frame)
{
    const int S = 128;
    const float step = 6.2832f * frame / 8.0f;
    std::vector<unsigned char> p(S * S * 4, 0);
    for (int x = 0; x < S; ++x) {
        float u = (x + 0.5f) / S;
        float top = std::sin(3.1416f * u) * (0.55f + 0.25f * std::sin(u * 19.0f + step)
                                                   + 0.20f * std::sin(u * 37.0f - 2.0f * step));
        for (int y = 0; y < S; ++y) {
            float v = (y + 0.5f) / S;
            if (v >= top)
                continue;
            float t = v / top;   // 0 at the root, 1 at the tip
            unsigned char* c = &p[(y * S + x) * 4];
            c[0] = 255;
            c[1] = (unsigned char)(std::max(0.0f, 235.0f - 220.0f * t));
            c[2] = (unsigned char)(std::max(0.0f, 140.0f - 400.0f * t));
            c[3] = 255;
        }
    }
    return makeTexture(S, S, p);
}

// Scales one point light for the rest of this frame (LightManager sets it
// again next frame), so horror, dimming and lamp colour all still apply.
// Not from the labs: reading a uniform back with glGetUniformfv.
inline void scalePointLight(Shader& shader, int index, float factor)
{
    std::string base = "pointLights[" + std::to_string(index) + "].";
    for (const char* field : { "ambient", "diffuse", "specular" }) {
        glm::vec3 value(0.0f);
        glGetUniformfv(shader.ID, glGetUniformLocation(shader.ID, (base + field).c_str()), &value.x);
        shader.setVec3(base + field, value * factor);
    }
}

}

#endif
