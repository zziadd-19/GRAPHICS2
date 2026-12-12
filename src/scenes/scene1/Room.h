#ifndef ROOM_H
#define ROOM_H

#include <glm/glm.hpp>

class Shader;

// The living room's shell: four walls, a ceiling, and a ceiling fan with a lamp.
// Built from vertex arrays like the lab 5 cube, so none of it counts as an
// imported model (same idea as core/Ground).
class Room {
public:
    void init(float halfSize, float height);
    void update(float deltaTime);
    void render(Shader& shader);

    // Props drawn relative to `base`, the owning scene object's matrix.
    void renderFireplace(Shader& shader, const glm::vec3& position);
    void renderDrawerBox(Shader& shader, const glm::mat4& base);
    void renderTv(Shader& shader, const glm::mat4& base, bool on);
    void renderCornerLamp(Shader& shader, const glm::mat4& base, float glow);

private:
    static const int FRAMES = 8;   // animation frames for the fire and the TV

    void initProps();
    void part(Shader& shader, const glm::mat4& base, glm::vec3 position, glm::vec3 size,
              unsigned int texture, float tiltDegrees = 0.0f);
    void drawBox(Shader& shader, const glm::mat4& model, unsigned int texture);

    unsigned int wallVao = 0, ceilingVao = 0, cubeVao = 0;
    unsigned int wallTexture = 0, ceilingTexture = 0;
    unsigned int woodTexture = 0, metalTexture = 0, bulbTexture = 0;
    float        height = 4.5f;
    float        fanAngle = 0.0f;   // degrees
    float        time = 0.0f;       // seconds, drives the fire and the TV
    unsigned int brickTex = 0, blackTex = 0, ironTex = 0, boneTex = 0, glowTex = 0;
    unsigned int flameTex[FRAMES] = {};
    unsigned int staticTex[FRAMES] = {};
};

#endif
