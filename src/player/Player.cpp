// Owner: Member 2
//
// Pattern: reference/lab3/main3.cpp (poll W/A/S/D and the arrow keys every
// frame, through Input), with the lab 4 rule that every step is multiplied by
// deltaTime. The model is loaded and drawn like reference/lab4/model.h, with
// the model matrix set the way reference/lab5/6_multiple_lights.cpp does.

#include "player/Player.h"
#include "audio/AudioManager.h"
#include "scenes/Scene.h"
#include "core/Model.h"
#include "player/Input.h"

#include <glm/gtc/matrix_transform.hpp>

#include <GLFW/glfw3.h>

#include <algorithm>

namespace {
    // Keeps the body from poking through the walls the bounds stand for.
    const float PLAYER_RADIUS = 0.3f;

    // Depend on the player model file in assets/player/. Adjust these two if
    // the model comes in too big, too small, or facing the wrong way.
    const float MODEL_SCALE = 1.0f;
    const float MODEL_FACING_OFFSET_DEGREES = 90.0f;   // 90 for a model that faces +Z, -90 for -Z

    const float FOOTSTEP_INTERVAL = 0.45f;   // seconds between steps while walking

    bool modelVisible = false;
}

void Player::setModelVisible(bool visible)
{
    modelVisible = visible;
}

void Player::init(const glm::vec3& spawnPoint)
{
    transform.position = spawnPoint;
    hitBoundary = false;
    touchingBoundary = false;

    if (!model)
        model = std::make_shared<Model>(ASSET_DIR "player/player.obj");
}

void Player::update(float deltaTime, const SceneBounds& bounds, bool frozen)
{
    hitBoundary = false;

    // Hold still while the camera is flying to an object.
    if (frozen)
        return;

    // Left / Right arrows turn. Yaw grows clockwise seen from above, so Right
    // adds to it (same convention as the lab camera, -90 faces -Z).
    if (Input::isKeyDown(GLFW_KEY_LEFT))  yawDegrees -= turnSpeed * deltaTime;
    if (Input::isKeyDown(GLFW_KEY_RIGHT)) yawDegrees += turnSpeed * deltaTime;

    // W/S along the facing direction, A/D along the right vector.
    glm::vec3 forward = getForward();
    glm::vec3 right   = glm::normalize(glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f)));

    glm::vec3 move(0.0f);
    if (Input::isKeyDown(GLFW_KEY_W)) move += forward;
    if (Input::isKeyDown(GLFW_KEY_S)) move -= forward;
    if (Input::isKeyDown(GLFW_KEY_D)) move += right;
    if (Input::isKeyDown(GLFW_KEY_A)) move -= right;

    // Normalised so walking diagonally is not faster than walking straight.
    if (glm::length(move) > 0.0f) {
        transform.position += glm::normalize(move) * moveSpeed * deltaTime;

        footstepTimer -= deltaTime;
        if (footstepTimer <= 0.0f) {
            AudioManager::play("footstep");
            footstepTimer = FOOTSTEP_INTERVAL;
        }
    }
    else {
        footstepTimer = 0.0f;   // first step sounds right away when walking resumes
    }

    // Left, right, forward and backward limits from the scene.
    glm::vec3 before = transform.position;
    transform.position.x = std::clamp(transform.position.x, bounds.min.x + PLAYER_RADIUS, bounds.max.x - PLAYER_RADIUS);
    transform.position.z = std::clamp(transform.position.z, bounds.min.z + PLAYER_RADIUS, bounds.max.z - PLAYER_RADIUS);

    bool clamped = (transform.position.x != before.x) || (transform.position.z != before.z);
    hitBoundary = clamped && !touchingBoundary;
    touchingBoundary = clamped;
}

void Player::render(Shader& shader)
{
    if (!modelVisible || !model)
        return;

    // The model faces along the player's yaw; the offset lines up the file's
    // own "front" with getForward().
    transform.rotationDegrees.y = MODEL_FACING_OFFSET_DEGREES - yawDegrees;
    transform.scale = glm::vec3(MODEL_SCALE);

    shader.setMat4("model", transform.getMatrix());
    shader.setVec3("objectTint", glm::vec3(1.0f));   // scene objects may have left a tint set
    model->Draw(shader);
}

glm::vec3 Player::getForward() const
{
    return glm::normalize(glm::vec3(cos(glm::radians(yawDegrees)), 0.0f,
                                    sin(glm::radians(yawDegrees))));
}
