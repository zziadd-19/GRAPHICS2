// Patterns: VAO / VBO quads and translate-rotate-scale cubes from
// reference/lab5/6_multiple_lights.cpp; TextureFromFile from
// reference/lab4/model.h; self-lit surfaces like the lab 5 light cube.

#include "scenes/scene2/Basement.h"
#include "core/Model.h"
#include "core/Shapes.h"

#include <glm/gtc/matrix_transform.hpp>

#include <cmath>
#include <cstdlib>
#include <string>
#include <vector>

namespace {
    // A torn spider web in the lower-left corner: spokes plus sagging rings.
    unsigned int webTexture()
    {
        const int S = 256;
        std::vector<unsigned char> p(S * S * 4, 0);
        for (int y = 0; y < S; ++y)
            for (int x = 0; x < S; ++x) {
                float r = std::sqrt((float)(x * x + y * y));
                float a = std::atan2((float)y, (float)x);
                bool spoke = std::fabs(std::remainder(a, 0.2618f)) * r < 0.9f;
                float sag = 7.0f * std::fabs(std::sin(a * 6.0f));
                bool ring = std::fmod(r + sag, 27.0f) < 1.5f;
                if ((spoke || ring) && r < S - 20) {
                    unsigned char* c = &p[(y * S + x) * 4];
                    c[0] = c[1] = c[2] = 200;
                    c[3] = 255;
                }
            }
        return Shapes::makeTexture(S, S, p);
    }

    // A dark, ragged splash.
    unsigned int stainTexture()
    {
        const int S = 128;
        std::vector<unsigned char> p(S * S * 4, 0);
        for (int y = 0; y < S; ++y)
            for (int x = 0; x < S; ++x) {
                float dx = x - 64.0f, dy = y - 64.0f;
                float r = std::sqrt(dx * dx + dy * dy);
                float a = std::atan2(dy, dx);
                float edge = 34.0f + 12.0f * std::sin(a * 5.0f) + 9.0f * std::sin(a * 11.0f + 1.0f);
                if (r < edge || (std::rand() % 90 == 0 && r < 62.0f)) {
                    unsigned char* c = &p[(y * S + x) * 4];
                    int n = std::rand() % 30;
                    c[0] = 90 + n; c[1] = 8; c[2] = 6; c[3] = 255;
                }
            }
        return Shapes::makeTexture(S, S, p);
    }
}

void Basement::init(float halfSize, float roomHeight)
{
    half = halfSize;
    height = roomHeight;
    float h = half, w = 2.0f * h;
    glm::vec3 up(0.0f, height, 0.0f);

    std::vector<float> walls;
    Shapes::addQuad(walls, { -h, 0, -h }, {  w, 0,  0 }, up, 5.0f, 1.5f);   // back
    Shapes::addQuad(walls, {  h, 0,  h }, { -w, 0,  0 }, up, 5.0f, 1.5f);   // front
    Shapes::addQuad(walls, { -h, 0,  h }, {  0, 0, -w }, up, 5.0f, 1.5f);   // left
    Shapes::addQuad(walls, {  h, 0, -h }, {  0, 0,  w }, up, 5.0f, 1.5f);   // right
    wallVao = Shapes::makeVao(walls);

    std::vector<float> ceiling;
    Shapes::addQuad(ceiling, { -h, height, -h }, { w, 0, 0 }, { 0, 0, w }, 4.0f, 4.0f);
    ceilingVao = Shapes::makeVao(ceiling);
    cubeVao = Shapes::makeCube();

    const std::string dir = ASSET_DIR "scene2";
    brickTex = TextureFromFile("brick.jpg", dir);
    plankTex = TextureFromFile("planks.jpg", dir);
    blackTex = Shapes::solidTexture(6, 6, 8);
    ironTex  = Shapes::solidTexture(45, 42, 42);
    rustTex  = Shapes::solidTexture(105, 58, 34);
    woodTex  = Shapes::solidTexture(72, 50, 32);
    nightTex = Shapes::solidTexture(30, 45, 80);
    bulbTex  = Shapes::solidTexture(255, 225, 160);
    webTex   = webTexture();
    stainTex = stainTexture();
    for (int i = 0; i < FRAMES; ++i)
        flameTex[i] = Shapes::flameTexture(i);
}

void Basement::update(float deltaTime)
{
    time += deltaTime;
}

void Basement::box(Shader& shader, glm::vec3 position, glm::vec3 size, unsigned int texture,
                   float tiltDegrees, glm::vec3 tiltAxis)
{
    glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
    model = glm::rotate(model, glm::radians(tiltDegrees), tiltAxis);
    shader.setMat4("model", glm::scale(model, size));
    glBindTexture(GL_TEXTURE_2D, texture);
    glBindVertexArray(cubeVao);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

// A flat cut-out: the cube squashed to nothing, shown at a fixed brightness.
void Basement::decal(Shader& shader, glm::vec3 centre, glm::vec3 right, glm::vec3 up,
                     unsigned int texture, float brightness)
{
    glm::vec3 n = glm::normalize(glm::cross(right, up));
    glm::mat4 model(glm::vec4(right, 0.0f), glm::vec4(up, 0.0f),
                    glm::vec4(n * 0.001f, 0.0f), glm::vec4(centre, 1.0f));
    shader.setVec3("emissive", glm::vec3(brightness));
    shader.setMat4("model", model);
    glBindTexture(GL_TEXTURE_2D, texture);
    glBindVertexArray(cubeVao);
    glDrawArrays(GL_TRIANGLES, 0, 6);   // the cube's front face only
    shader.setVec3("emissive", glm::vec3(0.0f));
}

void Basement::render(Shader& shader, const glm::vec3& bulb, const glm::vec3& spot)
{
    float h = half;
    shader.setVec3("objectTint", glm::vec3(1.0f));
    shader.setFloat("material.shininess", 8.0f);
    shader.setMat4("model", glm::mat4(1.0f));

    // Matte surfaces: a black specular map on unit 2.
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, blackTex);
    glActiveTexture(GL_TEXTURE0);
    shader.setInt("material.specular", 2);

    // Not from the labs: face culling hides a wall or the ceiling when the
    // camera is outside it, so the fixed and third-person views can see in.
    glEnable(GL_CULL_FACE);
    glBindTexture(GL_TEXTURE_2D, brickTex);
    glBindVertexArray(wallVao);
    glDrawArrays(GL_TRIANGLES, 0, 24);
    glBindTexture(GL_TEXTURE_2D, plankTex);
    glBindVertexArray(ceilingVao);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glDisable(GL_CULL_FACE);

    // Ceiling beams and pipes.
    // Left out when the camera is above the ceiling, so the Top view is clear.
    // Not from the labs: reading the viewPos uniform back.
    glm::vec3 eye(0.0f);
    glGetUniformfv(shader.ID, glGetUniformLocation(shader.ID, "viewPos"), &eye.x);
    if (eye.y < height)
      for (float z : { -4.0f, 0.0f, 4.0f })
        box(shader, { 0.0f, height - 0.12f, z }, { 2.0f * h, 0.22f, 0.25f }, woodTex);
    box(shader, { -h + 0.35f, height - 0.35f, 0.0f }, { 0.14f, 0.14f, 2.0f * h }, rustTex);
    box(shader, { -h + 0.60f, height - 0.35f, 0.0f }, { 0.08f, 0.08f, 2.0f * h }, ironTex);
    box(shader, { 0.0f, height - 0.35f, -h + 0.20f }, { 2.0f * h, 0.12f, 0.12f }, rustTex);
    box(shader, { -h + 0.35f, height * 0.5f, -h + 0.20f }, { 0.14f, height, 0.14f }, rustTex);
    box(shader, { 0.8f, height * 0.5f + 0.7f, -h + 0.20f }, { 0.24f, height - 1.4f, 0.24f }, ironTex);  // flue

    // Two chains hanging from the beams, swaying slightly.
    for (int c = 0; c < 2; ++c) {
        glm::vec3 top = c ? glm::vec3(2.6f, height - 0.2f, 0.0f) : glm::vec3(-2.8f, height - 0.2f, -4.0f);
        float sway = 0.05f * std::sin(time * 1.3f + c * 2.0f);
        for (int i = 0; i < 12; ++i)
            box(shader, top + glm::vec3(sway * i * 0.25f, -0.09f * i, 0.0f),
                { (i % 2) ? 0.07f : 0.02f, 0.11f, (i % 2) ? 0.02f : 0.07f }, ironTex);
    }

    // Boarded window high on the back wall, moonlight blue behind it.
    box(shader, { -1.8f, 2.55f, -h + 0.02f }, { 1.30f, 0.80f, 0.02f }, woodTex);
    box(shader, { -1.8f, 2.55f, -h + 0.04f }, { 1.14f, 0.64f, 0.02f }, nightTex);
    box(shader, { -1.8f, 2.70f, -h + 0.09f }, { 1.45f, 0.14f, 0.05f }, woodTex,   9.0f);
    box(shader, { -1.8f, 2.42f, -h + 0.09f }, { 1.45f, 0.14f, 0.05f }, woodTex, -12.0f);

    // Steps along the right wall up to a shut door.
    for (int i = 0; i < 6; ++i) {
        float rise = 0.18f * (i + 1);
        box(shader, { h - 0.45f, rise * 0.5f, 4.9f - 0.34f * i }, { 0.90f, rise, 0.34f }, woodTex);
    }
    box(shader, { h - 0.04f, 2.11f, 2.5f }, { 0.06f, 2.06f, 1.02f }, woodTex);
    box(shader, { h - 0.02f, 2.14f, 2.5f }, { 0.04f, 2.20f, 1.20f }, ironTex);
    box(shader, { h - 0.10f, 2.05f, 2.15f }, { 0.07f, 0.09f, 0.09f }, rustTex);

    // Hanging bulb: a cord from the ceiling to wherever the light is now.
    glm::vec3 hook(0.0f, height, bulb.z);
    glm::vec3 cord = bulb + glm::vec3(0.0f, 0.10f, 0.0f) - hook;
    float angle = std::atan2(cord.x, -cord.y);
    box(shader, hook + cord * 0.5f, { 0.02f, glm::length(cord), 0.02f }, ironTex, glm::degrees(angle));
    box(shader, bulb + glm::vec3(0.0f, 0.10f, 0.0f), { 0.10f, 0.08f, 0.10f }, ironTex);

    // Housing of the ceiling spotlight.
    box(shader, spot + glm::vec3(0.0f, 0.10f, 0.0f), { 0.34f, 0.16f, 0.34f }, ironTex);

    shader.setVec3("emissive", glm::vec3(1.0f));
    box(shader, bulb, { 0.13f, 0.15f, 0.13f }, bulbTex);
    box(shader, spot, { 0.22f, 0.03f, 0.22f }, bulbTex);
    shader.setVec3("emissive", glm::vec3(0.0f));

    // Cobwebs in the upper corners and stains on the floor.
    float s = 1.6f, e = h - 0.02f, t = height - s * 0.5f;
    decal(shader, { -e + s * 0.5f, t, -e }, {  s, 0, 0 }, { 0, -s, 0 }, webTex, 0.20f);
    decal(shader, {  e - s * 0.5f, t, -e }, { -s, 0, 0 }, { 0, -s, 0 }, webTex, 0.20f);
    decal(shader, { -e, t, -e + s * 0.5f }, { 0, 0,  s }, { 0, -s, 0 }, webTex, 0.16f);
    decal(shader, {  e, t, -e + s * 0.5f }, { 0, 0,  s }, { 0, -s, 0 }, webTex, 0.16f);
    decal(shader, { 0.2f, 0.012f, -1.0f }, { 2.6f, 0, 0 }, { 0, 0, -2.6f }, stainTex, 0.30f);
    decal(shader, { 2.4f, 0.014f, -3.4f }, { 1.3f, 0, 0 }, { 0, 0, -1.3f }, stainTex, 0.25f);
    decal(shader, { -3.0f, 0.016f, 2.2f }, { 0, 0, 1.5f }, { 1.5f, 0, 0 }, stainTex, 0.25f);

    glBindVertexArray(0);
    shader.setInt("material.specular", 1);
}

void Basement::renderFire(Shader& shader, const glm::vec3& position)
{
    for (int i = 0; i < 3; ++i) {
        unsigned int frame = flameTex[((int)(time * 12.0f) + i * 3) % FRAMES];
        float size = 0.75f - 0.15f * i;
        decal(shader, position + glm::vec3((i - 1) * 0.12f, size * 0.5f, 0.06f * i),
              { 0.6f, 0, 0 }, { 0, size, 0 }, frame, 1.0f);
    }
    glBindVertexArray(0);
}
