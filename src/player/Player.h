#ifndef PLAYER_H
#define PLAYER_H

#include "core/Transform.h"

#include <glm/glm.hpp>
#include <memory>

class Model;
class Shader;
struct SceneBounds;

// Owner: Member 2
//
// The character the camera is attached to. The brief requires a visible player
// model (a person, for a haunted house), drawn only in third person so it does
// not fill the screen in first person.
//
// Controls, from the brief: W/S forward and back, A/D left and right, arrow
// keys turn the view. All movement multiplies by deltaTime, so speed is the
// same at any frame rate.
class Player {
public:
    void init(const glm::vec3& spawnPoint);

    // Reads Input directly. `frozen` is true while an interaction is playing,
    // so the player holds still while the camera flies to the object.
    void update(float deltaTime, const SceneBounds& bounds, bool frozen);

    void render(Shader& shader);

    glm::vec3 getPosition() const { return transform.position; }
    float     getYawDegrees() const { return yawDegrees; }

    // Facing direction on the ground plane, used for the interaction angle test.
    glm::vec3 getForward() const;

    // True on the frame the player is pushed back by the scene bounds, so
    // Member 2 can play the "hitting boundaries" sound.
    bool hitBoundaryThisFrame() const { return hitBoundary; }

private:
    Transform              transform;
    std::shared_ptr<Model> model;

    float yawDegrees   = -90.0f;   // same convention as the lab camera
    float pitchDegrees = 0.0f;
    float moveSpeed    = 3.0f;     // units per second
    float turnSpeed    = 90.0f;    // degrees per second
    bool  hitBoundary  = false;
};

#endif
