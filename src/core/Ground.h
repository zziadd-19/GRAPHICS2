#ifndef GROUND_H
#define GROUND_H

#include <glm/glm.hpp>

class Shader;

// Owner: Member 1
//
// The floor the player walks on. The brief requires a ground surface in every
// scene, so both scenes draw one of these.
//
// It is a textured quad built from a vertex array in code, the same way the
// lab builds its cube (reference/lab5/6_multiple_lights.cpp), rather than an
// imported model: it does not count towards the 8 imported models per scene.
class Ground {
public:
    void init(const char* texturePath, float size, float textureRepeat);
    void render(Shader& shader);
    void destroy();

private:
    unsigned int vao = 0;
    unsigned int vbo = 0;
    unsigned int textureId = 0;
    float        size = 20.0f;
};

#endif
