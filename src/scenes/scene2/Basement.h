#ifndef BASEMENT_H
#define BASEMENT_H

#include <glm/glm.hpp>

class Shader;

// The basement's shell and decoration: brick walls, plank ceiling with beams,
// the hanging bulb, pipes, chains, cobwebs, stains, a boarded window, steps to
// a shut door and the furnace fire. All built from quads and cubes like the
// lab 5 cube, so none of it counts as an imported model.
class Basement {
public:
    void init(float halfSize, float height);
    void update(float deltaTime);

    // bulb: where point light 0 is this frame (it swings).
    void render(Shader& shader, const glm::vec3& bulb, const glm::vec3& spot);
    void renderFire(Shader& shader, const glm::vec3& position);

private:
    static const int FRAMES = 8;

    void box(Shader& shader, glm::vec3 position, glm::vec3 size, unsigned int texture,
             float tiltDegrees = 0.0f, glm::vec3 tiltAxis = { 0.0f, 0.0f, 1.0f });
    void decal(Shader& shader, glm::vec3 centre, glm::vec3 right, glm::vec3 up,
               unsigned int texture, float brightness);

    unsigned int wallVao = 0, ceilingVao = 0, cubeVao = 0;
    unsigned int brickTex = 0, plankTex = 0;
    unsigned int blackTex = 0, ironTex = 0, rustTex = 0, woodTex = 0, nightTex = 0;
    unsigned int bulbTex = 0, webTex = 0, stainTex = 0;
    unsigned int flameTex[FRAMES] = {};
    float        half = 6.0f, height = 3.5f;
    float        time = 0.0f;
};

#endif
