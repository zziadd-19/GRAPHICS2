// Owner: Member 2
//
// STUB. Enough to produce a usable view matrix so the skeleton runs; the real
// modes and view framing are Member 2's work.

#include "camera/CameraRig.h"

#include <glm/gtc/matrix_transform.hpp>

void CameraRig::init(const glm::vec3& startPosition)
{
    camera = Camera(startPosition);
}

void CameraRig::update(float deltaTime, const glm::vec3& playerPosition, float playerYawDegrees)
{
    (void)deltaTime; (void)playerYawDegrees;

    // TODO Member 2: first person vs third person placement, and the fixed
    // Top / Front / Side views framed from boundsMin / boundsMax.
    camera.Position = playerPosition + glm::vec3(0.0f, eyeHeight, 0.0f) + shakeOffset;
}

void CameraRig::setMode(ViewMode newMode) { mode = newMode; }

void CameraRig::togglePerspective()
{
    mode = (mode == ViewMode::FirstPerson) ? ViewMode::ThirdPerson : ViewMode::FirstPerson;
}

void CameraRig::setSceneBounds(const glm::vec3& min, const glm::vec3& max)
{
    boundsMin = min;
    boundsMax = max;
}

void CameraRig::setOverride(const glm::vec3& position, const glm::vec3& lookAt)
{
    overrideActive   = true;
    overridePosition = position;
    overrideLookAt   = lookAt;
}

glm::mat4 CameraRig::getViewMatrix() const
{
    if (overrideActive)
        return glm::lookAt(overridePosition, overrideLookAt, glm::vec3(0.0f, 1.0f, 0.0f));

    Camera copy = camera;
    return copy.GetViewMatrix();
}

glm::mat4 CameraRig::getProjectionMatrix(float aspectRatio) const
{
    return glm::perspective(glm::radians(camera.Zoom), aspectRatio, 0.1f, 100.0f);
}

glm::vec3 CameraRig::getPosition() const
{
    return overrideActive ? overridePosition : camera.Position;
}

glm::vec3 CameraRig::getForward() const
{
    return camera.Front;
}
