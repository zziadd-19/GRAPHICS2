// Patterns:
//   - VAO / VBO with position, normal, texcoord and glDrawArrays:
//     reference/lab5/6_multiple_lights.cpp (its cube).
//   - translate, rotate, scale per cube: the same file.
//   - textures: TextureFromFile from reference/lab4/model.h (core/Model.h).
//   - the glowing bulb: the lab 5 light cube, done here with an `emissive`
//     uniform in lit.frag so it can stay in the one shader.

#include "scenes/scene1/Room.h"
#include "core/Model.h"

#include <glm/gtc/matrix_transform.hpp>

#include <string>
#include <vector>

namespace {
    const float FAN_SPEED = 90.0f;   // degrees per second

    // Two triangles, counter-clockwise when seen from the side `normal` points to.
    void addQuad(std::vector<float>& v, glm::vec3 bottomLeft, glm::vec3 right,
                 glm::vec3 up, float uRepeat, float vRepeat)
    {
        glm::vec3 n = glm::normalize(glm::cross(right, up));
        const float corners[6][2] = { {0,0}, {1,0}, {1,1}, {0,0}, {1,1}, {0,1} };
        for (const auto& c : corners) {
            glm::vec3 p = bottomLeft + right * c[0] + up * c[1];
            v.insert(v.end(), { p.x, p.y, p.z, n.x, n.y, n.z, c[0] * uRepeat, c[1] * vRepeat });
        }
    }

    unsigned int makeVao(const std::vector<float>& v)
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
}

void Room::init(float h, float roomHeight)
{
    height = roomHeight;
    float w = 2.0f * h;
    glm::vec3 up(0.0f, height, 0.0f);

    // Every wall faces into the room.
    std::vector<float> walls;
    addQuad(walls, { -h, 0, -h }, {  w, 0,  0 }, up, 4.0f, 1.0f);   // back
    addQuad(walls, {  h, 0,  h }, { -w, 0,  0 }, up, 4.0f, 1.0f);   // front
    addQuad(walls, { -h, 0,  h }, {  0, 0, -w }, up, 4.0f, 1.0f);   // left
    addQuad(walls, {  h, 0, -h }, {  0, 0,  w }, up, 4.0f, 1.0f);   // right
    wallVao = makeVao(walls);

    std::vector<float> ceiling;
    addQuad(ceiling, { -h, height, -h }, { w, 0, 0 }, { 0, 0, w }, 3.0f, 3.0f);
    ceilingVao = makeVao(ceiling);

    // Unit cube centred on the origin, used for every part of the fan.
    const float s = 0.5f;
    std::vector<float> cube;
    addQuad(cube, { -s, -s,  s }, {  1, 0,  0 }, { 0, 1,  0 }, 1, 1);
    addQuad(cube, {  s, -s, -s }, { -1, 0,  0 }, { 0, 1,  0 }, 1, 1);
    addQuad(cube, { -s, -s, -s }, {  0, 0,  1 }, { 0, 1,  0 }, 1, 1);
    addQuad(cube, {  s, -s,  s }, {  0, 0, -1 }, { 0, 1,  0 }, 1, 1);
    addQuad(cube, { -s,  s,  s }, {  1, 0,  0 }, { 0, 0, -1 }, 1, 1);
    addQuad(cube, { -s, -s, -s }, {  1, 0,  0 }, { 0, 0,  1 }, 1, 1);
    cubeVao = makeVao(cube);

    const std::string dir = ASSET_DIR "scene1";
    wallTexture    = TextureFromFile("wall.png", dir);
    ceilingTexture = TextureFromFile("ceiling.png", dir);
    woodTexture    = TextureFromFile("fanwood.png", dir);
    metalTexture   = TextureFromFile("metal.png", dir);
    bulbTexture    = TextureFromFile("bulb.png", dir);
    initProps();
}

void Room::update(float deltaTime)
{
    time += deltaTime;
    fanAngle += FAN_SPEED * deltaTime;
    if (fanAngle >= 360.0f)
        fanAngle -= 360.0f;
}

void Room::drawBox(Shader& shader, const glm::mat4& model, unsigned int texture)
{
    shader.setMat4("model", model);
    glBindTexture(GL_TEXTURE_2D, texture);
    glBindVertexArray(cubeVao);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void Room::render(Shader& shader)
{
    shader.setVec3("objectTint", glm::vec3(1.0f));
    shader.setFloat("material.shininess", 8.0f);
    shader.setMat4("model", glm::mat4(1.0f));
    glActiveTexture(GL_TEXTURE0);

    // Not from the labs: face culling hides a wall or the ceiling when the camera
    // is outside it, so the Top / Front / Side and third-person views can see in.
    // Matte walls: a black specular map on unit 2, so the lights leave no glints.
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, blackTex);
    glActiveTexture(GL_TEXTURE0);
    shader.setInt("material.specular", 2);

    glEnable(GL_CULL_FACE);
    glBindTexture(GL_TEXTURE_2D, wallTexture);
    glBindVertexArray(wallVao);
    glDrawArrays(GL_TRIANGLES, 0, 24);
    glBindTexture(GL_TEXTURE_2D, ceilingTexture);
    glBindVertexArray(ceilingVao);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glDisable(GL_CULL_FACE);
    shader.setInt("material.specular", 1);

    auto box = [&](glm::vec3 position, glm::vec3 size, unsigned int texture) {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
        drawBox(shader, glm::scale(model, size), texture);
    };

    // Ceiling mount, rod and motor.
    box({ 0.0f, height - 0.05f, 0.0f }, { 0.45f, 0.10f, 0.45f }, metalTexture);
    box({ 0.0f, height - 0.35f, 0.0f }, { 0.08f, 0.50f, 0.08f }, metalTexture);
    box({ 0.0f, height - 0.68f, 0.0f }, { 0.55f, 0.20f, 0.55f }, metalTexture);

    // Four blades turning around the rod.
    for (int i = 0; i < 4; ++i) {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, height - 0.68f, 0.0f));
        model = glm::rotate(model, glm::radians(fanAngle + 90.0f * i), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::translate(model, glm::vec3(1.0f, 0.0f, 0.0f));
        drawBox(shader, glm::scale(model, glm::vec3(1.5f, 0.04f, 0.32f)), woodTexture);
    }

    // The lamp under the motor. It glows by itself; the light it casts is point
    // light 2 in lighting/SceneLights.cpp.
    shader.setVec3("emissive", glm::vec3(1.0f));
    box({ 0.0f, height - 0.90f, 0.0f }, { 0.36f, 0.24f, 0.36f }, bulbTexture);
    shader.setVec3("emissive", glm::vec3(0.0f));

    glBindVertexArray(0);
}
