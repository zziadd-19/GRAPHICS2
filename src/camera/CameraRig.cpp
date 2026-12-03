// Owner: Member 2
//
// Pattern: reference/lab4/camera.h (copied to camera/Camera.h). The lab Camera
// keeps Position / Yaw / Pitch / Front / Up; this rig drives it from the player
// instead of from WASD + mouse, and builds the view with glm::lookAt the way
// Camera::GetViewMatrix does. Projection is glm::perspective(radians(Zoom), ...)
// as in lab 4's main.

#include "camera/CameraRig.h"

#include "audio/AudioManager.h"
#include "player/Input.h"
#include "player/Player.h"

#include <glm/gtc/matrix_transform.hpp>

#include <GLFW/glfw3.h>

#include <algorithm>
#include <cmath>

namespace {
    // Keep third person above the floor and below the ceiling.
    const float MIN_CAMERA_HEIGHT = 0.3f;
    const float CEILING_MARGIN    = 0.2f;

    // Fixed views sit a little farther back than the exact fit so the room
    // does not touch the screen edges.
    const float FRAMING_MARGIN = 1.1f;

    bool isFixedView(ViewMode m)
    {
        return m == ViewMode::Top || m == ViewMode::Front || m == ViewMode::Side;
    }
}

void CameraRig::init(const glm::vec3& startPosition)
{
    camera = Camera(startPosition);
    mode = ViewMode::FirstPerson;
    lastPerspective = ViewMode::FirstPerson;
    overrideActive = false;
    shakeOffset = glm::vec3(0.0f);
}

void CameraRig::update(float deltaTime, const glm::vec3& playerPosition, float playerYawDegrees)
{
    // View keys. Wanted behaviour from the brief: each button also has a key.
    if (Input::wasPressed(GLFW_KEY_V)) togglePerspective();
    if (Input::wasPressed(GLFW_KEY_T)) setMode(ViewMode::Top);
    if (Input::wasPressed(GLFW_KEY_F)) setMode(ViewMode::Front);
    if (Input::wasPressed(GLFW_KEY_G)) setMode(ViewMode::Side);

    // Up / Down arrows tilt the view. Left / Right turn it, but that is the
    // player's yaw, so it arrives through playerYawDegrees. Frozen while an
    // interaction owns the camera.
    if (!overrideActive) {
        float pitchStep = pitchTurnSpeed * deltaTime;
        if (Input::isKeyDown(GLFW_KEY_UP))   camera.Pitch += pitchStep;
        if (Input::isKeyDown(GLFW_KEY_DOWN)) camera.Pitch -= pitchStep;
    }

    // ProcessMouseMovement(0, 0) is the lab's way to clamp the pitch to +-89
    // and rebuild Front / Right / Up after Yaw and Pitch were set directly.
    camera.Yaw = playerYawDegrees;
    camera.ProcessMouseMovement(0.0f, 0.0f);

    glm::vec3 head = playerPosition + glm::vec3(0.0f, eyeHeight, 0.0f);
    glm::vec3 eye = head;
    lookTarget = eye + camera.Front;

    if (mode == ViewMode::ThirdPerson) {
        // Over-the-shoulder: behind and above the head, nudged to the right,
        // looking at a point ahead of the player so the character sits low in
        // the frame and the view in front of them stays clear. Tilting the view
        // up lowers the camera, tilting it down raises it (it orbits the head).
        float elevation = glm::radians(std::clamp(thirdPersonElevation - camera.Pitch, -10.0f, 80.0f));
        float yaw = glm::radians(camera.Yaw);
        glm::vec3 behind(-std::cos(yaw) * std::cos(elevation),
                          std::sin(elevation),
                         -std::sin(yaw) * std::cos(elevation));
        glm::vec3 side = camera.Right * shoulderOffset;

        eye = head + behind * thirdPersonDistance + side;
        lookTarget = head + camera.Front * lookAheadDistance + side;

        // Only the height is limited. x and z are left alone on purpose: the
        // camera may trail outside the room so it keeps its distance from the
        // player instead of being pinned at a wall while the player walks on.
        eye.y = std::clamp(eye.y, MIN_CAMERA_HEIGHT, boundsMax.y - CEILING_MARGIN);
    }

    camera.Position = eye;

    // The body would fill the screen in first person, so only show it otherwise.
    Player::setModelVisible(mode != ViewMode::FirstPerson);
}

void CameraRig::setMode(ViewMode newMode)
{
    if (newMode != mode)
        AudioManager::play("view");

    mode = newMode;
    if (!isFixedView(mode))
        lastPerspective = mode;
}

bool CameraRig::isPerspectiveMode() const
{
    return !isFixedView(mode);
}

void CameraRig::togglePerspective()
{
    if (!isPerspectiveMode())
        setMode(lastPerspective);
    else
        setMode(mode == ViewMode::FirstPerson ? ViewMode::ThirdPerson : ViewMode::FirstPerson);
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

void CameraRig::computeFixedView(glm::vec3& eye, glm::vec3& target, glm::vec3& up) const
{
    glm::vec3 center = (boundsMin + boundsMax) * 0.5f;
    glm::vec3 half   = (boundsMax - boundsMin) * 0.5f;

    // Half-angle tangents of the vertical and horizontal field of view.
    float tanV = std::tan(glm::radians(camera.Zoom) * 0.5f);
    float tanH = tanV * aspect;

    // Each view looks at the centre of the room from outside one face. The
    // distance is the half depth (to reach that face) plus whatever is needed
    // for the other two extents to fit the screen height and width.
    glm::vec3 offset(0.0f);
    target = center;
    up = glm::vec3(0.0f, 1.0f, 0.0f);

    switch (mode) {
    case ViewMode::Top:
        offset.y = half.y + FRAMING_MARGIN * std::max(half.z / tanV, half.x / tanH);
        up = glm::vec3(0.0f, 0.0f, -1.0f);   // looking straight down, so "up" on screen is -Z
        break;
    case ViewMode::Front:
        offset.z = half.z + FRAMING_MARGIN * std::max(half.y / tanV, half.x / tanH);
        break;
    case ViewMode::Side:
        offset.x = half.x + FRAMING_MARGIN * std::max(half.y / tanV, half.z / tanH);
        break;
    default:
        break;
    }

    eye = center + offset;
}

void CameraRig::resolveView(glm::vec3& eye, glm::vec3& target, glm::vec3& up) const
{
    if (overrideActive) {
        eye    = overridePosition;
        target = overrideLookAt;
        up     = glm::vec3(0.0f, 1.0f, 0.0f);
    }
    else if (isFixedView(mode)) {
        computeFixedView(eye, target, up);
    }
    else {
        eye    = camera.Position;
        target = lookTarget;
        up     = glm::vec3(0.0f, 1.0f, 0.0f);
    }

    // The horror shake moves the whole camera, so eye and target move together.
    eye    += shakeOffset;
    target += shakeOffset;
}

glm::mat4 CameraRig::getViewMatrix() const
{
    glm::vec3 eye, target, up;
    resolveView(eye, target, up);
    return glm::lookAt(eye, target, up);
}

glm::mat4 CameraRig::getProjectionMatrix(float aspectRatio) const
{
    aspect = aspectRatio;
    return glm::perspective(glm::radians(camera.Zoom), aspectRatio, 0.1f, 100.0f);
}

glm::vec3 CameraRig::getPosition() const
{
    glm::vec3 eye, target, up;
    resolveView(eye, target, up);
    return eye;
}

glm::vec3 CameraRig::getForward() const
{
    glm::vec3 eye, target, up;
    resolveView(eye, target, up);
    return glm::normalize(target - eye);
}
