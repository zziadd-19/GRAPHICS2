#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <glm/glm.hpp>

// Owner: Member 1
//
// Position, rotation and scale for one object, and the model matrix built from
// them. The build order is translate, then rotate, then scale, the same order
// used in reference/lab5/6_multiple_lights.cpp when it places each cube.
//
// Every object in a scene owns one of these. The interaction system (Member 4)
// animates a copy of it and restores the original when the interaction ends,
// which is how "the object returns to its initial state" is met.
struct Transform {
    glm::vec3 position{ 0.0f, 0.0f, 0.0f };
    glm::vec3 rotationDegrees{ 0.0f, 0.0f, 0.0f };   // around X, then Y, then Z
    glm::vec3 scale{ 1.0f, 1.0f, 1.0f };

    glm::mat4 getMatrix() const;
};

#endif
