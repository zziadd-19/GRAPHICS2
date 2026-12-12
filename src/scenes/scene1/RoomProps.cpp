// The fireplace, wall TV and corner lamp: scaled, rotated and translated copies
// of Room's cube, as reference/lab5/6_multiple_lights.cpp places its cubes.
// Their textures are filled in code and uploaded the way the lab 5 loadTexture
// does it (glTexImage2D + mipmaps).

#include "scenes/scene1/Room.h"
#include "core/Shader.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <vector>

namespace {
    unsigned int makeTexture(int w, int h, const std::vector<unsigned char>& rgba)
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

    unsigned int solidTexture(unsigned char r, unsigned char g, unsigned char b)
    {
        return makeTexture(1, 1, { r, g, b, 255 });
    }

    unsigned int brickTexture()
    {
        const int S = 128;
        std::vector<unsigned char> p;
        for (int y = 0; y < S; ++y)
            for (int x = 0; x < S; ++x) {
                int row = y / 16;
                bool mortar = (y % 16 < 2) || ((x + (row % 2) * 16) % 32 < 2);
                int n = std::rand() % 24;
                p.push_back(mortar ? 120 + n : 112 + n);
                p.push_back(mortar ? 112 + n :  52 + n);
                p.push_back(mortar ? 100 + n :  38 + n);
                p.push_back(255);
            }
        return makeTexture(S, S, p);
    }

    // One frame of fire: tongues whose height changes with the frame, white-yellow
    // at the root through orange to red at the tips. Alpha 0 around them.
    unsigned int flameTexture(int frame)
    {
        const int S = 128;
        const float step = 6.2832f * frame / 8.0f;
        std::vector<unsigned char> p(S * S * 4, 0);
        for (int x = 0; x < S; ++x) {
            float u = (x + 0.5f) / S;
            float envelope = std::sin(3.1416f * u);
            float top = envelope * (0.55f + 0.25f * std::sin(u * 19.0f + step)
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

    // One frame of a broken black-and-white picture: static, torn bands and a
    // dim face-like shape that jumps sideways.
    unsigned int staticTexture(int frame)
    {
        const int W = 160, H = 96;
        std::vector<unsigned char> p;
        int bandY = (frame * 29) % H;
        int shift = (std::rand() % 21) - 10;
        for (int y = 0; y < H; ++y) {
            bool band = std::abs(y - bandY) < 7;
            int tear = band ? (std::rand() % 40) - 20 : shift;
            for (int x = 0; x < W; ++x) {
                int sx = x + tear;
                float dx = (sx - 80) / 24.0f, dy = (y - 50) / 34.0f;
                int v = std::rand() % 170;
                if (dx * dx + dy * dy < 1.0f) v = v / 3 + 130;
                float ex = std::fabs(sx - 80.0f) - 10.0f;
                if (ex * ex + (y - 60) * (y - 60) < 30) v = 0;                        // eyes
                if ((sx - 80) * (sx - 80) / 90.0f + (y - 34) * (y - 34) / 40.0f < 1) v = 0;  // mouth
                if (band) v = std::min(255, v + 80);
                if (y % 3 == 0) v /= 2;   // scan lines
                p.insert(p.end(), { (unsigned char)v, (unsigned char)v, (unsigned char)v, 255 });
            }
        }
        return makeTexture(W, H, p);
    }
}

void Room::initProps()
{
    brickTex = brickTexture();
    blackTex = solidTexture(10, 10, 12);
    ironTex  = solidTexture(38, 34, 36);
    boneTex  = solidTexture(150, 140, 112);
    glowTex  = solidTexture(150, 255, 90);
    for (int i = 0; i < FRAMES; ++i) {
        flameTex[i]  = flameTexture(i);
        staticTex[i] = staticTexture(i);
    }
}

void Room::part(Shader& shader, const glm::mat4& base, glm::vec3 position, glm::vec3 size,
                unsigned int texture, float tiltDegrees)
{
    glm::mat4 model = glm::translate(base, position);
    model = glm::rotate(model, glm::radians(tiltDegrees), glm::vec3(0.0f, 0.0f, 1.0f));
    drawBox(shader, glm::scale(model, size), texture);
}

void Room::renderFireplace(Shader& shader, const glm::vec3& position)
{
    glm::mat4 base = glm::translate(glm::mat4(1.0f), position);   // floor, against the wall

    part(shader, base, { -0.70f, 0.60f, 0.22f }, { 0.40f, 1.20f, 0.44f }, brickTex);
    part(shader, base, {  0.70f, 0.60f, 0.22f }, { 0.40f, 1.20f, 0.44f }, brickTex);
    part(shader, base, {  0.00f, 1.32f, 0.22f }, { 1.80f, 0.34f, 0.44f }, brickTex);
    part(shader, base, {  0.00f, 1.54f, 0.27f }, { 2.05f, 0.12f, 0.56f }, woodTexture);   // mantel
    part(shader, base, {  0.00f, 0.05f, 0.34f }, { 1.90f, 0.10f, 0.70f }, brickTex);      // hearth
    part(shader, base, {  0.00f, 0.62f, 0.03f }, { 1.02f, 1.10f, 0.04f }, blackTex);      // firebox
    part(shader, base, {  0.00f, 0.19f, 0.28f }, { 0.80f, 0.12f, 0.12f }, woodTexture,  9.0f);  // logs
    part(shader, base, {  0.02f, 0.19f, 0.36f }, { 0.75f, 0.11f, 0.11f }, woodTexture, -11.0f);

    // Three flame sheets at slightly different depths, each on its own frame.
    shader.setVec3("emissive", glm::vec3(1.0f));
    const float offsetX[3] = { -0.12f, 0.14f, 0.0f };
    const float depth[3]   = {  0.16f, 0.24f, 0.33f };
    const float height[3]  = {  0.85f, 0.70f, 0.55f };
    for (int i = 0; i < 3; ++i) {
        unsigned int frame = flameTex[((int)(time * 12.0f) + i * 3) % FRAMES];
        part(shader, base, { offsetX[i], 0.16f + height[i] * 0.5f, depth[i] },
             { 0.80f, height[i], 0.001f }, frame);
    }
    shader.setVec3("emissive", glm::vec3(0.0f));
}

// Floor and sides of the sliding drawer, in the cabinet model's own units.
void Room::renderDrawerBox(Shader& shader, const glm::mat4& base)
{
    part(shader, base, {  0.00f, 0.205f, 0.10f }, { 0.86f, 0.015f, 0.42f }, woodTexture);
    part(shader, base, { -0.43f, 0.285f, 0.10f }, { 0.02f, 0.160f, 0.42f }, woodTexture);
    part(shader, base, {  0.43f, 0.285f, 0.10f }, { 0.02f, 0.160f, 0.42f }, woodTexture);
    part(shader, base, {  0.00f, 0.285f, -0.10f }, { 0.86f, 0.160f, 0.02f }, woodTexture);
}

void Room::renderTv(Shader& shader, const glm::mat4& base, bool on)
{
    part(shader, base, { 0.0f, 0.0f, -0.03f }, { 0.50f, 0.40f, 0.10f }, ironTex);    // wall bracket
    part(shader, base, { 0.0f, 0.0f,  0.04f }, { 2.40f, 1.40f, 0.08f }, blackTex);   // casing

    if (on) {
        shader.setVec3("emissive", glm::vec3(1.0f));
        part(shader, base, { 0.0f, 0.0f, 0.085f }, { 2.24f, 1.24f, 0.001f },
             staticTex[(int)(time * 14.0f) % FRAMES]);
        shader.setVec3("emissive", glm::vec3(0.0f));
    }
}

void Room::renderCornerLamp(Shader& shader, const glm::mat4& base, float glow)
{
    // A crooked iron stand with a caged green bulb and bone-coloured prongs.
    part(shader, base, {  0.00f, 0.05f, 0.0f }, { 0.55f, 0.10f, 0.55f }, ironTex);
    part(shader, base, {  0.07f, 0.45f, 0.0f }, { 0.08f, 0.78f, 0.08f }, ironTex, -11.0f);
    part(shader, base, {  0.03f, 1.10f, 0.0f }, { 0.07f, 0.64f, 0.07f }, ironTex,  18.0f);
    part(shader, base, { -0.04f, 1.55f, 0.0f }, { 0.06f, 0.38f, 0.06f }, ironTex, -10.0f);
    part(shader, base, { -0.02f, 1.73f, 0.0f }, { 0.40f, 0.05f, 0.40f }, ironTex);
    part(shader, base, { -0.02f, 2.17f, 0.0f }, { 0.44f, 0.05f, 0.44f }, ironTex);

    for (int i = 0; i < 4; ++i) {
        float x = (i < 2) ? -0.19f : 0.15f;
        float z = (i % 2) ? -0.17f : 0.17f;
        part(shader, base, { x, 1.95f, z }, { 0.03f, 0.46f, 0.03f }, ironTex);
        part(shader, base, { x * 1.35f, 2.30f, z * 1.35f }, { 0.04f, 0.28f, 0.04f }, boneTex,
             x < 0.0f ? 32.0f : -32.0f);
    }

    shader.setVec3("emissive", glm::vec3(glow));
    part(shader, base, { -0.02f, 1.94f, 0.0f }, { 0.22f, 0.30f, 0.22f }, glowTex, 45.0f);
    shader.setVec3("emissive", glm::vec3(0.0f));
}
