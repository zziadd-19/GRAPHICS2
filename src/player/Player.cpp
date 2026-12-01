// Owner: Member 2
//
// STUB. Moves nothing yet; the real movement, turning, boundary clamp and
// player model are Member 2's work.

#include "player/Player.h"
#include "scenes/Scene.h"
#include "core/Model.h"
#include "player/Input.h"

#include <glm/gtc/matrix_transform.hpp>

void Player::init(const glm::vec3& spawnPoint)
{
    transform.position = spawnPoint;
    hitBoundary = false;

    // TODO Member 2: load the player model from assets/player/ and keep it in
    // `model`, then draw it in render() when the camera is in third person.
}

void Player::update(float deltaTime, const SceneBounds& bounds, bool frozen)
{
    (void)deltaTime; (void)bounds; (void)frozen;
    hitBoundary = false;

    // TODO Member 2:
    //  - W/S along getForward(), A/D along the right vector, both * deltaTime
    //  - arrow keys change yawDegrees / pitchDegrees * deltaTime
    //  - clamp transform.position inside bounds.min / bounds.max and set
    //    hitBoundary when the clamp actually moves the player
}

void Player::render(Shader& shader)
{
    (void)shader;
    // TODO Member 2: in third person only, set the model matrix from
    // transform.getMatrix() and call model->Draw(shader).
}

glm::vec3 Player::getForward() const
{
    return glm::normalize(glm::vec3(cos(glm::radians(yawDegrees)), 0.0f,
                                    sin(glm::radians(yawDegrees))));
}
